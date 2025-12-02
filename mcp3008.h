
#ifndef MCP3008_H
#define MCP3008_H

#include <stdlib.h>

#include "pico/stdlib.h"
#include "hardware/spi.h"

#include "uart.h"

#define MCP3008_SPI_BAUDRATE 	1000000
#define MCP3008_DATA_BITS 		8

#define MCP3008_SPI_PIN_MOSI 	16 // RX
#define MCP3008_SPI_PIN_CS 		17 // Chip select, active low
#define MCP3008_SPI_PIN_SCK 	18 // Clock
#define MCP3008_SPI_PIN_MISO 	19 // TX 

// spi_inst_t* MCP3008_SPI_INST = spi0;
#define MCP3008_SPI_INST spi0
 
// unused for now
typedef struct MCP3008 {
	uint8_t channel; // Channels/pins 0-7 on chip
} MCP3008;

MCP3008* mcp3008_init();
void mcp3008_deinit(MCP3008* device);
int mcp3008_read(MCP3008* device, uint8_t channel);

#endif /* MCP3008_H */
