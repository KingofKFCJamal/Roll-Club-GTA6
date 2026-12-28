#include <cstdint>
#include <cassert>
#include <initializer_list>
using Entity=int;
#include <cstdio>
using Any=uintptr_t;
using Ped=int;using Vehicle=int;using Object=int;
constexpr int TRUE=1,FALSE=0,VK_INSERT=45;
#define sprintf_s sprintf
struct Vector3{float x,y,z;};
bool held(int){return false;}
bool exists(int i){return i!=0;}
void logLine(const char*){}
int rounds=0,selected=0,helpers=0;bool rejected=false,attached=false;
bool spawnPed(uint64_t,Vector3,float,int* h){*h=4;++helpers;return true;}
void scriptWait(int){}
namespace ChairInput{constexpr unsigned hash(const char*){return 1;}}
namespace PLAYER{int PLAYER_PED_ID(){return 1;}}
namespace PED{
bool IS_PED_A_PLAYER(int p){return p==1;}
int GET_VEHICLE_PED_IS_USING(int,int){return 2;}
void DELETE_PED(Any){--helpers;}
void SET_BLOCKING_OF_NON_TEMPORARY_EVENTS(...){}
}
namespace vh{template<typename T>T invoke(uint64_t,int){return 123;}}
bool spawnObject(uint64_t model,Vector3,int* out){assert(model==123||model==0x7D7E76F580E5B0ADull);*out=6;return true;}
namespace ENTITY{
int GET_ENTITY_BONE_INDEX_BY_NAME(int,int){return 1;}
Vector3 GET_WORLD_POSITION_OF_ENTITY_BONE(int,int){return {.61f,0,.04f};}
Vector3 GET_OFFSET_FROM_ENTITY_GIVEN_WORLD_COORDS(int,Vector3 pos){return pos;}
 void SET_ENTITY_LOD_DIST(...){}
bool IS_ENTITY_VISIBLE(int){return true;}
int GET_ENTITY_ALPHA(int){return 255;}
void RESET_ENTITY_ALPHA(int){}
Vector3 GET_OFFSET_FROM_ENTITY_IN_WORLD_COORDS(int,Vector3 v){return v;}
bool IS_ENTITY_AN_OBJECT(int o){return o==5||o==6;}
bool IS_ENTITY_ATTACHED_TO_ENTITY(int,int){return attached;}
void ATTACH_ENTITY_TO_ENTITY(int,int,int,Vector3,Vector3 rot,int,int,int,int,int){assert(rot.z>89.413f&&rot.z<89.415f);attached=true;}
void SET_ENTITY_VISIBLE(...){}void SET_ENTITY_COLLISION(...){}void FREEZE_ENTITY_POSITION(...){}
void SET_ENTITY_AS_MISSION_ENTITY(...){}
}
namespace vspawn{bool giveItem(int,unsigned,int,void*){return !rejected;}}
namespace WEAPON{
unsigned GET_BEST_PED_WEAPON(int,int,int){return 0;}
bool IS_WEAPON_A_GUN(unsigned w){return w==0xB4CEB6BDu;}
bool HAS_PED_GOT_WEAPON(int,unsigned w,int,int){return !rejected&&w==0xB4CEB6BDu;}
void _GIVE_WEAPON_COLLECTION_TO_PED(int p,int,int){assert(p!=1);}
void SET_CURRENT_PED_WEAPON(int p,unsigned w,int,int,int,int,int){assert(p!=1);selected=w;}
void SET_PED_CURRENT_WEAPON_VISIBLE(...){}
void GET_CURRENT_PED_WEAPON(int,Any a,int,int){*reinterpret_cast<uint64_t*>(a)=unsigned(selected);}
int GET_CURRENT_PED_WEAPON_ENTITY_INDEX(int,int){return 5;}
int GET_WEAPON_OBJECT_FROM_PED(int){return 0;}
void SET_ALLOW_ANY_WEAPON_DROP(...){}
int MAKE_PED_DROP_WEAPON(int,int,int,int,int){return 5;}
}
namespace OBJECT{void DELETE_OBJECT(Any){attached=false;}}
namespace MISC{void SHOOT_SINGLE_BULLET_BETWEEN_COORDS_IGNORE_ENTITY(Vector3,Vector3,int,int,unsigned w,int p,int,float,int,int v,int){assert(w==0xB4CEB6BDu&&v==2&&p==1);++rounds;}}
#include "../src/ChairGuns.h"
int main(){
 Vector3 start{},end{};
 start={0,4,0};end={0,504,0};
 auto project=[](Vector3 p,float& x,float& y){
  x=.56f+(.6f*p.x+.1f*p.z)/p.y;
  y=.42f+(.1f*p.x-.9f*p.z)/p.y;return true;
 };
 assert(MountWeapon::centerLine({},start,end,project));
 for(auto pos:{start,end}){
  float x,y;project(pos,x,y);assert(std::hypot(x-.5f,y-.5f)<.00035f);
 }
 auto saved=start;
 assert(!MountWeapon::centerLine({},start,end,[](Vector3,float&,float&){return false;}));
 assert(start.x==saved.x&&start.z==saved.z);
 assert(MountWeapon::cameraLine({2,-5,3},{},{0,0,0},start,end));
 assert(start.x==2&&end.x==2&&start.z==3&&end.z==3&&start.y>0);
 assert(MountWeapon::cameraLine({4,1,2},{0,0,1.57079633f},{},start,end));
 assert(start.x<0&&end.x< -500&&std::abs(end.y-1)<.001f);
 assert(MountWeapon::cameraLine({0,0,0},{.78539816f,0,0},{},start,end));
 assert(std::abs(end.y-end.z)<.001f);
 for(float angle:{-2.6f,-2.1f,-.5f,0.f,1.5f,3.14f}){
  Vector3 rot{.3f,0,angle};
  assert(MountWeapon::cameraLine({0,0,0},rot,{},start,end));
  auto screen=[&](Vector3 p,float& x,float& y){
   float f=-p.x*std::sin(angle)+p.y*std::cos(angle);
   float depth=f*std::cos(.3f)+p.z*std::sin(.3f);
   x=.5f+(p.x*std::cos(angle)+p.y*std::sin(angle))/depth;
   y=.5f-(p.z*std::cos(.3f)-f*std::sin(.3f))/depth;
   return depth>0;
  };
  float x,y;assert(screen(end,x,y)&&std::hypot(x-.5f,y-.5f)<.00035f);
  assert(MountWeapon::centerLine(rot,start,end,screen));
 }
 for(int side:{-1,1}){
  auto a=MountWeapon::rail(side),b=MountWeapon::sight();
  assert(std::abs(a.z-std::tan(MountWeapon::pitch(side)*.01745329252f)*std::hypot(b.x-a.x,b.y-a.y)-b.z)<.001f);
  float angle=MountWeapon::yaw()*.01745329252f;
  assert(a.x*side>0&&a.z<b.z&&std::sin(angle)>0);
  if(side==-1)assert(std::abs(a.x+(b.y-a.y)*std::cos(angle)/std::sin(angle)-b.x)<.001f);
 }
 MountWeapon left;assert(left.direct(2,1,-1));left.clear();
 MountWeapon g;assert(g.direct(2,1,-1)&&g.visible(2)&&g.muzzle.x==.61f&&helpers==0&&g.spec==0x298D4E30u);g.clear();
 rejected=true;assert(!g.create(1,2,1,false)&&helpers==0&&!g.attached(2));
 rejected=false;assert(g.create(1,2,1,true)&&g.attached(2)&&helpers==0);
 g.fire(1,2,{});assert(rounds==1);
 MountWeapon second;assert(second.duplicate(g,2,1,1)&&second.visible(2));
 second.fire(1,2,{});assert(rounds==2);second.clear();g.clear();assert(!g.attached(2));
}
