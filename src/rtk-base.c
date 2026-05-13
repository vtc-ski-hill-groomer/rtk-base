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

char data_received[512] = {0};
char *buf;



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

  //bitrate
    rfm69_bitrate_set(&rfm, RFM69_MODEM_BITRATE_57_6);
  //frequency deviation
    rfm69_fdev_set(&rfm, 70000);
  //fsk bandwidth
    rfm69_rxbw_set(&rfm, RFM69_RXBW_MANTISSA_20, 2);
  //dc free mode
    rfm69_dcfree_set(&rfm, RFM69_DCFREE_WHITENING);
  //power level
  	rfm69_power_level_set(&rfm, 3);
  //broadcast address
    rfm69_broadcast_address_set(&rfm, 0x01);
  //maximum payload length to not ignore
    rfm69_payload_length_set(&rfm, 0xff);



/*
-------------------------------------------------------------------------------
===============================================================================
START INFINITE LOOP
===============================================================================
-------------------------------------------------------------------------------
*/

int len = 0;
	
for(ever) {





/*
-------------------------------------------------------------------------------
-------------------------------------------------------------------------------
GPS/NMEA
-------------------------------------------------------------------------------
-------------------------------------------------------------------------------
*/

while(!uart_is_readable(RTCM_UART));

//printf("\nstart of block\n");
uint8_t c;
uint8_t block[1024];

len = 0;

while(uart_is_readable_within_us(RTCM_UART, 100000)){
  // c = uart_getc(RTCM_UART);
	uart_read_blocking(RTCM_UART, &c, 1);
	block[len] = c;
	printf("%x", c);
	len++;
}


for(int x = 0; x < 4; x++) {
rfm69_write(&rfm, RFM69_REG_FIFO, block, 0xFF);
rfm69_mode_set(&rfm, RFM69_OP_MODE_TX);
bool state = false;
do {
  rfm69_irq2_flag_state(&rfm, RFM69_IRQ2_FLAG_PACKET_SENT, &state);
} while(!state);
}



printf("\npacket sent!\n");
rfm69_mode_set(&rfm, RFM69_OP_MODE_SLEEP);



/*
-------------------------------------------------------------------------------

END GPS/NMEA 

-------------------------------------------------------------------------------
*/









/*
-------------------------------------------------------------------------------

END infinite loopfirmware

-------------------------------------------------------------------------------
*/
	

}//for(ever)



}
