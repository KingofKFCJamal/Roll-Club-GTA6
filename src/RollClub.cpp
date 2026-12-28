#define NOMINMAX
#include "natives.h"
#include "spawnlist.h"
#include <cmath>
#include <cstdio>
#include "Motion.h"
static bool held(int k){return (GetAsyncKeyState(k)&0x8000)!=0;}
static bool edge(int k){
 static bool prev[256]{};
 bool now=held(k), hit=now&&!prev[k]; prev[k]=now; return hit;
}
static bool exists(Entity e){return e.valid()&&ENTITY::DOES_ENTITY_EXIST(e);}
#include "ChairPause.h"
#include "Parking.h"
#include "Guide.h"
#include "Dialogue.h"
#include "ChairUse.h"
#include "HudVisibility.h"
#include "Paint.h"
#include "Rockets.h"
#include "Helmet.h"
#include "ChairMarker.h"
#include "spawn.cpp"
#include "JetFight.h"
#include "FlightBelt.h"
void run(){
 ChairUse use; ChairMarker marker; Dialogue dialogue;
 FlightBelt belt; JetFight fight; Jets jets; Flight flight; Helmet helmet;
 HudVisibility hud; Parking parking; ChairPause chairPause;
 Vehicle chair{};
 Ped protectedPed{};
 int mode=0;
 bool shield=false, upgrade=false;
 ChairPaint paint; int rims=-1;
 ULONGLONG last=0, report=0; Motion motion{}; Vehicle previous{};
 logLine("Roll Club 67 loaded");
 for(;;){
  scriptWait(0);
  Ped p=PLAYER::PLAYER_PED_ID();
  bool live=exists(p);
  Vehicle v=live?PED::GET_VEHICLE_PED_IS_USING(p,FALSE):Vehicle{};
  if(v!=previous){
   belt.release();fight.freeAim=false;fight.reset();jets.clear();previous=v;motion={};flight={};helmet.clear();
   if(isChair(v)){if(chair!=v){paint={};rims=-1;}chair=v;}
  }
  bool seated=exists(chair)&&v==chair;
  if(seated)parking.tracked=chair;
  else if(live&&!ENTITY::IS_ENTITY_DEAD(p))parking.update(p);
  DWORD pid=0; GetWindowThreadProcessId(GetForegroundWindow(),&pid);
  bool focus=pid==GetCurrentProcessId();
  marker.update(parking.tracked,seated||!live||held(VK_INSERT));

  bool show=focus&&seated&&hud.gameplay();
  bool alive=seated&&!ENTITY::IS_ENTITY_DEAD(p);
  if(!alive){flight={};belt.release();}
  if(!alive||helmet.owner!=p||held(VK_INSERT))helmet.clear();
  if(show&&alive&&!held(VK_INSERT)){
   if(!helmet.owner.valid())helmet.enter(p);
   helmet.tick();
  }
  bool aimKey=edge('G'),beltKey=edge('K');
  bool interacting=use.tick(show&&alive&&!flight.active&&!chairPause.paused,p,v);
  if(edge('1')&&show&&alive&&!chairPause.paused&&!held('F')&&!interacting&&(mode==2||!held(VK_RBUTTON))){
   mode=(mode+1)%3;
   logLine(mode==2?"Gun Mode":mode?"Chaotic":"Realistic");
  }
  bool talking=dialogue.tick(mode!=2&&show&&alive&&!flight.active,p,v,focus&&live&&!v.valid()&&!ENTITY::IS_ENTITY_DEAD(p));
  if(mode==2&&alive&&!held(VK_INSERT)){
   PLAYER::DISABLE_PLAYER_FIRING(PLAYER::GET_PLAYER_INDEX(),TRUE);
   alignas(16) uint64_t hand[2]{};
   WEAPON::GET_CURRENT_PED_WEAPON(p,reinterpret_cast<Any>(hand),0,FALSE);
   constexpr unsigned unarmed=0x5595784Fu;
   if(unsigned(hand[0])&&unsigned(hand[0])!=unarmed)
    WEAPON::SET_CURRENT_PED_WEAPON(p,unarmed,TRUE,0,FALSE,FALSE,0);
   for(auto action:{"input_attack","input_attack2","input_aim","input_veh_aim","input_veh_attack",
       "input_veh_attack2","input_veh_passenger_aim","input_veh_passenger_attack","input_select_weapon",
       "input_veh_select_next_weapon","input_veh_select_prev_weapon","input_next_weapon","input_prev_weapon",
       "input_weapon_wheel_next","input_weapon_wheel_prev","input_reload","input_veh_melee_left","input_veh_melee_right"})
    PAD::DISABLE_CONTROL_ACTION(0,ChairInput::hash(action),TRUE);
  }
  paint.tick(focus&&seated&&!talking&&!interacting,v);
  if(talking||interacting){
   for(int k:{'1','2','3','5','6','7','8','9','Z','B'})edge(k);
   jets.clear();motion={};
   continue;
  }
  bool fly=edge('7'),hat=edge('8'),fit=edge('9');
  if(show&&alive&&!chairPause.paused&&!held('F')){
   if(fly)flight.toggle(motion.speed);
   if((hat||fit)&&!flight.active&&ENTITY::GET_ENTITY_SPEED(v)<.6f){
    if(fit)helmet.automatic=!helmet.automatic;
    if(hat)helmet.automatic=true;
    if(helmet.automatic)helmet.choose(hat);else helmet.restore();
    continue;
   }
  }
  bool controls=show&&alive&&!chairPause.paused&&!held('F')&&!held(VK_INSERT);
  belt.tick(p,alive&&flight.active&&!held(VK_INSERT),controls&&beltKey);
  const bool armed=mode==2,chaos=mode!=0;
  if(!armed)fight.freeAim=false;
  else if(controls&&aimKey)fight.freeAim=!fight.freeAim;
  if(show){
   if(held(VK_OEM_2))drawGuide(chaos,armed,fight.freeAim,belt.wearer.valid(),shield,upgrade,chairPause.paused,paint.label(),flight,helmet.label(),helmet.automatic);
   else drawControlTab();
  }
  if(!flight.active&&seated&&focus&&held('F'))motion={};
  if(chairPause.paused&&(!live||!seated||chairPause.rider!=p))chairPause.paused=false;
  if(!flight.active&&focus&&edge('6')&&live&&seated){
   if(!chairPause.paused&&(ENTITY::IS_ENTITY_IN_AIR(v)||ENTITY::GET_ENTITY_SPEED(v)>.6f)){
    logLine("Stop before switching to native controls");
   }else{
    if(seated&&!chairPause.paused){
     ENTITY::SET_ENTITY_VELOCITY(v,{});
     ENTITY::SET_ENTITY_ANGULAR_VELOCITY(v,{});
    }
    motion={};chairPause.toggle(p);
   }
  }
  if(focus&&!chairPause.paused){

   if(edge('2')&&seated){shield=!shield;logLine(shield?"Protection on":"Protection off");}
   if(edge('3')&&seated){upgrade=!upgrade;logLine(upgrade?"Assist on":"Assist off");}
   auto cycle=[&](int slot,int& idx){
    auto &s=kLooks[slot]; if(!s.count)return;
    idx=(idx+1)%s.count;
    _UNNAMED::_0xF8D9720AB9633C40(chair,int(s.ids[idx]));
   };

   if(edge('5')&&seated)cycle(8,rims);
  }
  if(protectedPed.valid()&&(!shield||!seated||protectedPed!=p)){
   if(exists(protectedPed))ENTITY::SET_ENTITY_INVINCIBLE(protectedPed,FALSE);
   protectedPed={};
  }
  if(seated&&shield&&!protectedPed.valid()&&ENTITY::GET_ENTITY_CAN_BE_DAMAGED(p)){
   ENTITY::SET_ENTITY_INVINCIBLE(p,TRUE);protectedPed=p;
  }
  bool deploy=flight.active&&alive&&!chairPause.paused&&!held(VK_INSERT);
  if(!alive||chairPause.paused||held(VK_INSERT)||flight.landing)fight.reset();
  else if(!armed&&fight.previousMask!=-1){
   fight.clearGuns();fight.previousMask=-1;fight.mountDelay=0;
   fight.failures[0]=fight.failures[1]=0;
  }
  if(!deploy)jets.clear();
  else if(!show)jets.extinguish();
  if(chairPause.paused||(!flight.active&&seated&&held('F')))continue;
  if(!focus||!alive){if(seated&&motion.yaw!=0)ENTITY::SET_ENTITY_ANGULAR_VELOCITY(v,{});motion={};continue;}
  const float dt=std::clamp(MISC::GET_FRAME_TIME(),0.f,.05f);
  if(dt<=0)continue;
  if(armed&&show&&!flight.landing&&!held(VK_INSERT)){
   if(!fight.mounts(p,v,dt))continue;
   if(!flight.active)fight.shoot(p,v,dt,held(VK_OEM_2));
  }
  bool jump=edge('Z'),wheel=edge('B'),brake=held(VK_SPACE)||held('X');
  int turn=int(held('A'))-int(held('D'));
  int throttle=int(held('W'))-int(held('S'));
  bool boost=held(VK_SHIFT)&&!held('F');
  auto now=GetTickCount64();
  bool air=ENTITY::IS_ENTITY_IN_AIR(v);
  if((throttle||turn||boost)&&now>=report){
   char msg[150];
   sprintf_s(msg,"RollClub drive input=%d turn=%d airborne=%d target=%.2f measured=%.2f",throttle,turn,int(air),motion.speed,ENTITY::GET_ENTITY_SPEED(v));
   logLine(msg); report=now+2000;
  }
  if(flight.active){
   if(!show)continue;
   if(flight.touchedDown(dt,air)){
    motion={};motion.speed=flight.speed;flight={};belt.release();fight.reset();jets.clear();
    ENTITY::SET_ENTITY_ANGULAR_VELOCITY(v,{});
   }else{
    bool slowing=brake||held('S');
    bool power=throttle>0||held('Z');
    if(deploy)jets.tick((power||boost)&&!slowing&&!flight.landing,p,v);
    if(!exists(v)||!exists(p)||PED::GET_VEHICLE_PED_IS_USING(p,FALSE)!=v){jets.clear();continue;}

    float measured=ENTITY::GET_ENTITY_SPEED(v);
    if(air||measured<.3f)flight.speed=std::min(flight.speed,measured+1.f);
    float yaw=flight.step(dt,int(held('Z'))-int(held('B')),turn,
      power,boost,slowing,air);
    auto forward=ENTITY::GET_ENTITY_FORWARD_VECTOR(v);
    FlightAxes axis{};
    if(!axis.set(forward.x,forward.y)){flight={};motion={};belt.release();fight.reset();jets.clear();continue;}
    float pitchRate=0,rollRate=0;
    if(air){
     auto right=ENTITY::GET_OFFSET_FROM_ENTITY_IN_WORLD_COORDS(v,{1,0,0});
     auto origin=ENTITY::GET_OFFSET_FROM_ENTITY_IN_WORLD_COORDS(v,{});
     pitchRate=axis.correction(flight.pitch,forward.z);
     rollRate=-axis.correction(flight.bank,right.z-origin.z);
    }
    ENTITY::SET_ENTITY_ANGULAR_VELOCITY(v,{axis.y*pitchRate+axis.x*rollRate,
       -axis.x*pitchRate+axis.y*rollRate,yaw});
    float speed=flight.speed*std::cos(flight.pitch*.0174533f);
    ENTITY::SET_ENTITY_VELOCITY(v,{axis.x*speed,axis.y*speed,flight.lift+(air?4.9f*dt:0.f)});
    if(deploy&&air&&!flight.landing)fight.tick(p,v,dt,!show||held(VK_OEM_2),armed);
    else if(!alive||chairPause.paused||held(VK_INSERT)||flight.landing)fight.reset();
  else if(!armed&&fight.previousMask!=-1){
   fight.clearGuns();fight.previousMask=-1;fight.mountDelay=0;
   fight.failures[0]=fight.failures[1]=0;
  }
    continue;
   }
  }
  if(brake){
   motion={};
   ENTITY::SET_ENTITY_ANGULAR_VELOCITY(v,{});
   if(!air)ENTITY::SET_ENTITY_VELOCITY(v,{});
   continue;
  }
  if(air||now-last<180){motion.yaw=0;continue;}
  bool moving=motion.speed!=0;
  motion.step(dt,throttle,turn,boost,brake,chaos,upgrade,ENTITY::GET_ENTITY_SPEED(v));

  // Explicitly clear residual spin on every grounded frame without steering.
  ENTITY::SET_ENTITY_ANGULAR_VELOCITY(v,{0,0,motion.yaw});
  if(!moving&&!throttle&&!jump&&!wheel)continue;
  float drive=motion.speed;
  auto f=ENTITY::GET_ENTITY_FORWARD_VECTOR(v);
  float side=held('N')?turn*(chaos?.65f:.2f):0.f;
  float scale=drive/std::sqrt(1+side*side);
  Vector3 velocity{scale*(f.x-side*f.y),scale*(f.y+side*f.x),drive*f.z};
  if(!brake&&(jump||wheel)&&now-last>650){
   last=now;
   if(jump)velocity.z=chaos?9.f:1.25f;
   else ENTITY::SET_ENTITY_ANGULAR_VELOCITY(v,{f.y*(chaos?3.f:.75f),-f.x*(chaos?3.f:.75f),0});
  }
  ENTITY::SET_ENTITY_VELOCITY(v,velocity);
 }
}
BOOL WINAPI DllMain(HMODULE m,DWORD reason,LPVOID){
 if(reason==DLL_PROCESS_ATTACH){DisableThreadLibraryCalls(m);scriptRegister(m,run);keyboardHandlerRegister(paintKey);}
 if(reason==DLL_PROCESS_DETACH){keyboardHandlerUnregister(paintKey);scriptUnregister(m);}
 return TRUE;
}
