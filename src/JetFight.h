#pragma once
#include "AirZone.h"
#include "ChairGuns.h"
#include "Altimeter.h"
#include <mmsystem.h>
#pragma comment(lib,"winmm.lib")
struct JetFight {
 MountWeapon guns[2]{};
 bool freeAim=false;
 float mountDelay=0,report=0,attackDelay=0;
 AirRecovery recovery{};
 Pursuit pursuit{};
 bool replacing=false;
 int failures[2]{},previousMask=-1;
 float noseDelay=0;
 static void radio(int index){
  wchar_t path[MAX_PATH]{};
  HMODULE hook=GetModuleHandleW(L"ViceHook.dll");
  if(!hook||GetModuleFileNameW(hook,path,MAX_PATH)>=MAX_PATH)return;
  auto slash=wcsrchr(path,L'\\');
  if(!slash)return;
  slash[1]=0;
  wchar_t file[40];

  swprintf_s(file,L"RollClub-Radio%d.wav",index);
  if(wcslen(path)+wcslen(file)<MAX_PATH){
   wcscat_s(path,file);
   if(!PlaySoundW(path,nullptr,SND_ASYNC|SND_FILENAME|SND_NODEFAULT))logLine("RollClub radio unavailable");
  }
 }
 void clearGuns(){for(auto& g:guns)g.clear();}
 bool mounts(Ped p,Vehicle v,float dt){
  mountDelay=std::max(0.f,mountDelay-dt);
  if(mountDelay>0)return true;
  int mask=int(guns[0].visible(v))+2*int(guns[1].visible(v));
  if(mask!=previousMask){
   char msg[120];sprintf_s(msg,"RollClub mounted and visible left=%d right=%d",mask&1,mask>>1);
   logLine(msg);previousMask=mask;
  }
  if(mask==3){mountDelay=.35f;return true;}
  for(int i=0;i<2;++i){
   if((mask&(1<<i))||failures[i]>=4)continue;
   int side=i?1:-1;
   bool ok=false;
   if(failures[i]==0||failures[i]==2)ok=guns[i].direct(v,p,side);
   else if(mask){
    ok=guns[i].duplicate(guns[1-i],v,p,side);
    logLine(ok?"RollClub copied working weapon model":"RollClub model copy unavailable");
   }else ok=guns[i].create(p,v,side,failures[i]==1);
   if(!ok)++failures[i];
   mountDelay=ok?.12f:(i==0&&failures[i]==1?.3f:1.5f);
   return false;
  }
  failures[0]=failures[1]=0;mountDelay=12.f;return true;
 }
 AirZone zone{};
 PilotTask ai{};
 Vehicle jet{};
 Ped pilot{};
 float delay=0,gun=0;
 float inspect=0;bool missionActive=false;
 void remove(){
  if(exists(pilot)&&!PED::IS_PED_A_PLAYER(pilot))PED::DELETE_PED(reinterpret_cast<Any>(&pilot));
  if(exists(jet)&&PED::GET_VEHICLE_PED_IS_USING(PLAYER::PLAYER_PED_ID(),FALSE)!=jet)
   VEHICLE::DELETE_VEHICLE(reinterpret_cast<Any>(&jet));
  pilot={};jet={};ai={};inspect=attackDelay=0;missionActive=false;recovery={};pursuit={};replacing=false;
 }
 void reset(){
  if(jet.valid()||pilot.valid())remove();
  clearGuns();zone={};ai={};replacing=false;failures[0]=failures[1]=0;previousMask=-1;noseDelay=report=0;delay=gun=mountDelay=0;
 }
 static bool rider(Ped p,Vehicle v){
  return exists(p)&&exists(v)&&PLAYER::PLAYER_PED_ID()==p&&!ENTITY::IS_ENTITY_DEAD(p)&&
    PED::GET_VEHICLE_PED_IS_USING(p,FALSE)==v&&ENTITY::IS_ENTITY_IN_AIR(v)&&!held(VK_INSERT);
 }
 bool spawn(Ped p,Vehicle v){
  auto start=ENTITY::GET_OFFSET_FROM_ENTITY_IN_WORLD_COORDS(v,ai.hostile?Vector3{22,-145,0}:Vector3{85,15,0});
  start.z=ENTITY::GET_ENTITY_COORDS(v,TRUE).z+(ai.hostile?18.f:65.f);
  float heading=ENTITY::GET_ENTITY_HEADING(v);
  if(!spawnVehicle(0x6C0088BE0B1440A1ull,start,heading,&jet)||!exists(jet)||!rider(p,v))return false;
  ENTITY::FREEZE_ENTITY_POSITION(jet,TRUE);
  ENTITY::SET_ENTITY_SHOULD_FREEZE_WAITING_ON_COLLISION(jet,FALSE);
  ENTITY::SET_ENTITY_LOD_DIST(jet,1000);

  start.z+=3;
  if(!spawnPed(0x6CDD53B4F85A54FCull,start,heading,&pilot)||!exists(pilot)||!exists(jet)||!rider(p,v))return false;
  PED::SET_PED_INTO_VEHICLE(pilot,jet,-1);
  PED::SET_DRIVER_ABILITY(pilot,1.f);
  logLine("RollClub Lazer intercept launched");
  return true;
 }
 void launch(){
  auto r=ENTITY::GET_ENTITY_ROTATION(jet,2);
  ENTITY::SET_ENTITY_ROTATION(jet,{0,0,r.z},2,TRUE);
  ENTITY::SET_ENTITY_ANGULAR_VELOCITY(jet,{});
  ENTITY::FREEZE_ENTITY_POSITION(jet,FALSE);
  PHYSICS::ACTIVATE_PHYSICS(jet);
  VEHICLE::SET_VEHICLE_ENGINE_ON(jet,TRUE,TRUE,FALSE);
  auto nose=ENTITY::GET_ENTITY_FORWARD_VECTOR(jet);
  ENTITY::SET_ENTITY_VELOCITY(jet,{nose.x*59.f,nose.y*59.f,9.f});
 }
 bool recover(float dt,float range){
  auto nose=ENTITY::GET_ENTITY_FORWARD_VECTOR(jet);
  auto action=recovery.update(dt,ENTITY::GET_ENTITY_SPEED(jet),nose.z,range,ENTITY::GET_ENTITY_HEIGHT_ABOVE_GROUND(jet,TRUE));
  if(action==AirRecovery::Replace){
   PilotTask saved=ai;
   remove();ai=saved;ai.assigned=false;ai.missing=ai.probe=0;ai.fallback=false;
   replacing=true;delay=1.5f;
   logLine("RollClub patrol beyond 850m; preserving warning state");return true;
  }
  if(action==AirRecovery::PullUp){launch();logLine("RollClub pilot speed or dive recovery");}
  return false;
 }
 static void mark(Vector3 pt,const char* label,uint32_t color){
  alignas(16) float x[4]{},y[4]{};
  if(GRAPHICS::GET_SCREEN_COORD_FROM_WORLD_COORD(pt,reinterpret_cast<Any>(x),reinterpret_cast<Any>(y))&&
    *x>.02f&&*x<.98f&&*y>.02f&&*y<.97f)drawText(label,*x,*y-.013f,.023f,color,1);
 }
 void tick(Ped p,Vehicle v,float dt,bool guide,bool armed){
  noseDelay=std::max(0.f,noseDelay-dt);
  int count=int(guns[0].attached(v))+int(guns[1].attached(v));

  attackDelay=std::max(0.f,attackDelay-dt);
  float h=ENTITY::GET_ENTITY_HEIGHT_ABOVE_GROUND(v,TRUE);
  int stars=PLAYER::GET_PLAYER_WANTED_LEVEL(p);
  if(stars>=4&&(!std::isfinite(h)||h<0))return;
  bool active=zone.update(dt,h,stars);
  if(stars<4)delay=0;
  if((!active)&&(jet.valid()||replacing)){remove();delay=0;}
  delay=std::max(0.f,delay-dt);


  if(active&&jet.valid()&&(!exists(jet)||!exists(pilot)||ENTITY::IS_ENTITY_DEAD(jet)||ENTITY::IS_ENTITY_DEAD(pilot))){
   remove();delay=15;
  }
  if(!guide){
   const char* status=!active?"CLEAR":jet.valid()?(pursuit.locked?"LOCKED":ai.hostile?"HOSTILE":"ESCORT"):delay>0?"REARMING":"INBOUND";
   drawAltimeter(h,status,active,ai.hostile,ai.warned&&!ai.hostile?int(std::ceil(23.f-ai.elapsed)):0,armed,count,stars>=4);
  }

  if(active&&(h>=120||replacing)&&!jet.valid()&&delay<=0){
   if(!spawn(p,v)){remove();delay=10;logLine("RollClub intercept unavailable, retry in 10s");}
   return;
  }
  if(exists(jet)){
   auto a=ENTITY::GET_ENTITY_COORDS(jet,TRUE),b=ENTITY::GET_ENTITY_COORDS(v,TRUE);
   float x=b.x-a.x,y=b.y-a.y,z=b.z-a.z;
   float range=std::hypot(x,y,z);
   if(ai.assigned&&recover(dt,range))return;
   // Pairwise, one frame only. Keep world collision and weapon damage intact.
   ENTITY::SET_ENTITY_NO_COLLISION_ENTITY(jet,v,TRUE);
   ENTITY::SET_ENTITY_NO_COLLISION_ENTITY(jet,p,TRUE);
   bool seated=VEHICLE::GET_PED_IN_VEHICLE_SEAT(jet,-1)==pilot;
   inspect-=dt;
   if(seated&&ai.assigned&&inspect<=0){
    inspect=1.f;
    auto mission=TASK::GET_ACTIVE_VEHICLE_MISSION_TYPE(jet);
    bool combat=PED::IS_PED_IN_COMBAT(pilot,p)!=FALSE;
    if(PED::IS_PED_SHOOTING(pilot))logLine("RollClub pilot firing confirmed");
    missionActive=mission==6||combat;
    char msg[128];
    sprintf_s(msg,"RollClub native jet mission=%u combat=%d range=%.0f speed=%.1f aim=%.2f lock=%d",
       unsigned(mission),int(combat),range,ENTITY::GET_ENTITY_SPEED(jet),pursuit.alignment,int(pursuit.locked));
    logLine(msg);
   }
   switch(ai.step(dt,seated,missionActive,range,h)){
    case PilotTask::Follow:
     launch();
     replacing=false;
     if(ai.hostile)TASK::TASK_VEHICLE_CHASE(pilot,p,0);
     else TASK::TASK_VEHICLE_FOLLOW(pilot,jet,v,48.f,0,65,FALSE);
     PED::SET_PED_KEEP_TASK(pilot,TRUE);
     logLine(ai.hostile?"RollClub replacement pursuing":"RollClub patrol following");
     break;
    case PilotTask::Warn:radio(0);break;
    case PilotTask::Final:radio(1);break;
    case PilotTask::Attack:
     radio(2);
     logLine("RollClub requesting pilot combat");
     TASK::TASK_VEHICLE_CHASE(pilot,p,0);
     PED::SET_PED_KEEP_TASK(pilot,TRUE);
     attackDelay=.75f;
     logLine("RollClub pilot chase requested");
     break;
    case PilotTask::Combat:
     TASK::TASK_VEHICLE_CHASE(pilot,p,0);
     PED::SET_PED_KEEP_TASK(pilot,TRUE);
     attackDelay=.5f;
     logLine("RollClub pilot pursuit retried");
     break;
    case PilotTask::Retire:
     logLine("RollClub pilot lost seat");
     remove();delay=12;return;
    default:break;
   }
   if(seated){
    auto n=ENTITY::GET_ENTITY_FORWARD_VECTOR(jet);
    float flat=std::max(.01f,std::hypot(n.x,n.y));
    bool clear=ai.hostile&&range<350&&(ENTITY::HAS_ENTITY_CLEAR_LOS_TO_ENTITY(jet,v,TRUE,FALSE)||
      ENTITY::HAS_ENTITY_CLEAR_LOS_TO_ENTITY(jet,p,TRUE,FALSE));
    bool wasLocked=pursuit.locked;
    pursuit.steer(dt,n.x,n.y,n.z,x,y,z,range,ai.hostile,clear);
    if(wasLocked!=pursuit.locked)logLine(pursuit.locked?"RollClub jet locked":"RollClub jet lost lock");
    float bank=ENTITY::GET_OFFSET_FROM_ENTITY_IN_WORLD_COORDS(jet,{1,0,0}).z-a.z;
    float roll=std::clamp(2.f*(bank-.45f*pursuit.yaw),-1.f,1.f);
    ENTITY::SET_ENTITY_ANGULAR_VELOCITY(jet,{(n.y*pursuit.pitch+n.x*roll)/flat,
      (-n.x*pursuit.pitch+n.y*roll)/flat,pursuit.yaw});
    float speed=ENTITY::GET_ENTITY_SPEED(jet);
    float floorSpeed=std::clamp(ENTITY::GET_ENTITY_SPEED(v)+(range-105)*.22f,42.f,95.f);
    if(speed<floorSpeed){
     float thrust=std::min(floorSpeed,std::max(38.f,speed+35.f*dt));
     ENTITY::SET_ENTITY_VELOCITY(jet,{n.x*thrust,n.y*thrust,n.z*thrust});
    }
    if(pursuit.locked&&attackDelay<=0){
     attackDelay=4.f;
     TASK::TASK_VEHICLE_SHOOT_AT_PED(pilot,p,1.f);
     logLine("RollClub pilot weapon order");
    }
    if(pursuit.locked&&noseDelay<=0){
      auto muzzle=ENTITY::GET_OFFSET_FROM_ENTITY_IN_WORLD_COORDS(jet,{0,12,0});
      auto f=ENTITY::GET_ENTITY_FORWARD_VECTOR(v);
      float lead=range/900.f*ENTITY::GET_ENTITY_SPEED(v);
      Vector3 aim{b.x+f.x*lead,b.y+f.y*lead,b.z+f.z*lead};
      MISC::SHOOT_SINGLE_BULLET_BETWEEN_COORDS_IGNORE_ENTITY(muzzle,aim,12,TRUE,0x2F824957u,pilot,TRUE,900.f,FALSE,jet,Entity{});
      noseDelay=.22f;
      logLine("RollClub interceptor projectile requested");
    }
   }
   if(!guide){
    char tag[40];sprintf_s(tag,pursuit.locked?"LOCK %.0f m":"< %.0f m >",range);
    mark(a,tag,ai.hostile?0xFF755FFF:0xFFCA78FF);
   }
  }
  if(armed)shoot(p,v,dt,guide);
 }
 void shoot(Ped p,Vehicle v,float dt,bool guide){
  report=std::max(0.f,report-dt);
  gun=std::max(0.f,gun-dt);
  bool ready=guns[0].attached(v)||guns[1].attached(v);
  auto point=ENTITY::GET_OFFSET_FROM_ENTITY_IN_WORLD_COORDS(v,MountWeapon::sight());
  if(!guide&&ready){
   if(freeAim){
    float u=hudUnit();
    drawRect(.5f-.002f*u,.498f,.004f*u,.004f,0x62E6C3FF);
    for(int side:{-1,1})drawRect(.5f+(side*.010f-.003f)*u,.499f,.006f*u,.002f,0xFFFFFFFF);
   }else mark(point,"+",0x62E6C3FF);
  }
  VhPad pad{};
  bool firing=held(VK_LBUTTON)||(getPadState(&pad)&&pad.rightTrigger>80);
  if(guide||!ready)return;
  bool shootNow=firing&&gun<=0;
  Vector3 center{};
  if(shootNow&&freeAim){
   auto camera=CAM::GET_FINAL_RENDERED_CAM_COORD();
   auto rotation=CAM::GET_FINAL_RENDERED_CAM_ROT(2);
   if(!MountWeapon::cameraLine(camera,rotation,ENTITY::GET_ENTITY_COORDS(v,TRUE),center,point))return;
   auto project=[](Vector3 pos,float& x,float& y){
    alignas(16) float sx[4]{},sy[4]{};
    if(!GRAPHICS::GET_SCREEN_COORD_FROM_WORLD_COORD(pos,reinterpret_cast<Any>(sx),reinterpret_cast<Any>(sy)))return false;
    x=*sx;y=*sy;return std::isfinite(x+y);
   };
   float x0=-1,y0=-1,x1=-1,y1=-1,x2=-1,y2=-1;
   if(report<=0)project(point,x0,y0);
   bool calibrated=MountWeapon::centerLine(rotation,center,point,project);
   if(report<=0){
    project(center,x1,y1);project(point,x2,y2);
    char msg[192];
    sprintf_s(msg,"RollClub camera calibrated=%d raw=%.5f,%.5f near=%.5f,%.5f far=%.5f,%.5f yaw=%.1f pitch=%.1f",
     int(calibrated),x0,y0,x1,y1,x2,y2,rotation.z,rotation.x);
    logLine(msg);
   }
   if(!calibrated){
    gun=.03f;
    if(report<=0){report=.25f;logLine("RollClub withheld off-center shot");}
    return;
   }
  }
  if(shootNow){
   gun=.105f;
   if(report<=0){
    report=1.f;
    logLine(freeAim?"RollClub mounted camera fire":"RollClub mounted fixed fire");
   }
   for(const auto& g:guns)if(g.attached(v))g.fire(p,v,point,freeAim?&center:nullptr);
  }
 }
};
