// SolKem Robotics — Project lead and maintainer: Solomon Kembo.
// SolKemIR.h is included beside this sketch. Open Serial Monitor at 9600 baud.
#include "SolKemIR.h"
void setup() {
  Serial.begin(9600);
  solkem::Receiver::begin(2);
}
void loop() {
  if (solkem::Receiver::autoReceived()) {
    Serial.print("Address: "); Serial.print(solkem::Receiver::autoAddress());
    Serial.print("  Command: "); Serial.println(solkem::Receiver::autoCommand());
  }
}
