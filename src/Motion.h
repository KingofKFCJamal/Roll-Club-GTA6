#pragma once
#include <algorithm>
#include <cmath>
struct Motion {
 float speed=0, yaw=0;
 void step(float dt,int throttle,int turn,bool boost,bool brake,bool chaos,bool upgrade,float measured){
  if(brake){speed=yaw=0;return;}
  float top=(chaos?(boost?32.f:10.f):(boost?3.f:1.8f))*(upgrade?1.35f:1.f);
  float goal=throttle<0?-.55f*top:(throttle>0?top:0.f);
  // Avoid accumulating speed against an obstacle.
  if(std::abs(speed)>measured+.45f) speed=std::copysign(measured+.45f,speed);
  float rate=goal==0?(chaos?6.f:1.15f):speed*goal<0?(chaos?10.f:3.f):(chaos?12.f:1.7f);
  speed+=std::clamp(goal-speed,-rate*dt,rate*dt);
  if(!turn){yaw=0;return;}
  float cap=(chaos?1.85f:1.35f)/(1.f+.16f*std::abs(speed));
  if(yaw*turn<0)yaw=0;
  yaw=turn*std::min(cap,std::abs(yaw)+dt*5.f);
 }
};
