#include "hardware/i2c.h"
#include <stdint.h>
#include <stdio.h>

//device address
#define _ICM_ADDR 0x69
#define _ICM_MAG_ADDR 0x0C

//registers

#define USER_CTRL 0x03 //control register to enable the magnetometer
#define PWR_MGMT_1 0x06
#define INT_PIN_CFG 0x0F

//accelerometer
#define ACCEL_XOUT_H 0x2D
#define ACCEL_XOUT_L 0x2E
#define ACCEL_YOUT_H 0x2F
#define ACCEL_YOUT_L 0x30
#define ACCEL_ZOUT_H 0x31
#define ACCEL_ZOUT_L 0x32

//magnetometer
#define WIA2  0x01 //device id
#define ST1   0x10 //status 1
#define HXL   0x11 //x-axis low bits
#define HXH   0x12 //x-axis high bits
#define HYL   0x13 //y-axis low bits
#define HYH   0x14 //y-axis high bits
#define HZL   0x15 //z-axis low bits
#define HZH   0x16 //z-axis high bits
#define ST2   0x18 //status 2
#define CNTL2 0x31 //control 2
#define CNTL3 0x32 //control 3i


enum _icm_status {
  ICM_OK = 0,
  ICM_ERR = 1
};

enum _icm_mag_mode {
  POWER_DOWN = -1,
  SINGLE = 0,
  CONT_1 = 1,
  CONT_2 = 2,
  CONT_3 = 3,
  CONT_4 = 4,
  SELF_TEST = 5
};

typedef struct {
  int16_t mag_x;
  int16_t mag_y;
  int16_t mag_z;
  int16_t accel_x;
  int16_t accel_y;
  int16_t accel_z;
} icm20948_reading_t;

int icm20948_mag_init(uint i2c_inst);

int icm20948_get_mag(uint i2c_inst, icm20948_reading_t *_icm_reading);

int icm20948_get_accel(uint i2c_inst, icm20948_reading_t *_icm_reading);
