#pragma once
// Horizontal measurements are in screen heights to keep keys proportional on ultrawide.
static float hudUnit(){
 RECT rc{};
 float aspect=1.77778f;
 if(GetClientRect(GetForegroundWindow(),&rc)&&rc.bottom>0&&rc.right>0)
  aspect=float(rc.right)/rc.bottom;
 return 1.f/std::max(1.f,aspect);
}
static void drawControlTab(){
 const float u=hudUnit(), w=.202f;
 const float x=1.f-(w+.035f)*u,y=.919f;
 drawRect(x,y,w*u,.041f,0x0B1422E6);
 drawRect(x,y,.003f*u,.041f,0x62E6C3FF);
 drawText("Hold",x+.016f*u,y+.011f,.016f,0xADC1D2FF,0);
 drawRect(x+.060f*u,y+.007f,.028f*u,.027f,0x62E6C3FF);
 drawText("/",x+.074f*u,y+.009f,.018f,0x0B1422FF,1);
 drawText("for controls",x+.098f*u,y+.011f,.016f,0xF3F7FBFF,0);
}
static void drawGuide(bool chaos,bool armed,bool freeAim,bool belted,bool shield,bool assist,bool paused,const char* paint,const Flight& flight,const char* helmet,bool automatic){
 const float unit=hudUnit();
 const float left=1.f-.535f*unit;
 constexpr uint32_t ink=0xF3F7FBFF,muted=0xADC1D2FF,mint=0x62E6C3FF,amber=0xFFCA78FF;
 auto rect=[&](float x,float y,float width,float height,uint32_t color){
  drawRect(left+x*unit,y,width*unit,height,color);
 };
 auto text=[&](const char* s,float x,float y,float size,uint32_t color,int align=0){
  drawText(s,left+x*unit,y,size,color,align);
 };
 rect(.006f,.062f,.5f,.701f,0x03080E80);
 rect(0,.055f,.5f,.701f,0x0B1422F7);
 rect(0,.055f,.5f,.004f,paused?amber:mint);
 rect(0,.059f,.5f,.067f,0x16283BFF);
 text("ROLL CLUB",.021f,.071f,.029f,ink);
 text("KEYBOARD GUIDE",.022f,.102f,.014f,muted);
 text(paused?"PAUSED":armed?"GUN MODE":chaos?"CHAOTIC":"REALISTIC",.478f,.081f,.018f,paused||chaos?amber:mint,2);
 float y=.136f;
 auto section=[&](const char* name){
  text(name,.022f,y,.015f,mint);
  rect(.2f,y+.009f,.278f,.001f,0x3E556CFF);
  y+=.026f;
 };
 auto row=[&](const char* key,const char* label,const char* value="",uint32_t color=0xADC1D2FF){
  rect(.022f,y,.125f,.025f,0x23394FFF);
  text(key,.0845f,y+.003f,.0155f,ink,1);
  text(label,.163f,y+.002f,.0175f,ink);
  text(value,.478f,y+.003f,.015f,color,2);
  y+=.030f;
 };
 section("MOVEMENT");
 row("W A S D",flight.active?"Thrust, brake, bank":"Drive and steer");
 row("SPACE / X","Brake");
 row("SHIFT",flight.active?"Rocket boost":"Boost","HOLD");
 row("Z",flight.active?"Powered climb":"Jump");
 row("B",flight.active?"Pitch down":"Wheelie");

 if(armed)row("LMB / RT","Twin guns","FIRE",amber);
 else if(flight.active)row("1","Cycle to Gun Mode");
 else row("N + A / D","Drift");
 if(flight.active)row("K","Seatbelt",belted?"FASTENED":"OFF",belted?mint:amber);
 else row("F","Use item or door","STOP",mint);
 if(flight.active)row("7","Begin landing");
 else row("SHIFT + F","Exit chair");
 y+=.006f;section("CHAIR SETTINGS");
 row("1","Ride mode",armed?"GUN MODE":chaos?"CHAOTIC":"REALISTIC",chaos?amber:mint);
 row("2","Protection",shield?"ON":"OFF",shield?mint:muted);
 row("3","Power assist",assist?"ON":"OFF",assist?mint:muted);
 row("4 / NUM 4","Requested",paint,mint);
 row("5","Next rims");
 row("6",paused?"Resume controls":"Pause controls",paused?"PAUSED":"ACTIVE",paused?amber:mint);
 row("7","Twin rocket flight",flight.landing?"LANDING":flight.active?(flight.launched?"FLYING":"RUNWAY"):"OFF",mint);

 row("8","Helmet when stopped",helmet,mint);
 row("9","Auto helmet at rest",automatic?"ON":"OFF",mint);
 rect(0,.712f,.5f,.044f,0x16283BFF);
 if(armed){
  text("G   Toggle free aim",.022f,.723f,.017f,ink);
  text(freeAim?"CAMERA":"FIXED",.478f,.723f,.017f,mint,2);
 }else text("Release / to close",.25f,.724f,.017f,muted,1);
}
