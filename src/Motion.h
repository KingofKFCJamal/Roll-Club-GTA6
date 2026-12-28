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

  if(std::abs(speed)>top)rate=14.f;
  speed+=std::clamp(goal-speed,-rate*dt,rate*dt);
  if(!turn){yaw=0;return;}
  float cap=(chaos?1.85f:1.35f)/(1.f+.16f*std::abs(speed));
  if(yaw*turn<0)yaw=0;
  yaw=turn*std::min(cap,std::abs(yaw)+dt*5.f);
 }
};

// Speed in m/s, orientation in degrees. Lift falls off below rotation speed.
struct Flight {
 bool active=false,landing=false,launched=false;
 float speed=0,lift=0,pitch=0,bank=0,rotationTime=0,contact=0;
 bool touchedDown(float dt,bool air){
  contact=air||!launched||rotationTime>0?0.f:contact+dt;
  return contact>.09f;
 }
 void toggle(float initial){
  if(!active){active=true;speed=std::max(initial,0.f);}
  else if(!launched)*this={};
  else landing=!landing;
 }
 float step(float dt,int stick,int turn,bool power,bool rocket,bool brake,bool air){
  launched|=air;
  rotationTime=std::max(0.f,rotationTime-dt);
  if(brake||landing||stick<0||(!power&&!rocket))rotationTime=0;
  else if(!launched&&(power||rocket)&&speed>=10.f)rotationTime=1.15f;
  float q=std::clamp(speed/11.f,0.f,1.f);
  float target=landing?-8.f:stick>0?37.f:stick*27.f;
  if(rotationTime>0)target=std::max(target,24.f);
  else if(!launched)target=0;
  pitch+=std::clamp(target-pitch,-45*dt,45*dt);
  bank+=std::clamp((air?turn*42.f:0.f)-bank,-90*dt,90*dt);
  float thrust=landing||brake?0.f:rocket?24.f:power?(air?17.f:19.f):0.f;
  float drag=.009f*speed*speed+.023f*std::abs(bank)+(air?.65f:1.8f);
  speed=std::clamp(speed+dt*(thrust-drag-(brake?13.f:0.f)-9.81f*std::sin(pitch*.0174533f)),0.f,52.f);
  float climb=speed*std::sin(pitch*.0174533f)*q*q;
  float sink=12.f*(1-q*q)+.022f*std::abs(bank)+(thrust>0?0.f:1.6f);
  float goal=landing?-std::clamp(speed*.14f,2.5f,6.f):climb-sink;
  if(!air)goal=std::max(0.f,goal);
  lift+=std::clamp(goal-lift,-10.f*dt,10.f*dt);
  if(rotationTime>0)lift=std::max(lift,11.f);
  return air?9.81f*std::tan(bank*.0174533f)/std::max(speed,9.f):turn*.85f;
 }
};
struct FlightAxes {
 float x,y;
 bool set(float fx,float fy){
  float n=std::hypot(fx,fy);
  if(!(n>.1f))return false;
  x=fx/n;y=fy/n;return true;
 }
 float correction(float degrees,float z)const{
  return std::clamp(3.f*(std::sin(degrees*.0174533f)-z),-1.2f,1.2f);
 }
};
