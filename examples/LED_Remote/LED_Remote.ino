// SolKem Robotics — Project lead and maintainer: Solomon Kembo.
// SolKemIR.h is included beside this sketch.
#include "SolKemIR.h"
void setup() {
  solkem::Receiver::begin(2);
  pinMode(6, OUTPUT);
  digitalWrite(6, LOW);
}
void loop() {
  solkem::Receiver::check();
  if (solkem::Receiver::pressed(solkem::Num1)) digitalWrite(6, HIGH);
  if (solkem::Receiver::pressed(solkem::Num0)) digitalWrite(6, LOW);
}
