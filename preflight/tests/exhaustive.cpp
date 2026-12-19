#define SOLKEM_IR_CORE_ONLY
#include "SolKemIR.h"
#include <cassert>
#include <cstdint>
#include <iostream>
#include <random>
using namespace solkem;
struct Rig {
 Decoder d;
 uint32_t t=0;
 Frame f{};
 uint32_t hits=0;
 void edge(uint32_t dt,bool hi){t+=dt;if(d.edge(t,hi,f))++hits;}
 void packet(uint16_t addr,uint8_t c,uint8_t inv,uint16_t leader=9000,uint16_t gap=4500,uint16_t mark=560,uint16_t zero=560,uint16_t one=1690,uint16_t stop=560){
  uint32_t raw=uint32_t(addr)|(uint32_t(c)<<16)|(uint32_t(inv)<<24);
  edge(20000,false);edge(leader,true);edge(gap,false);
  for(unsigned i=0;i<32;i++){edge(mark,true);edge((raw>>i)&1?one:zero,false);}
  edge(stop,true);
 }
};
uint16_t canonical(uint16_t a){return (uint8_t(a)^uint8_t(a>>8))==255 ? uint8_t(a):a;}
int main(){
 Rig r;
 for(uint32_t a=0;a<65536;a++) for(uint32_t c=0;c<256;c++){
  uint32_t before=r.hits; r.packet(a,c,255-c);
  assert(r.hits==before+1 && r.f.address==canonical(a) && r.f.command==c);
 }
 std::cout<<"PASS: "<<r.hits<<" valid address/command frames, exhaustive 65,536 x 256; repeated 32-bit micros wraparound\n";
 Rig x;
 for(unsigned c=0;c<256;c++)for(unsigned inv=0;inv<256;inv++){
  uint32_t before=x.hits;x.packet(0xff00,c,inv);
  assert(x.hits==before+((c^inv)==255));
 }
 std::cout<<"PASS: 65,536 command/complement combinations; 65,280 invalid rejected\n";
 Rig timing;
 unsigned valid=0;
 for(unsigned l:{7500,10500})for(unsigned g:{3500,5500})for(unsigned m:{300,900})for(unsigned z:{250,900})for(unsigned o:{1150,2300})for(unsigned s:{300,900}){
  timing.packet(0xff00,0xa5,0x5a,l,g,m,z,o,s);++valid; assert(timing.hits==valid && timing.f.command==0xa5);
 }
 std::cout<<"PASS: "<<valid<<" combined timing-boundary cases\n";
 std::mt19937 gen(20261219);
 auto between=[&](unsigned lo,unsigned hi){return lo+gen()%(hi-lo+1);};
 Rig j;
 for(unsigned i=0;i<100000;i++){
  uint16_t a=uint16_t(gen());uint8_t c=uint8_t(gen());uint32_t raw=uint32_t(a)|(uint32_t(c)<<16)|(uint32_t(uint8_t(~c))<<24);
  j.edge(between(10000,50000),false); j.edge(between(7500,10500),true); j.edge(between(3500,5500),false);
  for(unsigned k=0;k<32;k++){j.edge(between(300,900),true); j.edge((raw>>k)&1?between(1150,2300):between(250,900),false);}
  j.edge(between(300,900),true);
  assert(j.hits==i+1 && j.f.address==canonical(a) && j.f.command==c);
 }
 std::cout<<"PASS: 100,000 seeded randomized per-edge timing frames\n";
 Rig faults;
 for(unsigned i=0;i<32;i++){
  unsigned before=faults.hits;
  faults.edge(20000,false);faults.edge(9000,true);faults.edge(4500,false);
  for(unsigned k=0;k<i;k++){faults.edge(560,true);faults.edge(560,false);}
  faults.edge(100,true); // truncated/invalid mark
  assert(faults.hits==before);
  faults.packet(0xff00,23,232);
  assert(faults.hits==before+1 && faults.f.command==23);
 }
 for(unsigned k=0;k<100000;k++){
  unsigned before=faults.hits;
  faults.edge(20000,false);faults.edge(9000,true);faults.edge(2250,false);faults.edge(560,true);
  assert(faults.hits==before);
 }
 std::cout<<"PASS: 32 interrupted-frame recovery tests; 100,000 short repeat frames rejected\n";
}
