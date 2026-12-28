#pragma once
struct Jets {
 Object body[2]{},tail[2]{};
 ULONGLONG retry=0,check=0;
 bool mounted=false,lit=false;
 void extinguish(){
  if(lit)for(auto o:tail)if(exists(o))FIRE::STOP_ENTITY_FIRE(o,TRUE,TRUE);
  lit=false;
 }
 void clear(){
  extinguish();
  for(auto pair:{tail,body})for(int i=0;i<2;i++){
   Object& o=pair[i];
   if(exists(o))OBJECT::DELETE_OBJECT(reinterpret_cast<Any>(&o));
   o={};
  }
  mounted=false;retry=check=0;
 }
 bool attach(Object& o,uint64_t model,Vehicle v,Ped p,Vector3 offset,float angle){
  auto pos=ENTITY::GET_OFFSET_FROM_ENTITY_IN_WORLD_COORDS(v,offset);
  if(!spawnObject(model,pos,&o)||!exists(o))return false;
  // Object streaming can yield for multiple frames.
  if(!exists(v)||!exists(p)||PLAYER::PLAYER_PED_ID()!=p||ENTITY::IS_ENTITY_DEAD(p)||
     PED::GET_VEHICLE_PED_IS_USING(p,FALSE)!=v||held(VK_INSERT))return false;
  ENTITY::SET_ENTITY_COLLISION(o,FALSE,FALSE,FALSE);
  ENTITY::ATTACH_ENTITY_TO_ENTITY(o,v,-1,offset,{angle,0,0},FALSE,FALSE,FALSE,TRUE,2);
  return ENTITY::IS_ENTITY_ATTACHED_TO_ENTITY(o,v);
 }
 bool mount(Ped p,Vehicle v){
  for(int i=0;i<2;i++){
   float x=i?.34f:-.34f;
   // prop_am_ld_firework_rocket_01a and a separate prop_am_ped_flare_01a outlet.
   if(!attach(body[i],0x33F5E8810E5A4557ull,v,p,{x,-.42f,.48f},-90.f)||
      !attach(tail[i],0xFD0781DA0FAD960Bull,v,p,{x,-.91f,.48f},90.f))return false;
  }
  return true;
 }
 void tick(bool thrust,Ped p,Vehicle v){
  auto now=GetTickCount64();
  if(now<retry)return;
  if(!mounted){
   if(!mount(p,v)){
    clear();retry=GetTickCount64()+4000;
    logLine("RollClub rocket mount failed");return;
   }
   mounted=true;logLine("RollClub twin rockets mounted");
   return; // Re-read inputs after streaming before lighting the outlets.
  }
  if(!thrust)extinguish();
  if(lit==thrust&&now<check)return;
  check=now+250;
  for(auto pair:{body,tail})for(int i=0;i<2;i++){
   if(!exists(pair[i])||!ENTITY::IS_ENTITY_ATTACHED_TO_ENTITY(pair[i],v)){
    clear();retry=now+1000;return;
   }
  }
  if(FIRE::IS_ENTITY_ON_FIRE(p)||FIRE::IS_ENTITY_ON_FIRE(v)||
     FIRE::IS_ENTITY_ON_FIRE(body[0])||FIRE::IS_ENTITY_ON_FIRE(body[1])){
   clear();retry=now+4000;return;
  }
  if(thrust){
   for(auto o:tail)if(!FIRE::IS_ENTITY_ON_FIRE(o))FIRE::START_ENTITY_FIRE(o,1.f,0,0);
   lit=true;
  }
 }
};
