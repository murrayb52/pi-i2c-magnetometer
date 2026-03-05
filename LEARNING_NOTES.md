# Setup
Enable I2C on RPi:
```shell
sudo raspi-config
```
Interface Options > I2C: Enable

Install libraries
```shell
sudo apt-get -y install libi2c-dev
```

Detect I2C devices on I2C Bus 1:
```shell
i2cdetect -y 1
```
![I2C Bus with device detected](docs/images/i2cdetect.png)

Devices are located in /projects/ in Linux. Identify i2c bus number:
```shell
cd /dev
ls | grep i2c
>> i2c-1
```
Bus number is 1. Access device with file open method:

```c
#include <linux/i2c.h> # for 0_RDWR define
int bus = 1
char filename[20];
snprintf{filename, 19, "projects/12c-%d", busNum};
int i2cBus = open(filename, 0_RDWR);
```