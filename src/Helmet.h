#include "Wardrobe.h"
struct Helmet {
 using Piece=wardrobe::Owned;
 Ped owner{}; int inv=-1;
 Piece original{},current{},pending{};
 std::vector<Piece> options;
 metaped::PieceKey key{};
 bool automatic=true;
 unsigned preferred=0;
 ULONGLONG deadline=0,retry=0;
 const char* label(){
  if(pending.item)return "LOADING";
  if(options.empty())return "NONE OWNED";
  if(!current.item)return "OFF";
  auto name=wardrobe::headwear(current.item,18);
  if(!name)return "OFF";
  return strstr(name,"Off-Road")?"OFF-ROAD":strstr(name,"Open Face")?"OPEN FACE":
   strstr(name,"Half")?"HALF":strstr(name,"Sport")?"SPORT":"BIKER";
 }
 void restore(){
  pending={};
  if(current.item&&current.item!=original.item){
   wardrobe::equip(inv,current.guid,false);
   if(original.item)wardrobe::equip(inv,original.guid,true);
   if(exists(owner)){
    metaped::removePiece(owner,current.item);
    if(original.item)metaped::dress(owner,{original.item});
   }
  }
  current={};
 }
 void clear(){
  restore();original={};owner={};options.clear();inv=-1;
 }
 void choose(bool cycle){
  if(options.empty())return;
  size_t idx=0;
  unsigned target=cycle?(pending.item?pending.item:current.item):preferred;
  for(size_t i=0;i<options.size();++i)
   if(options[i].item==target){idx=(i+cycle)%options.size();break;}
  auto piece=options[idx];
  pending={};
  if(current.item==piece.item)return;
  if(!metaped::pieceKey(owner,piece.item,&key))return;
  pending=piece;deadline=GetTickCount64()+4000;retry=0;
 }
 void enter(Ped p){
  owner=p;
  if(getGameVersion()!=1794606036u||vh::invoke<int>(0xE14D40F7F7B2B95Dull,p)!=0x072B3FF4||
    !metaped::canWear(nullptr)||!metaped::canDress(nullptr))return;
  wardrobe::Contents contents;
  if(!wardrobe::load(p,&contents,nullptr,1)||contents.male!=1)return;
  inv=contents.inv;
  for(auto& o:contents.items){
   auto name=wardrobe::headwear(o.item,18);
   if(o.worn&&(name||wardrobe::headwear(o.item,17)))original=o;
   if(name&&(strstr(name,"Motorcycle")||strstr(name,"Biker"))){
    options.push_back(o);
    if(o.worn)current=o;
   }
  }
  if(automatic&&!current.item)choose(false);
 }
 void tick(){
  if(!pending.item)return;
  auto now=GetTickCount64();
  if(now>deadline){pending={};logLine("Helmet load timed out");return;}
  if(now<retry)return;
  retry=now+120;
  if(metaped::pieceLoaded(key)!=1){metaped::requestPiece(key);return;}
  auto old=current.item?current:original;
  auto next=pending;pending={};
  if(!metaped::wearPiece(owner,key))return;
  if(old.item){
   wardrobe::equip(inv,old.guid,false);
   metaped::removePiece(owner,old.item);
  }
  wardrobe::equip(inv,next.guid,true);
  current=next;preferred=current.item;
 }
};
