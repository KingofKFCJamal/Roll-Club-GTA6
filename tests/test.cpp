#include "../src/Motion.h"
#include <cassert>
int main(){
 for(int hz:{30,60,144})for(int direction:{-1,1})for(bool chaos:{false,true}){
  Motion m;
  auto tick=[&](int t,int steer,bool brake=false){m.step(1.f/hz,t,steer,true,brake,chaos,false,std::abs(m.speed));};
  for(int i=0;i<5*hz;i++){tick(1,direction);assert(m.yaw*direction>0&&std::abs(m.yaw)<=1.85f);}
  tick(0,0);assert(m.yaw==0&&m.speed>0);
  for(int i=0;i<7*hz;i++){tick(0,0);assert(m.yaw==0);}
  assert(m.speed==0);
  tick(-1,direction);assert(m.speed<0);
  tick(1,-direction,true);assert(m.speed==0&&m.yaw==0);
 }
}

