#pragma once
// Read F even off-chair so the press that enters the chair cannot use an item.
struct ChairUse {
 bool wasDown=false,usingItem=false,exiting=false,doorReady=false;
 uint64_t guardUntil=0;
 int last=-1;
 bool tick(bool allowed,Ped player,Vehicle chair){
  using namespace ChairInput;
  constexpr unsigned leave=hash("input_veh_exit"),pickup=hash("input_pickup"),
   context=hash("input_context"),yellow=hash("input_context_y"),
   focusedY=hash("input_interact_lockon_y");
  static_assert(leave==0xFEFAB9B4u&&pickup==0xE6360A8Eu&&yellow==0xD51B784Fu);
  bool down=held('F'),press=down&&!wasDown;
  if(wasDown&&!down&&!exiting)guardUntil=GetTickCount64()+250;
  wasDown=down;
  if(!allowed){doorReady=usingItem=exiting=false;last=-1;return false;}
  if(press)exiting=held(VK_SHIFT);
  else if(!down&&exiting){exiting=false;last=-1;return false;}
  if(!down){usingItem=false;last=-1;}
  // Both seat actions share the launcher's Y binding. Block before the press
  // and through release, including the frame after a queued context action.
  VhPad pad{};
  bool padExit=!down&&getPadState(&pad)&&(pad.buttons&0x8000)!=0;
  bool permit=exiting||(!down&&(held(VK_SHIFT)||padExit)&&GetTickCount64()>=guardUntil);
  for(unsigned action:{leave,hash("input_enter")}){
   if(permit)PAD::ENABLE_CONTROL_ACTION(0,action,TRUE);
   else PAD::DISABLE_CONTROL_ACTION(0,action,TRUE);
  }
  if(permit)return false;
  if(ENTITY::IS_ENTITY_IN_AIR(chair)){usingItem=doorReady=false;return false;}
  if(!doorReady||press){
   PED::SET_PED_IS_IGNORED_BY_AUTO_OPEN_DOORS(player,FALSE);
   doorReady=true;
  }
  if(ENTITY::GET_ENTITY_SPEED(chair)>.75f){usingItem=false;return false;}
  for(unsigned action:{context,yellow,pickup,focusedY})
   PAD::ENABLE_CONTROL_ACTION(0,action,TRUE);
  if(press)usingItem=true;
  if(!usingItem)return false;
  alignas(16) Entity target{};
  bool valid=PLAYER::GET_PLAYER_INTERACTION_TARGET_ENTITY(PLAYER::GET_PLAYER_INDEX(),
   reinterpret_cast<Any>(&target),FALSE,FALSE)&&exists(target);
  bool object=valid&&ENTITY::IS_ENTITY_AN_OBJECT(target);
  bool ped=valid&&ENTITY::IS_ENTITY_A_PED(target);
  bool observedContext=PAD::IS_CONTROL_PRESSED(0,context);
  bool observedY=PAD::IS_CONTROL_PRESSED(0,yellow);
  bool observedPickup=PAD::IS_CONTROL_PRESSED(0,pickup);
  int state=object+2*ped+4*observedContext+8*observedY+16*observedPickup;
  if(!ped){
   // Preserve game-controlled hold durations and release. Never grant inventory or unlock doors.
   if(!held(VK_RBUTTON)&&!ped)
    PAD::SET_CONTROL_VALUE_NEXT_FRAME(0,vehicleFocus,1.f);
   if(object)PAD::SET_CONTROL_VALUE_NEXT_FRAME(0,focusedY,1.f);
   PAD::SET_CONTROL_VALUE_NEXT_FRAME(0,context,1.f);
   PAD::SET_CONTROL_VALUE_NEXT_FRAME(0,yellow,1.f);
   PAD::SET_CONTROL_VALUE_NEXT_FRAME(0,pickup,1.f);
  }
  if(last!=state){
   char line[150];
   sprintf_s(line,"RollClub use object=%d ped=%d context=%d contextY=%d pickup=%d",
    int(object),int(ped),int(observedContext),int(observedY),int(observedPickup));
   logLine(line);last=state;
  }
  return true;
 }
};
