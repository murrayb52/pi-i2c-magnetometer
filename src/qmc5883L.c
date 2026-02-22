
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>
#include <linux/i2c-dev.h>
#include <linux/i2c.h>
#include <i2c/smbus.h>
#include <stdio.h>
#include <fcntl.h>  // file interaction

//-----------------------------------------
// Defines
//-----------------------------------------
#define DEVICE_ADDR             0x2C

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

//-----------------------------------------
// Global Variables
//-----------------------------------------
struct i2c_smbus_ioctl_data buffer;
char filename[20];
int file;
uint8_t slave_addr = DEVICE_ADDR;

//-----------------------------------------
// Global Functions
//-----------------------------------------
void init(void){
    file = open(filename, I2C_RDWR);
    int bus = 0x01;
    i2c_smbus_write_word_data(file, REG_CONTROL_1, bus); // Set to continuous measurement mode
}

void who_am_i(void) {
    printf("qmc5883L Magnetometer\n");
}