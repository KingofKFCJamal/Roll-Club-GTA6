#pragma once

struct ChairPause {
 Ped rider{};
 bool paused=false;
 int64_t before=0;

 int64_t balance(Ped p){
  auto inv=INVENTORY::_INVENTORY_GET_INVENTORY_ID_FROM_PED(p);
  return INVENTORY::_INVENTORY_GET_INVENTORY_ITEM_COUNT_WITH_ITEMID(inv,0x7C407083,TRUE);
 }
 void toggle(Ped p){
  auto cash=balance(p);
  char text[140];
  if(paused){
   sprintf_s(text,"Story cash $%lld | Change %+lld",cash,cash-before);
   paused=false;
  }else{
   before=cash;rider=p;paused=true;
   sprintf_s(text,"Story cash $%lld | Chair controls paused | 6 resume",cash);
  }
  logLine(text);
 }
};

