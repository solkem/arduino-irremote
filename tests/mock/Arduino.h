#pragma once
#include <stdint.h>
#define LOW 0
#define INPUT 0
#define CHANGE 3
extern uint8_t SREG;
extern uint32_t fake_time;
extern bool fake_high;
extern int active_pin;
extern void (*handler)();
inline uint32_t micros(){return fake_time;}
inline int digitalRead(int){return fake_high;}
inline int digitalPinToInterrupt(int p){return p-2;}
inline void pinMode(int,int){}
inline void attachInterrupt(int p,void(*cb)(),int){active_pin=p+2;handler=cb;}
inline void detachInterrupt(int){active_pin=-1;handler=nullptr;}
