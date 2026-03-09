#include "qmc6309.h"

void setup() {
  Serial.begin(115200);

  Mag_Init();
}


int16_t x, y, z;

void loop() {
  while (!Mag_GetXYZ(&x, &y, &z)) yield();
  Serial.printf("%d %d %d\n", x, y, z);
  delay(1);
}
