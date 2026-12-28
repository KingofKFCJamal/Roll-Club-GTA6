#include "../src/AirZone.h"
#include <cassert>
#include <cstdio>
int main(){
 for(int hz:{30,60,144}){
  float dt=1.f/hz;
  AirZone z;
  for(int stars=0;stars<4;stars++)
   for(int i=0;i<2*hz;i++)assert(!z.update(dt,250,stars));
  for(int i=0;i<hz;i++)z.update(dt,150,5);
  assert(z.engaged);
  assert(!z.update(dt,150,3)&&!z.engaged&&z.high==0);
  assert(!z.update(dt,150,4));
  for(int i=0;i<3*hz;i++)assert(!z.update(dt,119,4));
  for(int i=0;i<hz/3;i++)assert(!z.update(dt,121,4));
  for(int i=0;i<hz;i++)z.update(dt,123,4);
  assert(z.engaged);
  for(int i=0;i<hz/2;i++)assert(z.update(dt,79,4));
  for(int i=0;i<hz;i++)assert(z.update(dt,95,4));
  for(int i=0;i<hz*2;i++)z.update(dt,60,4);
  assert(!z.engaged);
  AirRecovery guard;
  assert(guard.update(dt,58,0,130,180)==AirRecovery::Cruise);
  assert(guard.update(dt,51,-.6f,130,180)==AirRecovery::PullUp);
  assert(guard.update(dt,51,-.6f,130,180)==AirRecovery::Cruise);
  assert(guard.update(dt,45,0,380,180)==AirRecovery::Cruise);
  for(int i=0;i<2*hz;i++)guard.update(dt,0,0,130,180);
  assert(guard.update(dt,0,0,130,180)!=AirRecovery::Replace);
  assert(guard.update(dt,50,0,900,180)==AirRecovery::Replace);
  Pursuit q;
  q.steer(dt,0,1,0,-130,0,0,130,true,true);assert(q.yaw>0&&!q.locked);
  for(int k=0;k<hz;k++)q.steer(dt,0,1,0,0,130,0,130,true,true);
  assert(q.locked);
  q.steer(dt,0,1,0,0,130,0,130,true,false);assert(!q.locked);
  q.steer(dt,0,1,0,0,35,0,35,true,true);assert(q.escape>0&&!q.locked);
  PilotTask ai;
  for(int i=0;i<hz;i++)assert(ai.step(dt,false,false,400,130)==PilotTask::Wait);
  assert(ai.step(dt,true,false,400,130)==PilotTask::Follow);
  int warnings=0,finals=0,attacks=0,fallbacks=0;
  for(int i=0;i<30*hz;i++){
   auto act=ai.step(dt,true,false,400,130);
   if(act==PilotTask::Warn){warnings++;assert(!ai.hostile);}
   if(act==PilotTask::Final){finals++;assert(warnings==1&&!ai.hostile);}
   if(act==PilotTask::Attack){attacks++;assert(finals==1&&i>22*hz);}
   if(act==PilotTask::Combat){fallbacks++;assert(attacks==1);}
   if(i==20*hz){
    PilotTask compliant=ai;
    for(int j=0;j<5*hz;j++)assert(compliant.step(dt,true,false,400,65)==PilotTask::Wait);
    assert(!compliant.hostile);
   }
  }
  assert(warnings==1&&finals==1&&attacks==1&&fallbacks==1);
  for(int i=0;i<hz*2;i++)ai.step(dt,false,false,400,130);
  assert(ai.step(dt,false,false,400,130)==PilotTask::Retire);
  printf("Escort and warning sequence passed at %d Hz\n",hz);
 }
}
