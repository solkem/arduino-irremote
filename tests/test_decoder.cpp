// SolKem Robotics — Project lead and maintainer: Solomon Kembo.
#define SOLKEM_IR_CORE_ONLY
#include "../src/SolKemIR.h"
#include <cassert>
#include <iostream>
using namespace solkem;
struct Rig {
  Decoder d; Frame f{}; uint32_t t=20000; int hits=0;
  void edge(uint32_t delta,bool high) {t+=delta; if(d.edge(t,high,f)) ++hits;}
  void frame(uint32_t bits,uint32_t mark=560,uint32_t zero=560,uint32_t one=1690) {
    edge(20000,false); edge(9000,true); edge(4500,false);
    for(unsigned i=0;i<32;i++){edge(mark,true);edge((bits>>i)&1?one:zero,false);}
    edge(mark,true);
  }
  void repeat(){edge(20000,false);edge(9000,true);edge(2250,false);edge(560,true);}
};
uint32_t packet(uint8_t a,uint8_t b,uint8_t c,uint8_t d) {
 return uint32_t(a)|(uint32_t(b)<<8)|(uint32_t(c)<<16)|(uint32_t(d)<<24);
}
int main(){
  Rig r;
  for(unsigned c=0;c<256;c++){
    r.frame(packet(0,255,c,255-c)); assert(r.hits==int(c+1)); assert(r.f.command==c && r.f.address==0);
  }
  r.repeat(); assert(r.hits==256);
  r.frame(packet(0,191,16,239)); assert(r.hits==257 && r.f.address==0xbf00 && r.f.command==16);
  r.frame(packet(0,255,12,12)); assert(r.hits==257);
  r.frame(packet(0,255,12,243),350,800,2100); assert(r.hits==258);
  r.frame(packet(0,255,12,243),100,560,1690); assert(r.hits==258);
  r.frame(packet(0,255,12,243)); assert(r.hits==259);
  Rig wrap; wrap.t=0xffff8000UL; wrap.frame(packet(0,255,12,243)); assert(wrap.hits==1);
  Rig truncated; truncated.edge(20000,false);truncated.edge(9000,true);truncated.edge(4500,false);truncated.edge(560,true);
  truncated.frame(packet(0,255,12,243)); assert(truncated.hits==1);
  bool seen[256]={};for(int k=0;k<ButtonCount;k++){assert(!seen[defaultCommand(k)]);seen[defaultCommand(k)]=true;}
  assert(defaultCommand(Num0)==12 && defaultCommand(Num1)==16 && defaultCommand(Up)==10);
  std::cout<<"PASS: 256 commands, short repeat suppression, extended address, invalid complement, timing tolerance, malformed recovery, timestamp wrap, unique 21-key map\n";
}
