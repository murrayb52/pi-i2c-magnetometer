
#ifndef qmc5883L_H
#define qmc5883L_H

#include <stdint.h>
#include <stdbool.h>

void who_am_i(void);
bool initDevice(void);
void getMagAngleMeasurements(float *yawDegrees, float *tiltDegrees);
void getMagData(int16_t* xBuffer, int16_t* yBuffer, int16_t* zBuffer);

#endif /* qmc5883L_H */