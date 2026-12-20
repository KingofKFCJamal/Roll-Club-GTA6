#include <cmath>
#include <cassert>
#include <cstdint>
using ULONGLONG=uint64_t;
struct Vector3{float x,y,z;};
using Vehicle=int;using Ped=int;
int now,nearby,count;bool missing;
int GetTickCount64(){return now;}
bool exists(int v){return v!=0&&!(v==2&&missing);}
void logLine(const char*){}
Vector3 pos{};
namespace ENTITY{bool IS_ENTITY_DEAD(int){return false;}Vector3 GET_ENTITY_COORDS(int,bool){return pos;}}
namespace VEHICLE{int GET_CLOSEST_VEHICLE(Vector3,float,int,int){return nearby;}}
namespace vh{template<class T>T invoke(uint64_t,int v){return v==2?0x7F6580222551992Eull:0;}}
#define TRUE 1
bool spawnVehicle(uint64_t key,Vector3 at,float h,int*out){
 assert(key==0x7F6580222551992Eull&&at.x==-2336.10645f&&at.y==-5555.48779f&&at.z==3.16457438f&&h==2.65742731f);
 ++count;*out=2;missing=false;return true;
}
#include "../src/Parking.h"
int main(){
 Parking p;
 auto step=[&](){now+=16000;p.update(1);};
 step();assert(!count);
 pos=home;step();assert(!count);
 pos.x+=10;nearby=3;step();assert(!count);
 nearby=0;step();step();assert(count==1);
 missing=true;step();assert(count==2);
 Parking reload;nearby=2;reload.update(1);assert(reload.tracked==2&&count==2);
}

