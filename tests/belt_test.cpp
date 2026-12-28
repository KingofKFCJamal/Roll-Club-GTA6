#include <cassert>
struct Ped {int id=0; bool valid()const{return id!=0;}bool operator!=(Ped p)const{return id!=p.id;}};
bool exists(Ped p){return p.valid();}
constexpr int TRUE=1;
int state[4]{},blocked=0;
namespace ChairInput{unsigned hash(const char*){return 1;}}
namespace PAD{void DISABLE_CONTROL_ACTION(int,unsigned,int){blocked++;}}
namespace PED{void SET_PED_CAN_BE_KNOCKED_OFF_VEHICLE(Ped p,int v){state[p.id]=v;}}
#include "../src/FlightBelt.h"
int main(){
 FlightBelt b;
 b.tick({1},false);assert(!blocked&&!state[1]);
 b.tick({1},true);assert(!blocked&&!state[1]);
 b.tick({1},true,true);assert(state[1]&&blocked==2);
 b.tick({1},true);assert(state[1]&&blocked==4);
 b.tick({1},true,true);assert(!state[1]&&blocked==4);
 b.tick({1},true,true);b.tick({2},true);assert(!state[1]&&!state[2]);
 b.tick({2},true,true);b.tick({2},false);assert(!state[2]);
 b.tick({2},true);assert(!state[2]);
}
