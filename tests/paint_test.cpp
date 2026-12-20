#include <cassert>
#include <cstdio>
#include "spawnlist.h"
using DWORD=unsigned long;using WORD=unsigned short;using BYTE=unsigned char;using BOOL=int;using Vehicle=int;
constexpr int VK_NUMPAD4=100;
int sent=0;uint32_t ids[5];
void logLine(const char*){}

using Any=uint64_t;using ULONGLONG=uint64_t;
int now=0,color=1,kit=0,removed=0;
int GetTickCount64(){return now;}
namespace VEHICLE{
 void GET_VEHICLE_COLOURS(int v,Any a,Any b){assert(v==17);*(Any*)a=color;*(Any*)b=5;}
 void SET_VEHICLE_MOD_KIT(int v,int k){assert(v==17&&k==0);kit++;}
 void SET_VEHICLE_DIRT_LEVEL(int v,float d){assert(v==17&&d==0);}
}
namespace _UNNAMED{
 void _0xF8D9720AB9633C40(int v,int id){assert(v==17);ids[sent++]=id;}
 void _0xBAF45734DD937C4E(int v,int){assert(v==17);removed++;}
}
#include "../src/Paint.h"
int main(){
 ChairPaint p;
 paintKey('4',1,0,0,0,0,0);p.tick(false,0);p.tick(true,17);assert(sent==0);
 for(int n=0;n<22;++n){
  sent=0;int key=n%2?'4':VK_NUMPAD4;
  paintKey(key,1,0,0,0,0,0);paintKey(key,1,0,0,0,1,0);paintKey(key,1,0,0,0,1,1);
  p.tick(true,17);assert(sent==1&&p.index==(n+2)%11&&ids[0]==kLooks[0].ids[p.index]);
  if(n%2)color++;
  now+=460;p.tick(true,17);
  assert(sent==(n%2?1:2));
  now+=550;p.tick(true,17);assert(!p.due);
 }
 assert(kit==1&&removed==32);
}

