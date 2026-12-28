#define NOMINMAX
#include <windows.h>
#include <cstdint>
#include <cassert>
struct VhPad{WORD buttons;};
bool held(int){return false;}
bool getPadState(VhPad*){return false;}
uint32_t getGameVersion(){return 0;}
void* getGameBase(){return nullptr;}
namespace CAM{bool IS_SCREEN_FADED_IN(){return true;}}
namespace MISC{int GET_GAME_TIMER(){return 1;}float GET_FRAME_TIME(){return .016f;}}
#include "../src/HudVisibility.h"
#include <cmath>
#include <algorithm>
#include <cstdio>
static float unit;
static int calls;
float hudUnit(){return unit;}
void drawRect(float x,float y,float w,float h,uint32_t){
 assert(x>0&&x+w<1&&y>=.757f&&y+h<.919f&&w>0&&h>0);++calls;
}
void drawText(const char*,float x,float y,float size,uint32_t,int){
 assert(x>0&&x<1&&y>=.757f&&y+size<.919f);++calls;
}
#include "../src/Altimeter.h"
int main(){
 for(float u:{.75f,.5625f,.4186f,.3125f}){
  unit=u;
  for(float h:{0.f,79.9f,80.f,119.9f,120.f,888.f,9999.f,99999.f}){
   calls=0;
   drawAltimeter(h,"REARMING",h>=120,h>200,12,true,2);
   assert(calls>20&&calls<80);
  }
 }
 HudVisibility hud;
 assert(hud.visible(1000,false,false,.016f));
 assert(!hud.visible(1010,true,false,.016f));
 assert(!hud.visible(1100,false,false,.016f));
 assert(!hud.visible(2400,false,true,.016f));
 assert(!hud.visible(2800,false,false,0.f));
 assert(hud.visible(3100,false,false,.016f));
 assert(!menuVisible(0,1));
 auto mem=(uintptr_t)VirtualAlloc(nullptr,0xb000000,MEM_RESERVE|MEM_COMMIT,PAGE_READWRITE);
 assert(mem);
 auto mgr=mem+256,table=mem+512,item=mem+768,vt=mem+1024;
 const auto build=1794606036u;
 *(uintptr_t*)(mem+0x0999abd8)=mgr;
 *(uintptr_t*)(mgr+0x20)=table;
 *(uint16_t*)(mgr+0x28)=2;
 *(uint32_t*)table=0x01c46ad2u;
 *(uint32_t*)(table+16)=0x8646b488u;
 *(uintptr_t*)item=vt;
 *(uintptr_t*)(vt+0x28)=mem+0x04df8430;
 *(uint8_t*)(item+0x3a)=2;
 assert(!menuVisible(build,mem));
 for(int i=0;i<2;i++){
  auto ptr=(uintptr_t*)(table+8+i*16);
  *ptr=item;assert(menuVisible(build,mem));
  *(uint32_t*)(item+0x34)=1;assert(!menuVisible(build,mem));
  *(uint32_t*)(item+0x34)=0;*ptr=0;
 }
 *(uint8_t*)(mem+0x0abbe2e1)=1;
 assert(menuVisible(build,mem));
 VirtualFree((void*)mem,0,MEM_RELEASE);
}
