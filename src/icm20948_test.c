#include <stdio.h>
#include <math.h>

#include "pico/stdlib.h"
#include "hardware/uart.h"
#include "tusb.h"

#include "can2040.h"
#include "rp2x_icm20948.h"
//#include "minmea.h"

#define ever ;;

#define NMEA_UART uart0
#define BAUD_RATE 38400

void main() {

	//init serial comms
	stdio_init_all();

	//init uart for NMEA
	uart_init(NMEA_UART, BAUD_RATE);
	gpio_set_function(1, UART_FUNCSEL_NUM(NMEA_UART, UART_RX_PIN));

	//init i2c for the magnetometer
	i2c_init(i2c0, 100*1000);
	uint icm_i2c_inst = i2c_get_index(i2c0);
	gpio_set_function(16, GPIO_FUNC_I2C);
	gpio_set_function(17, GPIO_FUNC_I2C);
	gpio_pull_up(16);
	gpio_pull_up(17);
	
	while (!tud_cdc_connected()) { sleep_ms(100); }; //wait for usb to connect
	printf("hello\n\n");
	sleep_ms(100);

	icm20948_reading_t icm_reading; //stores the magnetometer data
	int status = 0; //error detection

	icm20948_mag_init(icm_i2c_inst);

	sleep_ms(10);


	icm_reading.mag_x = 0;
	icm_reading.mag_y = 0;
	icm_reading.mag_z = 0;
	icm_reading.accel_x = 0;
	icm_reading.accel_y = 0;
	icm_reading.accel_z = 0;
	
	int32_t mag_x = 0; //to store final and intermediate values to average - this is raw data
	int32_t mag_y = 0; //so it is best to use additional bits
	int32_t mag_z = 0;

	int32_t accel_x = 0;
	int32_t accel_y = 0;
	int32_t accel_z = 0;

	int n = 10; //no of iterations to average each reading

	//variables to use to calculate heading
	float gx = 0.0;
	float gy = 0.0;
	float gz = 0.0;//accelerometer

	float bx = 0.0;
	float by = 0.0;
	float bz = 0.0;//magnetometer

	float gz2 = 0.0;
	float by2 = 0.0;
	float bz2 = 0.0;
	float bx3 = 0.0;//intermediates
	
	float phi = 0.0; //roll
	float theta = 0.0; //pitch
	float psi = 0.0; //yaw

	
	
	for(ever) {


	printf("\e[1;1H\e[2J");


	//take and average n magnetometer readings
	mag_x = 0;
	mag_y = 0;
	mag_z = 0;
	for(int i = 0; i < n; i++) {
		status = icm20948_get_mag(icm_i2c_inst, &icm_reading);
		if(status) break;
		mag_x += icm_reading.mag_x;
		mag_y += icm_reading.mag_y;
		mag_z += icm_reading.mag_z;
	}
	mag_x /= n;
	mag_y /= n;
	mag_z /= n;

	//print the mag data
	printf("\n\n--------\n");
	printf("magnetometer status: %s\nx: %i\ny: %i\nz: %i\n\n", status?"ERR":"OK", mag_x, mag_y, mag_z);
	float heading_xy = - atan2(icm_reading.mag_y, icm_reading.mag_x) * 180 / M_PI;
	heading_xy += 180;
	printf("magnetic bearing, averaged over %i readings, not compensated for Z-tilt:\n%f\n\n", n, heading_xy);

	//get the accelerometer data now
	accel_x = 0;
	accel_y = 0;
	accel_z = 0;
	for(int i = 0; i < n; i++) {
		status = icm20948_get_accel(icm_i2c_inst, &icm_reading);
		if(status) break;
		accel_x += icm_reading.accel_x;
		accel_y += icm_reading.accel_y;
		accel_z += icm_reading.accel_z;
	}
	accel_x /= n;
	accel_y /= n;
	accel_z /= n;

	printf("accelerometer status: %s\naveraged %i readings:\nx: %i\ny: %i\nz: %i\n\n", status?"ERR":"OK", n, accel_x, accel_y, accel_z);

	//compensation for z axis tilt
	
	// set our short variables
	gx = accel_x;
	gy = accel_y;
	gz = accel_z;
	bx = mag_x;
	by = mag_y;
	bz = mag_z;

	//roll	
	phi = atan2(gy, gz);

	//pitch
	gz2 = gy * sin(phi) + gz * cos(phi);
	theta = atan(-gx / gz2);

	//yaw aka heading
	by2 = bz * sin(phi) - by * cos(phi);
	bz2 = by * sin(phi) + bz * cos(phi);
	bx3 = bx * cos(theta) + bz2 * sin(theta);
	psi = atan2(by2, bx3);
	psi *= (180.0 / 3.14);
	psi += 180;
	

	printf("z-tilt compensated heading:\n%f\n", psi);
	switch((int)psi) {
		case 306 ... 360:
		case 0 ... 45:
			printf("North\n\n");
			break;
			
		case 46 ... 135:
			printf("East\n\n");
			break;

		case 136 ... 225:
			printf("South\n\n");
			break;

		case 226 ... 305:
			printf("West\n\n");
			break;

		default:
		printf("error\n\n");
		break;
	}
	
	
	
		sleep_ms(1000);
	}

	

}


