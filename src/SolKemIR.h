// SolKem Robotics — Project lead and maintainer: Solomon Kembo.
#ifndef SOLKEM_IR_H
#define SOLKEM_IR_H
#include <stdint.h>

// Pure NEC decoder: active-low demodulated 38 kHz receiver, LSB-first.
namespace solkem {
struct Frame { uint16_t address; uint8_t command; };
class Decoder {
  enum Stage { Idle, LeaderMark, LeaderSpace, BitMark, BitSpace, StopMark, RepeatMark };
  Stage stage_;
  uint32_t last_, data_;
  uint8_t bits_;
  static bool within(uint32_t t, uint16_t lo, uint16_t hi) { return t >= lo && t <= hi; }
  void restart(bool high) { stage_ = high ? Idle : LeaderMark; bits_=0; data_=0; }
public:
  Decoder() { reset(); }
  void reset() { stage_=Idle; last_=0; bits_=0; data_=0; }
  bool edge(uint32_t now, bool high, Frame &out) {
    const uint32_t dt = now-last_;  // unsigned subtraction handles micros() rollover
    last_=now;
    switch(stage_) {
    case Idle: if(!high) restart(false); break;
    case LeaderMark:
      if(high && within(dt,7500,10500)) stage_=LeaderSpace;
      else restart(high);
      break;
    case LeaderSpace:
      if(!high && within(dt,3500,5500)) stage_=BitMark;
      else if(!high && within(dt,1700,2900)) stage_=RepeatMark;
      else restart(high);
      break;
    case BitMark:
      if(high && within(dt,300,900)) stage_=BitSpace;
      else restart(high);
      break;
    case BitSpace:
      if(!high && (within(dt,250,900) || within(dt,1150,2300))) {
        if(dt>=1150) data_ |= (uint32_t(1)<<bits_);
        ++bits_; stage_=bits_==32 ? StopMark : BitMark;
      } else restart(high);
      break;
    case StopMark:
      if(high && within(dt,300,900)) {
        uint8_t a=(uint8_t)data_, b=(uint8_t)(data_>>8);
        uint8_t c=(uint8_t)(data_>>16), d=(uint8_t)(data_>>24);
        restart(true);
        if(uint8_t(c^d)==0xff) {
          out.address=(uint8_t(a^b)==0xff) ? a : (uint16_t(a)|(uint16_t(b)<<8));
          out.command=c;
          return true;
        }
      } else restart(high);
      break;
    case RepeatMark:
      // Held-button NEC short repeat is deliberately not a new press.
      restart(high);
      break;
    }
    return false;
  }
};

enum Button { Num0,Num1,Num2,Num3,Num4,Num5,Num6,Num7,Num8,Num9,
              Power,VolUp,FuncStop,Previous,PlayPause,Next,Down,VolDown,Up,EQ,Repeat,ButtonCount };
inline uint8_t defaultCommand(uint8_t button) {
  // DFRobot DFR0107 documented command bytes; teacher may override in setup.
  switch(button) {
    case Num0:return 12; case Num1:return 16; case Num2:return 17;
    case Num3:return 18; case Num4:return 20; case Num5:return 21;
    case Num6:return 22; case Num7:return 24; case Num8:return 25; case Num9:return 26;
    case Power:return 0; case VolUp:return 1; case FuncStop:return 2;
    case Previous:return 4; case PlayPause:return 5; case Next:return 6;
    case Down:return 8; case VolDown:return 9; case Up:return 10;
    case EQ:return 13; case Repeat:return 14;
    default:return 255;
  }
}
} // namespace solkem

#ifndef SOLKEM_IR_CORE_ONLY
#include <Arduino.h>
#include <avr/interrupt.h>
namespace solkem {
class Receiver {
  Decoder decoder_;
  uint8_t pin_;
  volatile bool pending_;
  volatile bool haveFrame_;
  volatile uint8_t pendingCommand_;
  volatile uint16_t pendingAddress_;
  volatile uint32_t pendingTime_;
  bool current_;
  int16_t command_;
  int32_t address_;
  uint8_t map_[ButtonCount];
  bool filter_;
  uint16_t filterAddress_;
  static Receiver &instance() { static Receiver r; return r; }
  Receiver():pin_(255),pending_(false),haveFrame_(false),pendingCommand_(0),pendingAddress_(0),pendingTime_(0),
             current_(false),command_(-1),address_(-1),filter_(false),filterAddress_(0) {
    for(uint8_t i=0;i<ButtonCount;++i) map_[i]=defaultCommand(i);
  }
  static void onEdge() {
    Receiver &r=instance();
    Frame f;
    uint32_t now=micros();
    if(r.decoder_.edge(now,digitalRead(r.pin_)!=LOW,f)) {
      if(!r.filter_ || f.address==r.filterAddress_) {
        r.pendingCommand_=f.command; r.pendingAddress_=f.address;
        r.pendingTime_=now; r.pending_=true; r.haveFrame_=true;
      }
    }
  }
public:
  static void begin(int pin) {
    Receiver &r=instance();
    uint8_t s=SREG; cli();
    if(r.pin_!=255) detachInterrupt(digitalPinToInterrupt(r.pin_));
    r.pin_=255; r.pending_=false; r.haveFrame_=false; r.current_=false; r.command_=-1; r.address_=-1;
    r.decoder_.reset(); r.filter_=false;
    for(uint8_t i=0;i<ButtonCount;++i) r.map_[i]=defaultCommand(i);
    if(pin==2 || pin==3) {
      r.pin_=uint8_t(pin);
      pinMode(r.pin_,INPUT);
      attachInterrupt(digitalPinToInterrupt(r.pin_),onEdge,CHANGE);
    }
    SREG=s;
  }
  // Automatic word-block API: one matching condition consumes a fresh frame.
  // Nonmatching conditions do not consume it; numeric reporters can still read it.
  static bool autoPressed(int key) {
    Receiver &r=instance();
    uint8_t s=SREG; cli();
    const bool match=key>=0 && key<ButtonCount && freshFrame(r) &&
      r.pending_ && r.pendingCommand_==r.map_[key];
    if(match) r.pending_=false;
    SREG=s; return match;
  }
  static bool autoReceived() {
    Receiver &r=instance();
    uint8_t s=SREG; cli();
    const bool match=freshFrame(r) && r.pending_;
    if(match) r.pending_=false;
    SREG=s; return match;
  }
  static int autoCommand() {
    Receiver &r=instance();
    uint8_t s=SREG; cli();
    const int value=freshFrame(r) ? int(r.pendingCommand_) : -1;
    SREG=s; return value;
  }
  static long autoAddress() {
    Receiver &r=instance();
    uint8_t s=SREG; cli();
    const long value=freshFrame(r) ? long(r.pendingAddress_) : -1L;
    SREG=s; return value;
  }
private:
  // Caller must have interrupts disabled. Clear stale frames so they cannot
  // revive at the next micros() wrap while the program continues polling.
  static bool freshFrame(Receiver &r) {
    if(r.haveFrame_ && uint32_t(micros()-r.pendingTime_)>300000UL) {
      r.haveFrame_=false; r.pending_=false;
    }
    return r.haveFrame_;
  }
public:
  // Legacy 0.1 API retained for existing Arduino sketches.
  static void check() {
    Receiver &r=instance();
    // Latest completed frame wins. Discard stale frames after long student delays.
    uint8_t s=SREG; cli();
    const uint32_t now=micros();
    bool fresh=r.pending_ && (uint32_t(now-r.pendingTime_)<=300000UL);
    r.current_=fresh; r.command_=fresh ? r.pendingCommand_ : -1;
    r.address_=fresh ? (int32_t)r.pendingAddress_ : -1;
    r.pending_=false;
    SREG=s;
  }
  static bool pressed(int key) {
    Receiver &r=instance();
    return r.current_ && key>=0 && key<ButtonCount && r.command_==r.map_[key];
  }
  static bool received() { return instance().current_; }
  static int command() { return instance().command_; }
  static long address() { return instance().address_; }
  static void mapButton(int key, long cmd) {
    if(key>=0 && key<ButtonCount && cmd>=0 && cmd<=255) instance().map_[key]=uint8_t(cmd);
  }
  static void filterAddress(long address) {
    if(address < 0 || address > 65535L) return;
    Receiver &r=instance(); uint8_t s=SREG; cli();
    r.filterAddress_=uint16_t(address); r.filter_=true;
    r.pending_=false; r.haveFrame_=false; r.current_=false; r.command_=-1; r.address_=-1;
    SREG=s;
  }
};
} // namespace solkem
#endif
#endif
