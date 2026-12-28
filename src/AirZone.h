#pragma once
#include <cmath>
#include <algorithm>
struct AirZone {
 bool engaged=false;
 float high=0,low=0;
 bool update(float dt,float meters,int stars){
  if(stars<4){*this={};return false;}
  if(!std::isfinite(meters)||meters<0){*this={};return false;}
  high=meters>=120?high+dt:0;
  low=meters<80?low+dt:0;
  if(high>=.5f)engaged=true;
  if(low>=1.f)engaged=false;
  return engaged;
 }
};
struct PilotTask {
 enum Action { Wait, Follow, Warn, Final, Attack, Combat, Retire };
 float missing=0,elapsed=0,probe=0;
 bool assigned=false,warned=false,finalCall=false,hostile=false,fallback=false;
 Action step(float dt,bool seated,bool missionActive,float range,float height){
  if(!seated){
   missing+=dt;
   return missing>=1.5f?Retire:Wait;
  }
  missing=0;
  if(!assigned){assigned=true;return Follow;}
  if(hostile){
   probe=missionActive?0.f:probe+dt;
   if(!fallback&&probe>=4.f){fallback=true;return Combat;}
   return Wait;
  }
  if(height<80||range>750)return Wait;
  elapsed+=dt;
  if(!warned&&elapsed>=3){warned=true;return Warn;}
  if(!finalCall&&elapsed>=15){finalCall=true;return Final;}
  if(elapsed>=23){hostile=true;return Attack;}
  return Wait;
 }
};
struct AirRecovery {
 float stuck=0,cooldown=0;
 enum Action { Cruise, PullUp, Replace };
 Action update(float dt,float speed,float nose,float range,float clearance){
  cooldown=std::max(0.f,cooldown-dt);
  stuck=speed<4?stuck+dt:0;
  if(range>850)return Replace;
  if(stuck>1.5f){stuck=0;return PullUp;}
  if(cooldown<=0&&(nose<-.55f||(clearance>0&&clearance<75&&nose<-.06f))){
   cooldown=1.5f;return PullUp;
  }
  return Cruise;
 }
};
struct Pursuit {
 float tracking=0,escape=0,yaw=0,pitch=0,alignment=0;
 bool locked=false;
 void steer(float dt,float fx,float fy,float fz,float x,float y,float z,float range,bool hostile,bool clear){
  alignment=(fx*x+fy*y+fz*z)/std::max(range,.01f);
  escape=std::max(0.f,escape-dt);
  if(range<48&&escape<=0)escape=2.6f;
  yaw=escape>0?0.f:std::clamp(2.f*std::atan2(fx*y-fy*x,fx*x+fy*y),-1.15f,1.15f);
  float angle=escape>0?.16f:std::clamp(std::atan2(z+(hostile?0.f:15.f),std::hypot(x,y)),-.45f,.6f);
  pitch=std::clamp(2.f*(angle-std::asin(std::clamp(fz,-1.f,1.f))),-.7f,.7f);
  tracking=hostile&&clear&&escape<=0&&range<350&&alignment>(locked?.94f:.97f)?tracking+dt:0;
  locked=tracking>=.18f;
 }
};
