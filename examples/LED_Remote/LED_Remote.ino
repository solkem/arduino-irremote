// SolKem Robotics — Project lead and maintainer: Solomon Kembo.
// SolKemIR.h is included beside this sketch.
#include "SolKemIR.h"
void setup() {
  solkem::Receiver::begin(2);
  pinMode(6, OUTPUT);
  digitalWrite(6, LOW);
}
void loop() {
  if (solkem::Receiver::autoPressed(solkem::Num1)) digitalWrite(6, HIGH);
  if (solkem::Receiver::autoPressed(solkem::Num0)) digitalWrite(6, LOW);
}
