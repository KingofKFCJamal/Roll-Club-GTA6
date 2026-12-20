#pragma once
constexpr Vector3 home{-2336.10645f,-5555.48779f,3.16457438f};
constexpr float homeHeading=2.65742731f;
constexpr uint64_t wheelchairModel=0x7F6580222551992Eull;
static bool isChair(Vehicle v){
 return exists(v)&&vh::invoke<uint64_t>(0x6DEF2C9A2589560Cull,v)==wheelchairModel;
}
struct Parking {
 Vehicle tracked{};
 ULONGLONG nextCheck=0;
 void update(Ped p){
  auto now=GetTickCount64();
  if(now<nextCheck)return;
  nextCheck=now+1500;
  if(exists(tracked)&&!ENTITY::IS_ENTITY_DEAD(tracked))return;
  auto pos=ENTITY::GET_ENTITY_COORDS(p,TRUE);
  float d=std::hypot(pos.x-home.x,pos.y-home.y,pos.z-home.z);
  if(!(d>1.f&&d<40.f))return;
  auto nearby=VEHICLE::GET_CLOSEST_VEHICLE(home,1.5f,0,70);
  if(exists(nearby)){
   if(isChair(nearby)&&!ENTITY::IS_ENTITY_DEAD(nearby))tracked=nearby;
   return;
  }
  nextCheck=now+15000;
  Vehicle fresh{};
  if(spawnVehicle(wheelchairModel,home,homeHeading,&fresh)&&exists(fresh)){
   tracked=fresh;logLine("RollClub 26 lakehouse chair spawned");
  }else logLine("RollClub 26 lakehouse spawn failed, retry scheduled");
 }
};
