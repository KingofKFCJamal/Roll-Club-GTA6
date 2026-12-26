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
#include "HudVisibility.h"
#include "Paint.h"
void run(){
 HudVisibility hud; Parking parking; ChairPause chairPause;
 Vehicle chair{};
 Ped protectedPed{};
 bool chaos=false, shield=false, upgrade=false;
 ChairPaint paint; int rims=-1;
 ULONGLONG last=0, report=0; Motion motion{}; Vehicle previous{};
 logLine("Roll Club 29 loaded");
 for(;;){
  scriptWait(0);
  Ped p=PLAYER::PLAYER_PED_ID();
  bool live=exists(p);
  Vehicle v=live?PED::GET_VEHICLE_PED_IS_USING(p,FALSE):Vehicle{};
  if(v!=previous){
   previous=v;motion={};
   if(isChair(v)){if(chair!=v){paint={};rims=-1;}chair=v;}
  }
  bool seated=exists(chair)&&v==chair;
  if(seated)parking.tracked=chair;
  else if(live&&!ENTITY::IS_ENTITY_DEAD(p))parking.update(p);
  DWORD pid=0; GetWindowThreadProcessId(GetForegroundWindow(),&pid);
  bool focus=pid==GetCurrentProcessId();
  paint.tick(focus&&seated,v);
  if(focus&&seated&&hud.gameplay()){
   if(held(VK_OEM_2))drawGuide(chaos,shield,upgrade,chairPause.paused,paint.label());
   else drawControlTab();
  }
  if(seated&&focus&&held('F'))motion={};
  if(chairPause.paused&&(!live||!seated||chairPause.rider!=p))chairPause.paused=false;
  if(focus&&edge('6')&&live&&seated){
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
   if(edge('1')&&seated){chaos=!chaos;logLine(chaos?"Chaotic":"Realistic");}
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
  if(chairPause.paused||(seated&&held('F')))continue;
  if(!focus||!seated){if(seated&&motion.yaw!=0)ENTITY::SET_ENTITY_ANGULAR_VELOCITY(v,{});motion={};continue;}
  const float dt=std::clamp(MISC::GET_FRAME_TIME(),0.f,.05f);
  if(dt<=0)continue;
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
 if(reason==DLL_PROCESS_ATTACH){DisableThreadLibraryCalls(m);scriptRegister(m, [](){
        // Some hosts start fibers before the native table is populated.
        // Bound the delay for hosts without this particular timer hash.
        for (int tries=0; tries<120 && !nativeExists(0x582C0998B0981713ull); ++tries)
            scriptWait(0);
        logLine("RollClub: runner preview entering run");
        run();
    });keyboardHandlerRegister(paintKey);}
 if(reason==DLL_PROCESS_DETACH){keyboardHandlerUnregister(paintKey);scriptUnregister(m);}
 return TRUE;
}
