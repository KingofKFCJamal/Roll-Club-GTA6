#pragma once
struct FlightBelt {
 Ped wearer{};
 void release(){
  if(exists(wearer))PED::SET_PED_CAN_BE_KNOCKED_OFF_VEHICLE(wearer,0);
  wearer={};
 }
 void tick(Ped p,bool flying,bool toggle=false){
  if(wearer.valid()&&(!flying||wearer!=p))release();
  if(!flying)return;
  if(toggle){
   if(wearer.valid()){release();return;}
   wearer=p;
  }
  if(!wearer.valid())return;
  PED::SET_PED_CAN_BE_KNOCKED_OFF_VEHICLE(p,1);
  PAD::DISABLE_CONTROL_ACTION(0,ChairInput::hash("input_veh_exit"),TRUE);
  PAD::DISABLE_CONTROL_ACTION(0,ChairInput::hash("input_enter"),TRUE);
 }
};
