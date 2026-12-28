#include <cassert>
#include <cstdint>
#include <initializer_list>
using Entity=int; using Vehicle=int; using Any=uintptr_t;
constexpr int FALSE=0,TRUE=1;
bool veh=false,focused=false,found=false;
float speed=0;
int enabled=0;
bool exists(Entity e){return e!=0;}
namespace ENTITY {float GET_ENTITY_SPEED(int){return speed;} bool IS_ENTITY_A_PED(int){return true;}}
namespace PLAYER {int GET_PLAYER_INDEX(){return 0;} bool GET_PLAYER_INTERACTION_TARGET_ENTITY(int,Any out,int,int){*reinterpret_cast<int*>(out)=2;return found;}}
namespace PAD {void ENABLE_CONTROL_ACTION(int,unsigned,int){enabled++;} bool IS_CONTROL_PRESSED(int,unsigned action){return action==0x468911EEu?veh:action==0xF8982F00u&&focused;}}
#include <cstdio>
using Ped=int;
#define sprintf_s sprintf
void logLine(const char*){}
struct VhPad{int leftTrigger;};
int trigger=0,forwarded=0,blocked=0;
bool mouse=false,armed=false;
constexpr int VK_RBUTTON=2;
bool held(int){return mouse;}
bool getPadState(VhPad* p){p->leftTrigger=trigger;return true;}
namespace ENTITY{bool IS_ENTITY_IN_AIR(int){return false;}}
unsigned selected=0x5595784Fu;
namespace WEAPON{void GET_CURRENT_PED_WEAPON(int,Any out,int,int){*reinterpret_cast<uint64_t*>(out)=selected;}bool IS_PED_ARMED(int,int){return armed;}}
namespace PAD{
void DISABLE_CONTROL_ACTION(int,unsigned action,int){assert(action!=0xF84FA74Fu);blocked++;}
bool SET_CONTROL_VALUE_NEXT_FRAME(int,unsigned h,float){assert(h==0x468911EEu);forwarded++;return true;}
}
namespace PLAYER{bool GET_PLAYER_TARGET_ENTITY(int,Any){return false;}}
#include "../src/Dialogue.h"
int main(){
 Dialogue d;mouse=true;
 assert(!d.tick(false,1,0,true)&&!enabled&&!blocked&&!forwarded);
 assert(!d.tick(false,1,2,false)&&!enabled);
 assert(d.tick(true,1,2,false)&&forwarded==1&&blocked==1);
 mouse=false;trigger=100;focused=true;veh=true;
 assert(d.tick(true,1,2,false)&&forwarded==2);
 trigger=0;
 assert(!d.tick(true,1,2,false)&&forwarded==2);
 trigger=100;selected=123;armed=true;
 assert(!d.tick(true,1,2,false));
 armed=false;assert(!d.tick(true,1,2,false));
 selected=0x5595784Fu;speed=2;assert(!d.tick(true,1,2,false));
 assert(forwarded==2&&blocked==2);
 speed=0;trigger=0;found=true;
 assert(d.tick(true,1,2,false)&&forwarded==2);
}
