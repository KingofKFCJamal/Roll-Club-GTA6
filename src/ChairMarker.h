struct ChairMarker {
 int id=0;
 ULONGLONG next=0;
 void update(Vehicle chair,bool hidden){
  if(hidden||!exists(chair)||ENTITY::IS_ENTITY_DEAD(chair)){
   if(id&&HUD::DOES_BLIP_EXIST(id)){
    alignas(16) uint64_t cell[2]={uint32_t(id),0};
    HUD::REMOVE_BLIP(reinterpret_cast<Any>(cell));
   }
   id=0;next=0;return;
  }
  auto now=GetTickCount64();
  if(now<next)return;
  next=now+500;
  auto pos=ENTITY::GET_ENTITY_COORDS(chair,TRUE);
  if(id&&HUD::DOES_BLIP_EXIST(id)){HUD::SET_BLIP_COORDS(id,pos);return;}
  id=MAP::BLIP_ADD_FOR_COORDS(0xD5287ECCu,pos);
  if(id&&id!=-1){
   HUD::SET_BLIP_SPRITE(id,0x682549AAu,FALSE);
   HUD::SET_BLIP_SCALE(id,.85f);
  }else{ id=0;next=now+3000; }
 }
};
