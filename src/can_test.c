#include <stdio.h>
#include <math.h>

#include "pico/stdlib.h"
#include "pico/multicore.h"
#include "hardware/uart.h"
#include "tusb.h"

#include "can2040.h"
#include "rp2x_icm20948.h"
//#include "minmea.h"

#define ever ;;

#define NMEA_UART uart0
#define BAUD_RATE 38400

#define ICM_I2C i2c0

#define CAN_QUEUE_SIZE 256
#define CAN_RX_ID 0x99
#define CAN_RX_PIN 4
#define CAN_TX_PIN 5

#define FLAG_VALUE 123 //from the multicore example



/*
-------------------------------------------------------------------------------
-------------------------------------------------------------------------------
can2040 setup & declarations
-------------------------------------------------------------------------------
-------------------------------------------------------------------------------
*/

//setting up a queue so that we can catch messages and process at our own speed
static struct {
	uint32_t pull_pos;
	volatile uint32_t push_pos;
	struct can2040_msg queue[CAN_QUEUE_SIZE];
} can_queue;

//internal can2040 stuff
static struct can2040 cbus;

static void
can2040_cb(struct can2040 *cd, uint32_t notify, struct can2040_msg *msg) {
	if(notify & CAN2040_NOTIFY_RX) {

		//reject if not the correct id (by simply exiting)
		uint32_t id = msg->id;
		//if(id != CAN_RX_ID) return;

		//add this message to our queue
		uint32_t push_pos = can_queue.push_pos;
		uint32_t pull_pos = can_queue.pull_pos;
		//but not if no space is left
		if(push_pos+1 == pull_pos) return;

		can_queue.queue[push_pos % CAN_QUEUE_SIZE] = *msg;
		can_queue.push_pos = push_pos +1;
	}
}


//pio interrupt handler
static void PIOx_IRQHandler(void) {
	can2040_pio_irq_handler(&cbus);
}



void canbus_setup(void) {
	uint32_t pio_num = 0;
	uint32_t sys_clock = SYS_CLK_HZ, bitrate = 125*1000;
	uint32_t gpio_rx = CAN_RX_PIN, gpio_tx = CAN_TX_PIN;

	//setup the can2040 library stuff
	can2040_setup(&cbus, pio_num);
	can2040_callback_config(&cbus, can2040_cb);

	//set up the pio irqs for canbus
	irq_set_exclusive_handler(PIO0_IRQ_0, PIOx_IRQHandler);
	irq_set_priority(PIO0_IRQ_0, 1);
	irq_set_enabled(PIO0_IRQ_0, 1);

	//start the pio program
	can2040_start(&cbus, sys_clock, bitrate, gpio_rx, gpio_tx);
}


/*
-------------------------------------------------------------------------------

END can2040 setup & declarations

-------------------------------------------------------------------------------
*/



/*
-------------------------------------------------------------------------------
===============================================================================
START MAIN
===============================================================================
-------------------------------------------------------------------------------
*/


void main() {

	
/*
-------------------------------------------------------------------------------
-------------------------------------------------------------------------------
IO setup
-------------------------------------------------------------------------------
-------------------------------------------------------------------------------
*/

	//init serial comms
	stdio_init_all();

	//init uart for NMEA
	uart_init(NMEA_UART, BAUD_RATE);
	gpio_set_function(1, UART_FUNCSEL_NUM(NMEA_UART, UART_RX_PIN));

	//init i2c for the magnetometer
	i2c_init(ICM_I2C, 100*1000);
	uint icm_i2c_inst = i2c_get_index(ICM_I2C);
	gpio_set_function(16, GPIO_FUNC_I2C);
	gpio_set_function(17, GPIO_FUNC_I2C);
	gpio_pull_up(16);
	gpio_pull_up(17);
	
	while (!tud_cdc_connected()) { sleep_ms(100); }; //wait for usb to connect
	printf("hello\n\n");
	sleep_ms(100);

/*
-------------------------------------------------------------------------------

END IO setup

-------------------------------------------------------------------------------
*/


/*
-------------------------------------------------------------------------------
-------------------------------------------------------------------------------
CAN2040 setup
-------------------------------------------------------------------------------
-------------------------------------------------------------------------------
*/

canbus_setup();

uint32_t push_pos = can_queue.push_pos;
uint32_t pull_pos = can_queue.pull_pos;

/*
-------------------------------------------------------------------------------

END CAN2040 setup

-------------------------------------------------------------------------------
*/



/*
-------------------------------------------------------------------------------
-------------------------------------------------------------------------------
Second core NMEA reading setup
-------------------------------------------------------------------------------
-------------------------------------------------------------------------------
*/

//this is from the multicore example from the pico sdk
//will be updated once i get to this

void core1_entry() {

    multicore_fifo_push_blocking(FLAG_VALUE);

    uint32_t g = multicore_fifo_pop_blocking();

    if (g != FLAG_VALUE)
        printf("Hmm, that's not right on core 1!\n");
    else
        printf("Its all gone well on core 1!");

    while (1)
        tight_loop_contents();
}

/*
-------------------------------------------------------------------------------

END Second core NMEA reading setup

-------------------------------------------------------------------------------
*



/*
-------------------------------------------------------------------------------
-------------------------------------------------------------------------------
ICM20948 magnetometer initializations and declarations
-------------------------------------------------------------------------------
-------------------------------------------------------------------------------
*/



/*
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
	
	int32_t mag_x = 0; //to store values to avg - this is raw data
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

	*/
	
/*
-------------------------------------------------------------------------------

END ICM20948 magnetometer initializations and declarations

-------------------------------------------------------------------------------
*/

/*
-------------------------------------------------------------------------------
===============================================================================
START INFINITE LOOP
===============================================================================
-------------------------------------------------------------------------------
*/

	int count = 0;
	
for(ever) {
	//clear the computer's terminal screen so we can keep everything tidy looking
	//this may only work on POSIX systems
  //printf("\e[1;1H\e[2J");



/*
-------------------------------------------------------------------------------
-------------------------------------------------------------------------------
ICM20948 magnetometer loop
-------------------------------------------------------------------------------
-------------------------------------------------------------------------------
*/

/*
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

*/	
/*
-------------------------------------------------------------------------------

END ICM20948 magnetometer loop

-------------------------------------------------------------------------------
*/


/*
-------------------------------------------------------------------------------
-------------------------------------------------------------------------------
can2040 send message
-------------------------------------------------------------------------------
-------------------------------------------------------------------------------
*/


	push_pos = can_queue.push_pos;
	pull_pos = can_queue.pull_pos;
	if(push_pos == pull_pos) goto TRANSMIT;
	struct can2040_msg *qmsg = &can_queue.queue[pull_pos % CAN_QUEUE_SIZE];
	struct can2040_msg msg = *qmsg;

	can_queue.pull_pos++;

	printf("message received:\n");
	printf("id: %x\n", msg.id);
	printf("dlc: %d\n", msg.dlc);
	printf("data:\n");
	for(int i = 0; i < msg.dlc; i++) {
		printf("%x %x\n", msg.data[i], msg.data32[i]);
	}


TRANSMIT:

	sleep_us(1);
	struct can2040_msg tmsg;
	tmsg.id = 0x01;
	tmsg.dlc = 4;
	tmsg.data[0] = count++;
	tmsg.data[1] = 0x69;
	tmsg.data[2] = 0x45;
	tmsg.data[3] = '!';
	int canstatus = can2040_transmit(&cbus, &tmsg);
	printf("\ncan2040: sent message status %d\n", canstatus);

/*
-------------------------------------------------------------------------------

END ICM20948 magnetometer loop

-------------------------------------------------------------------------------
*/
	
	
		sleep_ms(5000);
	}//forever loop

/*
-------------------------------------------------------------------------------

END infinite loop

-------------------------------------------------------------------------------
*/
	

}


