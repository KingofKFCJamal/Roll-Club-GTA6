#pragma once
// ViceHook dispatches transitions on the script thread. Drain even when off-chair.
static unsigned paintPresses=0;
static void paintKey(DWORD key,WORD,BYTE,BOOL,BOOL,BOOL wasDown,BOOL up){
 if(!wasDown&&!up&&(key=='4'||key==VK_NUMPAD4))++paintPresses;
}

struct PaintReading {
 alignas(16) uint64_t primary[4]{},secondary[4]{};
 PaintReading(Vehicle v){
  primary[0]=secondary[0]=0xFFFFFFFFu;
  VEHICLE::GET_VEHICLE_COLOURS(v,reinterpret_cast<Any>(primary),reinterpret_cast<Any>(secondary));
 }
 int first()const{return int(primary[0]);}
 int second()const{return int(secondary[0]);}
};
struct ChairPaint {
 int index=-1,applied=-1,before=-1;
 ULONGLONG due=0;
 bool initialized=false,retry=false;
 const char* label() const{return index<0?"":kLooks[0].names[index];}
 void sample(Vehicle v,const char* phase){
  PaintReading r(v);
  char line[170];
  sprintf_s(line,"RollClub 28 %s requested=%s primary=%d secondary=%d",phase,label(),r.first(),r.second());
  logLine(line);
  if(!due)before=r.first();
 }
 void apply(Vehicle v){
  _UNNAMED::_0xF8D9720AB9633C40(v,int(kLooks[0].ids[index]));
  applied=index;
 }
 void tick(bool active,Vehicle v){
  unsigned presses=paintPresses;paintPresses=0;
  if(!active){due=0;return;}
  auto now=GetTickCount64();
  if(presses){
   due=0;
   index=int(((index<0?1u:unsigned(index))+presses)%kLooks[0].count);
   sample(v,"before");
   VEHICLE::SET_VEHICLE_DIRT_LEVEL(v,0.f);
   if(applied>=0&&applied!=index)
    _UNNAMED::_0xBAF45734DD937C4E(v,int(kLooks[0].ids[applied]));
   apply(v);
   retry=false;due=now+450;
  }else if(due&&now>=due){
   PaintReading r(v);
   char line[160];
   sprintf_s(line,"RollClub 28 %s primary=%d secondary=%d before=%d",retry?"retry":"after",r.first(),r.second(),before);
   logLine(line);
   if(!retry&&r.first()==before){
    if(!initialized){VEHICLE::SET_VEHICLE_MOD_KIT(v,0);initialized=true;}
    _UNNAMED::_0xBAF45734DD937C4E(v,int(kLooks[0].ids[index]));
    apply(v);retry=true;due=now+500;
   }else due=0;
  }
 }
};
