#ifndef MCP3201_CONTROL_H
#define MCP3201_CONTROL_H

#include <stdint.h>

int mcp3201_init_dev(uint32_t f_spi_speed, char *f_spi_device, 
        uint8_t f_spi_bits_per_word, uint8_t f_tx_length, uint8_t f_spi_mode);

int mcp3201_read_adc(uint16_t *adc_value);
float mcp3201_convert_to_voltage(uint16_t adc_value);

#endif /* MCP3201_CONTROL_H */