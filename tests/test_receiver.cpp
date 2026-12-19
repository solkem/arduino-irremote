// SolKem Robotics — Project lead and maintainer: Solomon Kembo.
#include "../src/SolKemIR.h"
#include <cassert>
#include <iostream>
uint8_t SREG=0x80; uint32_t fake_time=0; bool fake_high=true;
int active_pin=-1; void (*handler)()=nullptr;
using namespace solkem;
void edge(uint32_t dt,bool h){fake_time+=dt;fake_high=h;if(handler)handler();}
void send(uint8_t cmd,uint8_t a=0,uint8_t b=255){
  uint32_t bits=uint32_t(a)|(uint32_t(b)<<8)|(uint32_t(cmd)<<16)|(uint32_t(uint8_t(~cmd))<<24);
  edge(20000,false);edge(9000,true);edge(4500,false);
  for(int i=0;i<32;i++){edge(560,true);edge((bits>>i)&1?1690:560,false);}
  edge(560,true);
}
int main(){
 Receiver::begin(2);assert(active_pin==2 && SREG==0x80);
 Receiver::check();assert(!Receiver::received() && Receiver::command()==-1);
 send(16);Receiver::check();assert(Receiver::pressed(Num1) && !Receiver::pressed(Num0));
 assert(Receiver::pressed(Num1)); // reporters don't consume event
 Receiver::check();assert(!Receiver::pressed(Num1));
 send(16);send(12);Receiver::check();assert(Receiver::pressed(Num0));
 send(16);fake_time+=300001;Receiver::check();assert(!Receiver::received());
 Receiver::mapButton(Num1,77);send(77);Receiver::check();assert(Receiver::pressed(Num1));
 Receiver::mapButton(Num1,256);send(77);Receiver::check();assert(Receiver::pressed(Num1));
 Receiver::filterAddress(5);send(77);Receiver::check();assert(!Receiver::received());
 send(77,5,250);Receiver::check();assert(Receiver::pressed(Num1)&&Receiver::address()==5);
 Receiver::begin(3);assert(active_pin==3);send(16);Receiver::check();assert(Receiver::pressed(Num1));
 Receiver::begin(4);assert(active_pin==-1);send(16);Receiver::check();assert(!Receiver::received());
 // Automatic API: no Check remote required, even with multiple predicates.
 Receiver::begin(2);
 assert(!Receiver::autoReceived() && Receiver::autoCommand()==-1);
 send(12);assert(!Receiver::autoPressed(Num1));assert(Receiver::autoPressed(Num0));
 assert(!Receiver::autoPressed(Num0));assert(!Receiver::autoReceived());
 assert(Receiver::autoCommand()==12 && Receiver::autoAddress()==0);
 send(16);assert(!Receiver::autoPressed(Num0));assert(Receiver::autoPressed(Num1));
 send(16);assert(Receiver::autoPressed(Num1)); // second physical press
 send(0);assert(Receiver::autoReceived());assert(Receiver::autoCommand()==0);
 assert(!Receiver::autoReceived());
 send(16);fake_time+=300001;assert(!Receiver::autoPressed(Num1));
 assert(Receiver::autoAddress()==-1);
 Receiver::mapButton(Num1,77);send(77);assert(Receiver::autoPressed(Num1));
 Receiver::filterAddress(5);send(77);assert(!Receiver::autoReceived());
 send(77,5,250);assert(Receiver::autoPressed(Num1));assert(Receiver::autoAddress()==5);
 Receiver::begin(3);send(12);send(16);assert(!Receiver::autoPressed(Num0));
 assert(Receiver::autoPressed(Num1));
 std::cout<<"PASS: simulated Arduino adapter, initialization, check/reset, non-consuming predicates, latest-wins, expiry, remap, address filter, pin switch, invalid pin\n";
}
