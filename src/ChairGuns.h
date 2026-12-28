#pragma once
#include <cmath>
// A temporary NPC uses the NPC loadout path, leaving the story inventory alone.
struct MountWeapon {
 Object gun{};
 unsigned spec=0;
 uint64_t model=0;
 bool visible(Vehicle v)const{
  if(!attached(v))return false;
  if(!ENTITY::IS_ENTITY_VISIBLE(gun)||ENTITY::GET_ENTITY_ALPHA(gun)<240){
   ENTITY::SET_ENTITY_VISIBLE(gun,TRUE);
   ENTITY::RESET_ENTITY_ALPHA(gun);
  }
  return ENTITY::IS_ENTITY_VISIBLE(gun)&&ENTITY::GET_ENTITY_ALPHA(gun)>0;
 }
 // Chair-local armrest mounts. Rifle barrels run along local +X.
 static Vector3 rail(int side){return {side*.355f,.29f,.19f};}
 static Vector3 sight(){return {0,35.f,.27f};}
 // Match the left rail on both sides. Shots still target the shared dot.
 static float yaw(){
  auto base=rail(-1),dot=sight();
  return std::atan2(dot.y-base.y,dot.x-base.x)*57.29577951f;
 }
 Vector3 muzzle{.74f,0,0};
 static float pitch(int side){
  auto base=rail(side),dot=sight();
  return -std::atan2(dot.z-base.z,std::hypot(dot.x-base.x,dot.y-base.y))*57.29577951f;
 }
 void attach(Vehicle v,int side){

  ENTITY::SET_ENTITY_AS_MISSION_ENTITY(gun,TRUE,TRUE);
  ENTITY::SET_ENTITY_VISIBLE(gun,TRUE);
  ENTITY::RESET_ENTITY_ALPHA(gun);
  ENTITY::SET_ENTITY_COLLISION(gun,FALSE,FALSE,FALSE);
  muzzle={.74f,0,0};
  for(auto name:{"gun_muzzle","muzzle","gun_muzzle_1"}){
   int bone=ENTITY::GET_ENTITY_BONE_INDEX_BY_NAME(gun,ChairInput::hash(name));
   if(bone<0)continue;
   auto local=ENTITY::GET_OFFSET_FROM_ENTITY_GIVEN_WORLD_COORDS(gun,ENTITY::GET_WORLD_POSITION_OF_ENTITY_BONE(gun,bone));
   if(local.x>.15f&&local.x<1.6f&&std::abs(local.y)<.15f&&std::abs(local.z)<.2f){
    muzzle=local;break;
   }
  }
  auto base=rail(side);
  float heading=yaw()-std::atan2(muzzle.y,sight().y-base.y)*57.29577951f;
  float tilt=pitch(side)+std::atan2(muzzle.z,sight().y-base.y)*57.29577951f;
  ENTITY::ATTACH_ENTITY_TO_ENTITY(gun,v,-1,base,{0,tilt,heading},FALSE,FALSE,FALSE,TRUE,2);
  char line[160];sprintf_s(line,"RollClub rail %d muzzle %.3f %.3f %.3f yaw %.3f tilt %.3f",side,muzzle.x,muzzle.y,muzzle.z,heading,tilt);logLine(line);
 }
 bool duplicate(const MountWeapon& source,Vehicle v,Ped p,int side){
  if(!source.model||!source.spec)return false;
  clear();
  Object copy{};
  auto at=ENTITY::GET_OFFSET_FROM_ENTITY_IN_WORLD_COORDS(v,rail(side));
  if(!spawnObject(source.model,at,&copy)||!exists(copy)){logLine("RollClub rifle object spawn failed");return false;}
  gun=copy;
  if(!exists(v)||!exists(p)||PLAYER::PLAYER_PED_ID()!=p||PED::GET_VEHICLE_PED_IS_USING(p,FALSE)!=v){
   clear();return false;
  }
  spec=source.spec;model=source.model;attach(v,side);
  ENTITY::SET_ENTITY_LOD_DIST(gun,500);
  scriptWait(0);
  if(!exists(v)||!exists(p)||PED::GET_VEHICLE_PED_IS_USING(p,FALSE)!=v){clear();return false;}
  if(exists(gun)&&!attached(v))attach(v,side);
  if(visible(v))return true;
  logLine(attached(v)?"RollClub rifle hidden after attach":"RollClub rifle attachment lost");
  clear();return false;
 }
 bool direct(Vehicle v,Ped p,int side){
  MountWeapon source{};
  source.model=0x7D7E76F580E5B0ADull;
  source.spec=0x298D4E30u;
  bool ok=duplicate(source,v,p,side);
  char msg[128];sprintf_s(msg,"RollClub direct rifle side=%d retained=%d attached=%d visible=%d",side,int(exists(gun)),int(ok&&attached(v)),int(ok));
  logLine(msg);return ok;
 }
 bool attached(Vehicle v)const{
  return spec&&exists(gun)&&ENTITY::IS_ENTITY_ATTACHED_TO_ENTITY(gun,v);
 }
 void clear(){
  if(exists(gun)&&ENTITY::IS_ENTITY_AN_OBJECT(gun))
   OBJECT::DELETE_OBJECT(reinterpret_cast<Any>(&gun));
  gun={};spec=0;model=0;
 }
 static unsigned select(Ped helper){
  for(unsigned id:{0x298D4E30u,0xD1882243u,0xF2FB85F4u,0xB2051B12u,0xA8E92E55u,0x331E81BDu,0xAA6E1BABu,0xB4CEB6BDu,
                   0xA13BCF8Eu,0xB935906Bu,0xE9203A47u,0xCD64ED9Fu,0xE1697765u,
                   0x54BE4720u,0x78F78BADu,0x42A2194Au,0x241C85A2u})
   if(WEAPON::HAS_PED_GOT_WEAPON(helper,id,0,FALSE))return id;
  unsigned best=WEAPON::GET_BEST_PED_WEAPON(helper,TRUE,FALSE);
  if(best&&best!=0x5595784Fu&&WEAPON::IS_WEAPON_A_GUN(best))return best;
  alignas(16) uint64_t now[2]{};
  WEAPON::GET_CURRENT_PED_WEAPON(helper,reinterpret_cast<Any>(now),0,FALSE);
  unsigned current=unsigned(now[0]);
  return current&&current!=0x5595784Fu&&WEAPON::IS_WEAPON_A_GUN(current)?current:0;
 }
 bool create(Ped p,Vehicle v,int side,bool basic){
  clear();
  Ped helper{};
  auto at=ENTITY::GET_OFFSET_FROM_ENTITY_IN_WORLD_COORDS(v,{0,-3,2});
  if(!spawnPed(0x6CDD53B4F85A54FCull,at,0,&helper)||!exists(helper)||PED::IS_PED_A_PLAYER(helper)){
   logLine("RollClub mount helper unavailable");return false;
  }
  ENTITY::SET_ENTITY_VISIBLE(helper,FALSE);
  ENTITY::SET_ENTITY_COLLISION(helper,FALSE,FALSE,FALSE);
  ENTITY::FREEZE_ENTITY_POSITION(helper,TRUE);
  PED::SET_BLOCKING_OF_NON_TEMPORARY_EVENTS(helper,TRUE);
  unsigned collection=ChairInput::hash(basic?"loadout_cheat_basic_weapons":"loadout_cheat_heavy_weapons");
  // Give a weapon preset directly, then inspect the resulting equipped spec.
  unsigned preset=basic?0xAE11DBA5u:0x636719B7u;
  bool issued=vspawn::giveItem(helper,preset,1,nullptr);
  if(!issued&&exists(helper))WEAPON::_GIVE_WEAPON_COLLECTION_TO_PED(helper,collection,ChairInput::hash("loadout"));
  unsigned chosen=0;
  for(int i=0;i<45;i++){
   scriptWait(0);
   if(!exists(helper)||!exists(v)||!exists(p)||PLAYER::PLAYER_PED_ID()!=p||
      PED::GET_VEHICLE_PED_IS_USING(p,FALSE)!=v||held(VK_INSERT))break;
   if(!chosen){
    if(i%4)continue;
    if(i==16&&issued)WEAPON::_GIVE_WEAPON_COLLECTION_TO_PED(helper,collection,ChairInput::hash("loadout"));
    chosen=select(helper);
    if(!chosen)continue;
    WEAPON::SET_CURRENT_PED_WEAPON(helper,chosen,TRUE,0,FALSE,FALSE,0);
    WEAPON::SET_PED_CURRENT_WEAPON_VISIBLE(helper,TRUE,FALSE,FALSE);
    continue;
   }
   alignas(16) uint64_t id[2]{};
   WEAPON::GET_CURRENT_PED_WEAPON(helper,reinterpret_cast<Any>(id),0,FALSE);
   if(unsigned(id[0])!=chosen){
    if(id[0]&&WEAPON::IS_WEAPON_A_GUN(unsigned(id[0])))chosen=unsigned(id[0]);
    else continue;
   }
   Object heldGun=WEAPON::GET_CURRENT_PED_WEAPON_ENTITY_INDEX(helper,0);
   if(!exists(heldGun))heldGun=WEAPON::GET_WEAPON_OBJECT_FROM_PED(helper);
   if(!exists(heldGun))continue;
   WEAPON::SET_ALLOW_ANY_WEAPON_DROP(helper,TRUE);
   auto dropped=WEAPON::MAKE_PED_DROP_WEAPON(helper,TRUE,0,FALSE,FALSE);
   gun=(exists(dropped)&&ENTITY::IS_ENTITY_AN_OBJECT(dropped))?dropped:heldGun;
   if(!exists(gun)||!ENTITY::IS_ENTITY_AN_OBJECT(gun)){gun={};break;}
   model=vh::invoke<uint64_t>(0x6DEF2C9A2589560Cull,gun);
   attach(v,side);
   spec=chosen;
   break;
  }
  if(exists(helper))PED::DELETE_PED(reinterpret_cast<Any>(&helper));
  if(exists(v)&&attached(v))attach(v,side);
  char msg[160];
  sprintf_s(msg,"RollClub mount side=%d preset=%08X issued=%d selected=%08X model=%llX attached=%d",side,preset,int(issued),chosen,model,int(exists(v)&&visible(v)));
  logLine(msg);
  if(exists(v)&&visible(v))return true;
  clear();return false;
 }
 static bool cameraLine(Vector3 cam,Vector3 rot,Vector3 chair,Vector3& start,Vector3& end){
  // The rendered camera supplies radians. Attachment rotations use degrees.
  float pitch=rot.x,yaw=rot.z;
  Vector3 dir{-std::sin(yaw)*std::cos(pitch),std::cos(yaw)*std::cos(pitch),std::sin(pitch)};
  float depth=(chair.x-cam.x)*dir.x+(chair.y-cam.y)*dir.y+(chair.z-cam.z)*dir.z;
  if(!std::isfinite(depth)||depth>100||depth< -5)return false;
  // Start just past the rider, on the same optical axis for both rounds.
  float d=depth+.45f;
  if(d<.1f)d=.1f;
  start={cam.x+d*dir.x,cam.y+d*dir.y,cam.z+d*dir.z};
  end={start.x+500*dir.x,start.y+500*dir.y,start.z+500*dir.z};
  return true;
 }
 // Solve for the reticle using the renderer, including off-axis camera shifts.
 template<class Project>
 static bool centerLine(Vector3 rot,Vector3& start,Vector3& end,Project project){
  float yaw=rot.z,pitch=rot.x;
  Vector3 r{std::cos(yaw),std::sin(yaw),0};
  Vector3 u{std::sin(yaw)*std::sin(pitch),-std::cos(yaw)*std::sin(pitch),std::cos(pitch)};
  auto move=[&](Vector3 p,float x,float y){
   return Vector3{p.x+x*r.x+y*u.x,p.y+x*r.y+y*u.y,p.z+x*r.z+y*u.z};
  };
  auto solve=[&](Vector3& p,float step){
   for(int i=0;i<5;i++){
    float x,y,a,b,c,d;
    if(!project(p,x,y))return false;
    if(std::hypot(x-.5f,y-.5f)<.00035f)return true;
    if(i==4||!project(move(p,step,0),a,b)||!project(move(p,0,step),c,d))return false;
    a-=x;b-=y;c-=x;d-=y;
    float det=a*d-b*c;
    if(!std::isfinite(det)||std::abs(det)<1.e-10f)return false;
    float dx=step*((.5f-x)*d-(.5f-y)*c)/det;
    float dy=step*((.5f-y)*a-(.5f-x)*b)/det;
    if(!std::isfinite(dx+dy)||std::hypot(dx,dy)>step*100)return false;
    p=move(p,dx,dy);
   }
   return false;
  };
  Vector3 nearPoint=start,farPoint=end;
  if(!solve(nearPoint,.08f)||!solve(farPoint,8.f))return false;
  start=nearPoint;end=farPoint;return true;
 }
 void fire(Ped p,Vehicle v,Vector3 target,const Vector3* center=nullptr)const{
  auto from=center?*center:ENTITY::GET_OFFSET_FROM_ENTITY_IN_WORLD_COORDS(gun,muzzle);
  MISC::SHOOT_SINGLE_BULLET_BETWEEN_COORDS_IGNORE_ENTITY(from,target,38,TRUE,spec,p,TRUE,850.f,FALSE,v,Entity{});
 }
};
