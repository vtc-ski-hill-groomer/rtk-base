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

#define CAN_QUEUE_SIZE 128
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
	if(notify == CAN2040_NOTIFY_RX) {

		//reject if not the correct id (by simply exiting)
		//uint32_t id = msg->id;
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
	uint32_t sys_clock = SYS_CLK_HZ, bitrate = 500*1000;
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
	
	//while (!tud_cdc_connected()) { sleep_ms(100); }; //wait for usb to connect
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


for(ever) {
	//clear the computer's terminal screen so we can keep everything tidy looking
	//this may only work on POSIX systems
	//printf("\e[1;1H\e[2J");
	

/*
-------------------------------------------------------------------------------
-------------------------------------------------------------------------------
can2040 receive message
-------------------------------------------------------------------------------
-------------------------------------------------------------------------------
*/

push_pos = can_queue.push_pos;
pull_pos = can_queue.pull_pos;
if(push_pos == pull_pos) continue;

struct can2040_msg *qmsg = &can_queue.queue[pull_pos % CAN_QUEUE_SIZE];
struct can2040_msg msg = *qmsg;

can_queue.pull_pos++;

printf("received a message over can bus:\n\n");
printf("id: %x\n", msg.id);
printf("dlc: %d\n", msg.dlc);
printf("data:\n%x\n", msg.data[0]);

/*
-------------------------------------------------------------------------------

END can rx message

-------------------------------------------------------------------------------
*/
	
	
		sleep_ms(10);
	}//forever loop

/*
-------------------------------------------------------------------------------

END infinite loop

-------------------------------------------------------------------------------
*/
	

}


