#include "rp2x_icm20948.h"


int icm20948_mag_init(uint i2c_inst) {
  int status = ICM_ERR;


  
  
  uint8_t buf[2] =  {PWR_MGMT_1, 0x01}; //reg to set followed by CNTL2 mode
  int success = i2c_write_blocking(i2c_get_instance(i2c_inst), _ICM_ADDR, buf, 2, 0);
  if(success != 2) return status;

  buf[0] = USER_CTRL;
  buf[1] = 0x00;
  success = i2c_write_blocking(i2c_get_instance(i2c_inst), _ICM_ADDR, buf, 2, 0);
  if(success != 2) return status;
  
  buf[0] = INT_PIN_CFG;
  buf[1] = 0x02;
  success = i2c_write_blocking(i2c_get_instance(i2c_inst), _ICM_ADDR, buf, 2, 0);
  if(success != 2) return status;
  
  return status;
}


/*

----------------------------------

*/

int icm20948_get_mag(uint i2c_inst, icm20948_reading_t *_icm_reading) {
  
  int status = ICM_ERR; //set this to ok only if it succeeds

  //zero out the readings - if we fail to read values from the device then all zeros will
  //serve as another failure indicator
  _icm_reading->mag_x = 0;
  _icm_reading->mag_y = 0;
  _icm_reading->mag_z = 0;

  //read from the device
  //data is stored as such:
  //HXL=LLLLLLLL HXH=HHHHHHHH
  //which can be read into a buffer uint8_t[2] array
  //so that we can set the highest 8 bits of the mag reading
  //for each axis as the HXH value etci
  uint8_t raw_reading[7] = {0};
  int16_t buf = 0;

  //trigger a single reading
  uint8_t cntl2_buf[2] = {CNTL2, 0x01};
  i2c_write_blocking(i2c_get_instance(i2c_inst), _ICM_MAG_ADDR, cntl2_buf, 2, 0);

  //wait for the DRDY register to flag us that a reading is ready
  uint8_t st1_buf = 0;
  uint8_t st1 = ST1;
  do {
    sleep_ms(10);
    i2c_write_blocking(i2c_get_instance(i2c_inst), _ICM_MAG_ADDR, &st1, 1, 1);
    i2c_read_blocking(i2c_get_instance(i2c_inst), _ICM_MAG_ADDR, &st1_buf, 1, 0);
  } while(!st1_buf & 0x01);
    
  //now that we have verified the status register has data ready, we then read the data
  //NOTE: we must read register ST2 as well - otherwise something happens that someone
  //who doesnt write good english in the datasheet failed to properly articulate
  uint8_t start_addr = HXL;
  i2c_write_blocking(i2c_get_instance(i2c_inst), _ICM_MAG_ADDR, &start_addr, 1, 1);
  int success = i2c_read_blocking(i2c_get_instance(i2c_inst), _ICM_MAG_ADDR, raw_reading, 6, 0);

  uint8_t st2 = ST2;
  i2c_write_blocking(i2c_get_instance(i2c_inst), _ICM_MAG_ADDR, &st2, 1, 1);
  success += i2c_read_blocking(i2c_get_instance(i2c_inst), _ICM_MAG_ADDR, &raw_reading[6], 1, 0);
  //return an error if the i2c read doesnt return the correct number of bytes read
  if(success != 7) return status;
  else status = ICM_OK;

  //set the struct values to the readings

  _icm_reading->mag_x = raw_reading[1];
  _icm_reading->mag_x <<= 8;
  _icm_reading->mag_x |= raw_reading[0];

  _icm_reading->mag_y = raw_reading[3];
  _icm_reading->mag_y <<= 8;
  _icm_reading->mag_y |= raw_reading[2];
  
  _icm_reading->mag_z = raw_reading[5];
  _icm_reading->mag_z <<= 8;
  _icm_reading->mag_z |= raw_reading[4];
  
    
  return status;
}


/*

----------------------------------

*/


int icm20948_get_accel(uint i2c_inst, icm20948_reading_t *_icm_reading) {
  int status = ICM_ERR;

  //zero the readings as with the mag for additional error detection
  _icm_reading->accel_x = 0;
  _icm_reading->accel_y = 0;
  _icm_reading->accel_z = 0;

  uint8_t raw_reading[12] = {0};
  int16_t buf = 0;

  uint8_t start_addr = ACCEL_XOUT_H;
  i2c_write_blocking(i2c_get_instance(i2c_inst), _ICM_ADDR, &start_addr, 1, 1);
  int success = i2c_read_blocking(i2c_get_instance(i2c_inst), _ICM_ADDR, raw_reading, 12, 0);

  if(success != 12) return status;
  else status = ICM_OK;

  _icm_reading->accel_x = raw_reading[1];
  _icm_reading->accel_x <<= 8;
  _icm_reading->accel_x |= raw_reading[1];
  
  _icm_reading->accel_y = raw_reading[2];
  _icm_reading->accel_y <<= 8;
  _icm_reading->accel_y |= raw_reading[3];

  _icm_reading->accel_z = raw_reading[4];
  _icm_reading->accel_z <<= 8;
  _icm_reading->accel_z |= raw_reading[5];

  return status;
}
