#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <math.h>

#include "pico/stdlib.h"
#include "pico/multicore.h"
#include "hardware/uart.h"
#include "tusb.h"

#include "can2040.h"
#include "rp2x_icm20948.h"
#include "rp2x_rfm69.h"

#define ever ;;
#define ERR 0
#define OK 1

#define FLAG_VALUE 123

#define RTCM_UART uart0
#define RTCM_RX_PIN 1
#define BAUD_RATE 38400 //default baudrate of the ZED-F20P

// #define RFM69_HIGH_POWER
#define SPI_INST spi0
#define PIN_MISO (20)
#define PIN_CS   (26)
#define PIN_SCK  (18)
#define PIN_MOSI (19)
#define PIN_RST  (27)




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


	uart_init(RTCM_UART, BAUD_RATE);
	gpio_set_function(RTCM_RX_PIN, UART_FUNCSEL_NUM(RTCM_UART, UART_RX_PIN));
		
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
GPS/NMEA setup�
-------------------------------------------------------------------------------
-------------------------------------------------------------------------------
*/




/*
-------------------------------------------------------------------------------

END GPS/NMEA setup

-------------------------------------------------------------------------------
*/




    spi_init(SPI_INST, 1000*1000);
    gpio_set_function(PIN_MISO, GPIO_FUNC_SPI);
    gpio_set_function(PIN_SCK, GPIO_FUNC_SPI);
    gpio_set_function(PIN_MOSI, GPIO_FUNC_SPI);
    gpio_init(PIN_CS);
    gpio_set_dir(PIN_CS, GPIO_OUT);
    gpio_put(PIN_CS, 1);


    rfm69_context_t rfm;
    struct rfm69_config_s config = {
    	.spi = SPI_INST,
    	.pin_cs = PIN_CS,
    	.pin_rst = PIN_RST
    };
    if(!rfm69_init(&rfm, &config)) {
    	printf("failed to init rfm69 :(\n");
    	while(1) {tight_loop_contents();}
    }

    rfm69_frequency_set(&rfm, 915000000);
  //bitrate
    rfm69_bitrate_set(&rfm, RFM69_MODEM_BITRATE_57_6);
  //frequency deviation
    rfm69_fdev_set(&rfm, 70000);
  //fsk bandwidth
    rfm69_rxbw_set(&rfm, RFM69_RXBW_MANTISSA_20, 2);
  //dc free mode
    rfm69_dcfree_set(&rfm, RFM69_DCFREE_WHITENING);
  //power level
  	rfm69_power_level_set(&rfm, RFM69_PA_HIGH_MAX);
  //broadcast address
    rfm69_node_address_set(&rfm, 0x99);
  //maximum payload length to not ignore
    rfm69_payload_length_set(&rfm, 0xff);

    rfm69_packet_format_set(&rfm, RFM69_PACKET_VARIABLE);


/*
-------------------------------------------------------------------------------
===============================================================================
START INFINITE LOOP
===============================================================================
-------------------------------------------------------------------------------
*/

int len = 0;

char msg[66] = {0};
uint8_t msg_size = 0;
uint8_t buf[1025] = {0};
uint8_t broadcast_addr = 0x73;


for(ever) {

uint len = 0;
while(uart_is_readable_within_us(RTCM_UART, 100000)) {
  uart_read_blocking(RTCM_UART, buf+(len++), 1);
}
for(int i = 0; i < len; i++) {
  printf("%x", buf[i]);
}



#define MAX_DATA_SIZE 64
while(len) {

  //check if length of data is longer than max packet size
  if(len > MAX_DATA_SIZE) {
    msg_size = MAX_DATA_SIZE; //if so, send max packet size
    len -= MAX_DATA_SIZE; //subtract max packet size so we can see how much is left next time
  }
  else {
    msg_size = len; //if not, send all of it (up to max packet size)
    len = 0; //were sending it all, so set len to 0 to not loop again
  }

  msg[0] = msg_size+1; //first byte is packet size
  msg[1] = broadcast_addr; //second byte is the receiver address
  for(int i = 0; i < msg_size; i++) { //fill msg with msg_size bytes
    msg[i+2] = buf[i]; //up to the first 64 bytes
  }//for
  //now we need to, if the buffer is more than 64 bytes, shift it left by 64
  //since that is the amount we are sending now
  //
  //weve already subtracted 64 so we just need to check if anything exists still
  if(len) {
    for(int i = 0; i < len; i++) { //only the remaining len bytes need to move
      buf[i] = buf[i+MAX_DATA_SIZE]; 
    }//for
  }//if
  rfm69_write(&rfm, RFM69_REG_FIFO, msg, msg_size+2);
  rfm69_mode_set(&rfm, RFM69_OP_MODE_TX);
  bool state = false;
  while(!state){
    rfm69_irq2_flag_state(&rfm, RFM69_IRQ2_FLAG_PACKET_SENT, &state);
  }

  printf("\npacket of size %u sent: remaining length %u\n", msg_size, len);
  for(int i = 2; i < msg_size; i++){printf("%x", msg[i]);} printf("\n");
  rfm69_mode_set(&rfm, RFM69_OP_MODE_SLEEP);
  sleep_ms(100);
}//while(len)
	
}//for(ever)



}//main

