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
