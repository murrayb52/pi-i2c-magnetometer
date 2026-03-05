
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>
#include <math.h>
#include <linux/i2c-dev.h>
#include <linux/i2c.h>
#include <i2c/smbus.h>
#include <stdio.h>
#include <fcntl.h>  // file interaction

//-----------------------------------------
// Defines
//-----------------------------------------
#define DEVICE_ADDR             0x2C
#define BUS_NUMBER              0x01

// Registers
#define REG_DATA_OUT_X_LSB      0x00
#define REG_DATA_OUT_X_MSB      0x01
#define REG_DATA_OUT_Y_LSB      0x02
#define REG_DATA_OUT_Y_MSB      0x03
#define REG_DATA_OUT_Z_LSB      0x04
#define REG_DATA_OUT_Z_MSB      0x05
#define REG_STATUS              0x06
#define REG_TEMP_LSB            0x07
#define REG_TEMP_MSB            0x08
#define REG_CONTROL_1           0x09
#define REG_CONTROL_2           0x0A
#define REG_SET_RESET           0x0B
// 0x0C Reserved
#define REG_CHIP_ID             0x0D

#define REGISTER_SIZE_BYTES     0x01
#define REGISTER_SIZE_BITS      0x08

//-----------------------------------------
// Global Variables
//-----------------------------------------
struct i2c_smbus_ioctl_data buffer;
char filename[20];
int device;
uint8_t slave_addr = DEVICE_ADDR;

// ----------------------------------------
// Local Function Declarations
// ----------------------------------------
uint8_t readRegister(uint8_t readRegister, uint8_t* readBuffer);
uint8_t writeRegister(uint8_t writeRegister, uint8_t* writeBufffer);
void getDualRegisterData(uint8_t *readBuffer, uint8_t lsbRegister, uint8_t msbRegister);
void getMagData(int16_t* xBuffer, int16_t* yBuffer, int16_t* zBuffer);


//-----------------------------------------
// Global Functions
//-----------------------------------------
void who_am_i(void) {
    printf("qmc5883L Magnetometer\n");
    if (strcmp(filename, "") == 0) {
        printf("Device not initialised.\n");
    }
    else {
        printf("Device initialised.\n");
    }
}

bool initDevice(void){
    bool result = false;
    snprintf(filename, 19, "/projects/i2c-%d", BUS_NUMBER);
    uint8_t writebuffer[] = {0x01};
    if (writeRegister(REG_CONTROL_1, writebuffer) == 0) {
        result = true;
    }

    return result;
}

void getMagAngleMeasurements(float *yawDegrees, float *tiltDegrees) {
    // Yaw value is degrees between magnetic north and the device's current heading, measured in the horizontal plane.
    // Tilt value is degrees between the device's current heading and the horizontal plane.

    // Read X, Y and Z measurements
    int16_t x = 0;
    int16_t y = 0;
    int16_t z = 0;
    getMagData(&x, &y, &z);

    // convert rectangular coordinates to spherical coordinates
    // https://www.youtube.com/watch?v=_7Gt3Lla1pk
    // tan(pan) = y/x
    float thetaRads = atan2(y, x);
    *yawDegrees = thetaRads * (180.0 / M_PI); // Convert radians to degrees

    // phi = arcsin(z / rho)
    // rho = sqrt(x^2 + y^2 + z^2)
    float rho = sqrt((x * x) + (y * y) + (z * z));
    float phiRads = asin(fmaxf( -1.0, fminf(1.0, z / rho ))); // Clamp value to [-1, 1] to avoid domain errors in asin
    *tiltDegrees = phiRads * (180.0 / M_PI); // Convert radians to degrees
}


//-----------------------------------------
// Local Functions
//-----------------------------------------
uint8_t readRegister(uint8_t readRegister, uint8_t* readBuffer) {
    device = open(filename, I2C_RDWR);
    uint8_t numBytes = i2c_smbus_read_block_data(device, readRegister, readBuffer); // Set to continuous measurement mode
    return numBytes;
}

uint8_t writeRegister(uint8_t writeRegister, uint8_t* writeBufffer) {
    device = open(filename, I2C_RDWR);
    uint8_t numBytes = i2c_smbus_write_block_data(device, writeRegister, REGISTER_SIZE_BYTES, writeBufffer);
    return numBytes;
}

void getDualRegisterData(uint8_t *readBuffer, uint8_t lsbRegister, uint8_t msbRegister) {
    uint8_t lsb = 0;
    uint8_t msb = 0;

    (void)readRegister(lsbRegister, &lsb);
    (void)readRegister(msbRegister, &msb);

    int16_t result = (msb << REGISTER_SIZE_BITS) | (lsb);
    (void)memcpy(&readBuffer[0], &result, (2 * REGISTER_SIZE_BYTES));
}

void getMagData(int16_t* xBuffer, int16_t* yBuffer, int16_t* zBuffer) {
    uint8_t xLsb = 0;
    uint8_t xMsb = 0;
    uint8_t yLsb = 0;
    uint8_t yMsb = 0;
    uint8_t zLsb = 0;
    uint8_t zMsb = 0;

    // Read all measurements in sequence
    (void)readRegister(REG_DATA_OUT_X_LSB, &xLsb);
    (void)readRegister(REG_DATA_OUT_X_MSB, &xMsb);

    (void)readRegister(REG_DATA_OUT_Y_LSB, &yLsb);
    (void)readRegister(REG_DATA_OUT_Y_MSB, &yMsb);

    (void)readRegister(REG_DATA_OUT_Z_LSB, &zLsb);
    (void)readRegister(REG_DATA_OUT_Z_MSB, &zMsb);

    // Combine LSB and MSB of each axis
    int16_t xResult = (xMsb << REGISTER_SIZE_BITS) | xLsb;
    int16_t yResult = (yMsb << REGISTER_SIZE_BITS) | yLsb;
    int16_t zResult = (zMsb << REGISTER_SIZE_BITS) | zLsb;

    // Copy axis measurements to input buffers
    (void)memcpy(xBuffer, &xResult, (2 * REGISTER_SIZE_BYTES));
    (void)memcpy(yBuffer, &yResult, (2 * REGISTER_SIZE_BYTES));
    (void)memcpy(zBuffer, &zResult, (2 * REGISTER_SIZE_BYTES));
}