#ifndef QMC6309_H
#define QMC6309_H

#include <arduino.h>
#include <Wire.h>

/*
 * Pin defines
 */
#define MAG_SCL     9
#define MAG_SDA     10
#define MAG_PWR		5

/*
 * Default address
 */
#define MAG_ADDR    (0x7C)

void Mag_Init(void);

uint8_t Mag_RdAddr8(uint8_t address, uint8_t *value);
uint8_t Mag_WrAddr8(uint8_t address, uint8_t value);
uint8_t Mag_GetXYZ(int16_t *x, int16_t *y, int16_t *z);

#endif