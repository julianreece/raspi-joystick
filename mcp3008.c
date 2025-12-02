
#include "mcp3008.h"

MCP3008* mcp3008_init() {

	MCP3008* mcp = malloc(sizeof(MCP3008));

	spi_init(MCP3008_SPI_INST, MCP3008_SPI_BAUDRATE);
    spi_set_format(MCP3008_SPI_INST, MCP3008_DATA_BITS, SPI_CPOL_0, SPI_CPHA_0, SPI_MSB_FIRST);
    
    gpio_init(MCP3008_SPI_PIN_CS);
    gpio_set_dir(MCP3008_SPI_PIN_CS, GPIO_OUT);
    
    gpio_set_function(MCP3008_SPI_PIN_SCK, GPIO_FUNC_SPI);
    gpio_set_function(MCP3008_SPI_PIN_MISO, GPIO_FUNC_SPI);
    gpio_set_function(MCP3008_SPI_PIN_MOSI, GPIO_FUNC_SPI);
    
    gpio_put(MCP3008_SPI_PIN_CS, 1);
	
	return mcp;
}

void mcp3008_deinit(MCP3008* device) {
	
	spi_deinit(MCP3008_SPI_INST);
	free(device);
}

int mcp3008_read(MCP3008* mcp, uint8_t channel) {

	uint8_t tx_buf[3] = { 0, 0, 0 };
	uint8_t rx_buf[3] = { 0, 0, 0 };

	tx_buf[0] = 0b00000001;
	tx_buf[1] = 0b10000000 | (channel << 4);

	gpio_put(MCP3008_SPI_PIN_CS, 0);
	for (int i=0; i<3; i++) {
	    spi_write_read_blocking(MCP3008_SPI_INST, &tx_buf[i], &rx_buf[i], sizeof(uint8_t));
	}
	gpio_put(MCP3008_SPI_PIN_CS, 1);

	return ((rx_buf[1] & 0b00000011) << 8) | rx_buf[2];
}
