#include <cassert>
#include <cstdint>
#include <initializer_list>
using Entity=int; using Vehicle=int; using Any=uintptr_t;
constexpr int FALSE=0,TRUE=1;
bool object=false;bool veh=false,focused=false,found=false;
float speed=0;
int enabled=0;
bool exists(Entity e){return e!=0;}
namespace ENTITY {bool IS_ENTITY_AN_OBJECT(Entity){return object;}float GET_ENTITY_SPEED(int){return speed;} bool IS_ENTITY_A_PED(int){return !object;}}
namespace PLAYER {int GET_PLAYER_INDEX(){return 0;} bool GET_PLAYER_INTERACTION_TARGET_ENTITY(int,Any out,int,int){*reinterpret_cast<int*>(out)=2;return found;}}
namespace PAD {void ENABLE_CONTROL_ACTION(int,unsigned,int){enabled++;} bool IS_CONTROL_PRESSED(int,unsigned action){return action==0x468911EEu?veh:action==0xF8982F00u&&focused;}}
#include <cstdio>
using Ped=int;
#define sprintf_s sprintf
void logLine(const char*){}
uint64_t now=1000;uint64_t GetTickCount64(){return now;}
int buttons=0;struct VhPad{int leftTrigger,buttons;};
int trigger=0,forwarded=0,blocked=0;
bool mouse=false,armed=false;
constexpr int VK_RBUTTON=2;
constexpr int VK_SHIFT=16;
bool key=false,shift=false;
bool held(int k){return k==VK_SHIFT?shift:k==70?key:mouse;}
bool getPadState(VhPad* p){p->buttons=buttons;p->leftTrigger=trigger;return true;}
namespace ENTITY{bool IS_ENTITY_IN_AIR(int){return false;}}
unsigned selected=0x5595784Fu;
namespace WEAPON{void GET_CURRENT_PED_WEAPON(int,Any out,int,int){*reinterpret_cast<uint64_t*>(out)=selected;}bool IS_PED_ARMED(int,int){return armed;}}
namespace PAD{
void DISABLE_CONTROL_ACTION(int,unsigned action,int){assert(action==0xFEFAB9B4u||action==0xCEFD9220u);blocked++;}
bool SET_CONTROL_VALUE_NEXT_FRAME(int,unsigned h,float){forwarded++;return true;}
}
namespace PLAYER{bool GET_PLAYER_TARGET_ENTITY(int,Any){return false;}}
#include "../src/Dialogue.h"
int doors=0;
namespace PED {void SET_PED_IS_IGNORED_BY_AUTO_OPEN_DOORS(int,int flag){assert(!flag);doors++;}}
#include "../src/ChairUse.h"
int main(){
 ChairUse use;
 key=true;
 assert(!use.tick(false,1,0)&&!blocked);
 assert(!use.tick(true,1,2)&&!forwarded&&doors==1);
 key=false;use.tick(true,1,2);
 key=true;
 assert(use.tick(true,1,2)&&forwarded==4);
 shift=true;
 assert(use.tick(true,1,2)&&forwarded==8);
 key=false;assert(!use.tick(true,1,2));
 int before=blocked;
 assert(!use.tick(true,1,2)&&blocked==before+2);
 now+=300;before=blocked;
 assert(!use.tick(true,1,2)&&blocked==before);
 key=true;assert(!use.tick(true,1,2)&&blocked==before);
 shift=false;assert(!use.tick(true,1,2)&&blocked==before);
 key=false;use.tick(true,1,2);
 key=true;speed=2;assert(!use.tick(true,1,2));
 speed=0;assert(!use.tick(true,1,2));
 key=false;use.tick(true,1,2);
 found=true;key=true;
 assert(use.tick(true,1,2)&&forwarded==8);
 object=true;assert(use.tick(true,1,2)&&forwarded==13);
 assert(!use.tick(false,1,2)&&forwarded==13);
 key=false;now+=400;use.tick(true,1,2);now+=400;
 before=blocked;buttons=0x8000;assert(!use.tick(true,1,2)&&blocked==before);
 buttons=0;assert(!use.tick(true,1,2)&&blocked==before+2);
}
