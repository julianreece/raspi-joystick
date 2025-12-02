
#include "mcp3008.h"

mcp3008_t* mcp3008_init(uint8_t channel, spi_inst_t* instance) {

	mcp3008_t* mcp = malloc(sizeof(mcp3008_t));
	if (mcp == NULL) {
		uart_printf("failed to allocate memory for MCP3008 channel (%d bytes)\n", sizeof(mcp3008_t));
		return NULL;
	}
	
	mcp->channel = channel;
	mcp->spi_instance = instance;
	
	uart_printf("mcp3008 channel %d initalized on spi%d\n", mcp->channel, mcp->spi_instance == spi0 ? 0 : 1);
	
	spi_init(mcp->spi_instance, MCP3008_SPI_BAUDRATE);
    spi_set_format(mcp->spi_instance, MCP3008_DATA_BITS, SPI_CPOL_0, SPI_CPHA_0, SPI_MSB_FIRST);
    
    gpio_init(MCP3008_SPI_PIN_CS);
    gpio_set_dir(MCP3008_SPI_PIN_CS, GPIO_OUT);
    
    gpio_set_function(MCP3008_SPI_PIN_SCK, GPIO_FUNC_SPI);
    gpio_set_function(MCP3008_SPI_PIN_MISO, GPIO_FUNC_SPI);
    gpio_set_function(MCP3008_SPI_PIN_MOSI, GPIO_FUNC_SPI);
    
    gpio_put(MCP3008_SPI_PIN_CS, 1);
    
    uart_printf("mcp3008 ch%d ready\n", mcp->channel);
	
	return mcp;
}

void mcp3008_deinit(mcp3008_t* device) {
	
	if (device) {
		free(device);
		device = NULL;
		uart_printf("mcp3008 channel deinitalized\n");
	}
}

uint16_t mcp3008_read(mcp3008_t* device) {
	
	if (device == NULL) {
		uart_printf("device is null\n");
		return -1;
	}

	// 3 bytes each way
	uint8_t tx_buf[3] = { 0b00000001, 0, 0 };
	uint8_t rx_buf[3];

	tx_buf[1] = 0b10000000 | (device->channel << 4); // signal bit + set 3 config bits (D2-D0)

	gpio_put(MCP3008_SPI_PIN_CS, 0);
	
	for (int i=0; i<3; i++) {
	    spi_write_read_blocking(device->spi_instance, &tx_buf[i], &rx_buf[i], sizeof(uint8_t));
	}

	gpio_put(MCP3008_SPI_PIN_CS, 1);

	// set first 5 bits + null bit to zero and shift left 8 bits
	return ((rx_buf[1] & 0b00000011) << 8) | rx_buf[2];
}
