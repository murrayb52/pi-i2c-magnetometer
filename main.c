#include <stdio.h>
#include "src/qmc5883L.h"

// 1. open connection to bus via file open method (/dev/i2c-[bus]/)
// 2. set slave address with ioctl() system call


int main(int argc, char *argv[]) {
  who_am_i();
  return 0;
};
