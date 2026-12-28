#pragma once
// JOAAT control names from the game's text markup table.
namespace ChairInput {
 constexpr unsigned hash(const char* s){
  unsigned h=0;
  while(*s){h+=unsigned(*s++);h+=h<<10;h^=h>>6;}
  h+=h<<3;h^=h>>11;return h+(h<<15);
 }
 constexpr unsigned footFocus=hash("input_interact_lockon");
 constexpr unsigned vehicleFocus=hash("input_interact_lockon_veh");
 constexpr unsigned positive=hash("input_interact_lockon_pos");
 constexpr unsigned negative=hash("input_interact_lockon_neg");
 constexpr unsigned altNegative=hash("input_interact_lockon_neg_alternate");
 static_assert(footFocus==0xF8982F00u&&negative==0x26A18F47u);
}
struct Dialogue {
 int last=-1;
 unsigned previousWeapon=0;
 bool tick(bool allowed,Ped player,Vehicle chair,bool foot){
  using namespace ChairInput;
  if(!allowed&&!foot){last=-1;return false;}
  VhPad pad{};
  const bool trigger=held(VK_RBUTTON)||(getPadState(&pad)&&pad.leftTrigger>30);
  // Read before writing. A forwarded value must never sustain its own hold.
  bool native=PAD::IS_CONTROL_PRESSED(0,footFocus);
  bool vehicle=PAD::IS_CONTROL_PRESSED(0,vehicleFocus);
  if(!trigger&&!native&&!vehicle){last=-1;return false;}
  bool moving=!foot&&(ENTITY::GET_ENTITY_SPEED(chair)>.75f||ENTITY::IS_ENTITY_IN_AIR(chair));
  alignas(16) uint64_t weapon[2]{};
  WEAPON::GET_CURRENT_PED_WEAPON(player,reinterpret_cast<Any>(weapon),0,FALSE);
  unsigned selected=unsigned(weapon[0]);
  bool fists=selected==0x5595784Fu||(!selected&&!WEAPON::IS_PED_ARMED(player,7));
  bool route=allowed&&!foot&&!moving&&fists&&trigger;
  bool sent=false;
  if(route){
   // Suppress only the launcher's drive-by binding. Do not generate weapon aim.
   PAD::DISABLE_CONTROL_ACTION(0,0x6777B840u,TRUE);
   for(unsigned action:{vehicleFocus,footFocus,positive,negative,altNegative})
    PAD::ENABLE_CONTROL_ACTION(0,action,TRUE);
   sent=PAD::SET_CONTROL_VALUE_NEXT_FRAME(0,vehicleFocus,1.f)!=FALSE;
  }
  int id=PLAYER::GET_PLAYER_INDEX();
  alignas(16) Entity target{},alternate{};
  bool found=PLAYER::GET_PLAYER_INTERACTION_TARGET_ENTITY(id,reinterpret_cast<Any>(&target),FALSE,FALSE)&&exists(target)&&ENTITY::IS_ENTITY_A_PED(target);
  bool alt=!found&&PLAYER::GET_PLAYER_INTERACTION_TARGET_ENTITY(id,reinterpret_cast<Any>(&alternate),TRUE,TRUE)&&exists(alternate)&&ENTITY::IS_ENTITY_A_PED(alternate);
  bool aiming=PAD::IS_CONTROL_PRESSED(0,0xF84FA74Fu);
  int state=trigger+2*native+4*moving+8*vehicle+16*sent+32*found+64*foot+128*alt+256*aiming;
  if(state!=last||previousWeapon!=selected){
   char line[190];
   sprintf_s(line,"RollClub %s weapon=%08X fists=%d trigger=%d lock=%d aim=%d moving=%d vehLock=%d vehSent=%d interaction=%d alternate=%d",
    foot?"foot":"chair",selected,int(fists),int(trigger),int(native),int(aiming),int(moving),int(vehicle),int(sent),int(found),int(alt));
   logLine(line);last=state;previousWeapon=selected;
  }
  return allowed&&!foot&&!moving&&fists&&(route||found||alt);
 }
};
