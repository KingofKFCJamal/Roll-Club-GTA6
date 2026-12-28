#pragma once
// Coordinates in screen heights, anchored just above the controls tab.
static void drawAltimeter(float h,const char* status,bool active,bool hostile,
                          int countdown,bool armed,int mounts,bool eligible=true){
 if(!std::isfinite(h)||h<0)return;
 const float unit=hudUnit(),left=1.f-.324f*unit,top=.757f;
 constexpr uint32_t white=0xF3FAFFFF,gray=0xAEC5D5FF,mint=0x62E6C3FF,
                    amber=0xFFCA78FF,red=0xFF7568FF,black=0x07121BFF;
 const auto accent=hostile?red:active?amber:mint;
 auto box=[&](float x,float y,float w,float ht,uint32_t c){
  drawRect(left+x*unit,top+y,w*unit,ht,c);
 };
 auto label=[&](const char* s,float x,float y,float size,uint32_t c,int align=0){
  drawText(s,left+x*unit,top+y,size,c,align);
 };
 box(.003f,.004f,.289f,.153f,0x02060980);
 box(0,0,.289f,.153f,0x07121BF2);
 box(.072f,0,.217f,.031f,0x192E40FF);
 label("ALT  /  AGL",.084f,.006f,.015f,white);
 label(status,.277f,.006f,.015f,accent,2);
 // Moving tape, 10 m ticks and 20 m labels.
 box(0,0,.072f,.119f,0x142638FF);
 const float height=std::min(h,99999.f);
 char buf[32];
 for(int m=std::max(0,int(height/10)*10-40);m<=height+40;m+=10){
  float y=.0595f+(height-m)*.0014f;
  if(y<.009f||y>.110f)continue;
  bool major=m%20==0;
  auto tint=m==120?amber:m==80?mint:gray;
  float w=major?.014f:.007f;
  box(.072f-w,y-.001f,w,.002f,tint);
  if(major){
   sprintf_s(buf,"%d",m);
   label(buf,.053f,y-.008f,.013f,tint,2);
  }
 }
 box(.061f,.058f,.017f,.003f,white);
 box(.075f,.054f,.003f,.011f,white);
 // Fixed-pitch seven-segment face. Keep the units stationary across digit changes.
 constexpr unsigned masks[]={63,6,91,79,102,109,125,7,127,111};
 int value=int(height+.5f);
 for(int i=0;i<5&&(i<3||value);++i,value/=10){
  unsigned bits=masks[value%10];
  float x=.211f-i*.031f;
  for(int j=0;j<3;j++)if(bits&(j==0?1:j==1?64:8))
   box(x+.002f,.043f+j*.020f,.019f,.004f,white);
  for(int j=0;j<2;j++){
   float y=.0475f+j*.020f;
   if(bits&(j?16:32))box(x,y,.004f,.015f,white);
   if(bits&(j?4:2))box(x+.019f,y,.004f,.015f,white);
  }
 }
 label("M",.246f,.062f,.021f,mint);
 label(active?"CLEAR  < 80 M":eligible?"PATROL  120 M":"4+ STARS",.084f,.095f,.014f,gray);
 label(!armed?"SAFE":mounts==2?"TWIN":mounts?"SINGLE":"WAIT",.277f,.095f,.014f,armed?amber:gray,2);
 box(0,.119f,.289f,.034f,active?accent:0x172D3DFF);
 box(0,.119f,.004f,.034f,accent);
 const auto ink=active?black:white;
 label(hostile?"BREAK AWAY":active?"DESCEND BELOW 80 M":armed?"LMB / RT   FIRE":"1   CYCLE TO GUN MODE",
       .013f,.126f,.015f,ink);
 if(countdown>0){
  sprintf_s(buf,"%02d S",countdown);
  label(buf,.276f,.125f,.017f,ink,2);
 }
}
