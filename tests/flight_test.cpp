#include "../src/Motion.h"
#include <cassert>
#include <cstdio>
int main(){
 FlightAxes a{};
 assert(!a.set(0,0));
 for(int i=0;i<360;i++){
  float x=.8f*std::cos(i*.0174533f),y=.8f*std::sin(i*.0174533f);
  assert(a.set(x,y));
  assert(std::abs(a.x*y-a.y*x)<.00001f && a.x*x+a.y*y>0);
 }
 for(int hz:{30,60,144}){
  float dt=1.f/hz;Flight f;f.toggle(0);
  for(int i=0;i<hz;i++)f.step(dt,1,0,false,false,false,false);
  assert(f.speed==0&&f.lift==0);
  for(int i=0;i<2*hz;i++)f.step(dt,0,0,true,false,false,false);
  assert(f.speed>12&&f.lift>=5.5f);
  Flight start;start.toggle(0);
  for(int i=0;i<hz && start.lift==0;i++)start.step(dt,0,0,true,false,false,false);
  assert(start.lift>=5.5f);
  start.step(dt,0,0,true,false,false,true);
  assert(!start.touchedDown(dt,false)&&start.lift>=5.5f);
  Flight climb;climb.toggle(0);
  float altitude=0;
  for(int i=0;i<5*hz;i++){
   bool airborne=altitude>0;
   assert(!climb.touchedDown(dt,airborne));
   climb.step(dt,1,0,true,false,false,airborne);
   altitude+=dt*climb.lift;
   if(i==2*hz)assert(altitude>14);
  }
  assert(altitude>55&&climb.lift>14);
  printf("%d fps: %.1f m after 5s, %.1f m/s vertical\n",hz,altitude,climb.lift);
  for(int i=0;i<3*hz;i++)climb.step(dt,0,0,true,false,false,true);
  assert(climb.lift==0&&climb.speed>15);
  for(int i=0;i<hz;i++)climb.step(dt,0,0,false,false,false,true);
  assert(climb.lift<0);
  for(int i=0;i<hz;i++)f.step(dt,1,1,true,false,false,true);
  assert(f.bank>30&&f.lift>0);
  float speed=f.speed;
  for(int i=0;i<2*hz;i++)f.step(dt,0,0,false,false,false,true);
  assert(f.lift<0&&f.speed<speed&&f.bank==0);
  for(int i=0;i<3*hz;i++)f.step(dt,1,0,false,false,true,true);
  assert(f.speed==0&&f.lift<-10);
  f.toggle(0);assert(f.landing);
 }
}
