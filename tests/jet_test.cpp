#include <cstdint>
#include <initializer_list>
#include <cassert>
using Object=int;using Ped=int;using Vehicle=int;using ULONGLONG=uint64_t;using Any=uintptr_t;
struct Vector3{float x,y,z;};
constexpr int VK_INSERT=45,TRUE=1,FALSE=0;
int created=0,deleted=0,starts=0,stops=0,seat=1,fail=0;
bool burning[32]{},attached[32]{};
bool held(int){return false;}
bool exists(int o){return o!=0;}
void logLine(const char*){}
uint64_t now=1;
auto GetTickCount64(){return now;}
bool spawnObject(uint64_t,Vector3,Object* o){if(fail==created+1)return false;*o=++created;return true;}
namespace PLAYER{int PLAYER_PED_ID(){return 2;}}
namespace PED{int GET_VEHICLE_PED_IS_USING(int,int){return seat;}}
namespace ENTITY{
 Vector3 GET_OFFSET_FROM_ENTITY_IN_WORLD_COORDS(int,Vector3 v){return v;}
 bool IS_ENTITY_DEAD(int){return false;}
 void SET_ENTITY_COLLISION(int,int,int,int){}
 void ATTACH_ENTITY_TO_ENTITY(int o,int,int,Vector3,Vector3,int,int,int,int,int){attached[o]=true;}
 bool IS_ENTITY_ATTACHED_TO_ENTITY(int o,int){return attached[o];}
}
namespace OBJECT{void DELETE_OBJECT(Any a){auto o=reinterpret_cast<int*>(a);assert(!burning[*o]);deleted++;*o=0;}}
namespace FIRE{
 bool IS_ENTITY_ON_FIRE(int o){return burning[o];}
 void START_ENTITY_FIRE(int o,float,int,int){burning[o]=true;starts++;}
 void STOP_ENTITY_FIRE(int o,int,int){burning[o]=false;stops++;}
}
#include "../src/Rockets.h"
int main(){
 Jets j;
 j.tick(false,2,1);assert(created==4&&j.mounted&&!j.lit);
 j.tick(true,2,1);assert(starts==2&&j.lit);
 j.tick(false,2,1);assert(stops==2&&deleted==0);
 j.tick(true,2,1);assert(starts==4&&created==4);
 j.clear();assert(stops==4&&deleted==4);
 fail=7;j.tick(true,2,1);assert(deleted==6&&!j.mounted);
 j.tick(true,2,1);assert(created==6);
 now+=5000;fail=0;seat=0;j.tick(true,2,1);assert(created==deleted);
}
