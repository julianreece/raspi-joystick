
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

// if a second mcp3008 is added, put chip select pin into struct
typedef struct mcp3008_t {
	uint8_t channel; // Channels/pins 0-7 on chip
	spi_inst_t* spi_instance; // pico spi0 or spi1
} mcp3008_t;

mcp3008_t* mcp3008_init(uint8_t channel, spi_inst_t* instance);

void mcp3008_deinit(mcp3008_t* device);

uint16_t mcp3008_read(mcp3008_t* device);

#endif /* MCP3008_H */
