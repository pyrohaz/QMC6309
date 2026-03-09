#include "qmc6309.h"

uint8_t Mag_RdAddr8(uint8_t address, uint8_t *value){
  Wire.beginTransmission(MAG_ADDR);
  Wire.write(byte(address));
  Wire.endTransmission();
  Wire.requestFrom(MAG_ADDR, 1, true);
  if(1 <= Wire.available()){
    *value = Wire.read();
  }
  else{
    return 0;
  }

  return 1;
}

uint8_t Mag_WrAddr8(uint8_t address, uint8_t value){
  uint8_t d[2] = {address, value};

  Wire.beginTransmission(MAG_ADDR);
  Wire.write(d, 2);
  Wire.endTransmission();

  return 1;
}

void Mag_Init(void){
  //Enable mag power
  pinMode(MAG_PWR, OUTPUT);
  
  digitalWrite(MAG_PWR,0);
  delay(100);
  
  //Turn on magnetometer
  digitalWrite(MAG_PWR,1);
  delay(100);
  
  //Initialize I2C
  Wire.begin(MAG_SDA, MAG_SCL);
  Wire.setClock(100000);
  delay(100);

  //Initialize registers
  //SET and RESET on, 32 gauss full scale, 1Hz ODR, no reset
  //Mag_WrAddr8(0x0B, 0x00);
  Mag_WrAddr8(0x0B, 0x40);
  //Mag_WrAddr8(0x0A, 0x63);
  Mag_WrAddr8(0x0A, 0xFB);
}

uint8_t Mag_GetXYZ(int16_t *x, int16_t *y, int16_t *z){
  uint8_t sr = 0, ok = 1;
  //Start conversion
  ok &= Mag_WrAddr8(0x0A, 0x0A);
  if(!ok) return ok;

  //Wait for new data
  while(!(sr&(1<<0))){
    ok &= Mag_RdAddr8(0x09, &sr);
    if(!ok) return ok;
    delay(1);
  }

  uint8_t d[6] = {0};
  for(int n = 0; n<6; n++){
    ok &= Mag_RdAddr8(0x01+n, &d[n]);  
  }

  *x = (int16_t)(((uint16_t)d[0]) | (((uint16_t)d[1])<<8));
  *y = (int16_t)(((uint16_t)d[2]) | (((uint16_t)d[3])<<8));
  *z = (int16_t)(((uint16_t)d[4]) | (((uint16_t)d[5])<<8));

  return ok;
}
