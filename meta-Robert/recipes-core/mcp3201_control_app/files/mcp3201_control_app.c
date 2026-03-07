#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <stdint.h>
#include "mcp3201_control.h"

int main(int argc, char *argv[]) { 
    
    int opt = 0; 
    uint32_t spi_speed = 1000000; // Default SPI speed: 1 MHz
    char *spi_device = "/dev/spidev0.0"; // Default SPI device
    uint8_t spi_bits_per_word = 8; // Default bits per word
    uint8_t tx_length = 2; // Default transaction length (2 bytes for MCP3201)
    uint8_t spi_mode = 3; // Default SPI mode (CPOL=1, CPHA=1 for MCP3201)
    uint8_t cycles = 1; // Default number of read cycles

    while((opt = getopt(argc, argv, "s:d:b:l:m:c:")) != -1) {
        switch (opt) {
            case 's':
                spi_speed = strtoul(optarg, NULL, 0);
                break;
            case 'd':
                spi_device = optarg;
                break;
            case 'b':
                spi_bits_per_word = (uint8_t)strtoul(optarg, NULL, 0);
                break;
            case 'l':
                tx_length = (uint8_t)strtoul(optarg, NULL, 0);
                break;
            case 'c':
                cycles = (uint8_t)strtoul(optarg, NULL, 0);
                break;
            case 'm':
                spi_mode = (uint8_t)strtoul(optarg, NULL, 0);
                break;
            default:
                fprintf(stderr, "Usage: %s [-s spi_speed] "
                    "[-d spi_device] [-b bits_per_word] "
                    "[-l tx_length] [-m spi_mode] [-c cycles]\n", argv[0]);
                return EXIT_FAILURE;
        }
    }

    
    uint16_t adc_value;

    int stat = 0; 

    stat = mcp3201_init_dev(
        spi_speed, 
        spi_device, 
        spi_bits_per_word, 
        tx_length, 
        spi_mode);

    if (stat < 0) {
        fprintf(stderr, "Failed to initialize MCP3201 device\n");
        return EXIT_FAILURE;
    }

    printf("\n"); 

    for (uint8_t i = 0; i < cycles; i++) {
        stat = mcp3201_read_adc(&adc_value);

        if (stat < 0) {
            fprintf(stderr, "Failed to read ADC value\n");
            return EXIT_FAILURE;
        }

        float voltage = mcp3201_convert_to_voltage(adc_value);

        printf("ADC Value: %04u, voltage: %.2f V\r", adc_value, voltage);
        fflush(stdout);

        usleep(10); // Sleep for x us between reads

        if(cycles == 255) {
            // infinite loop mode: 
            i = 0; 
        }
    }

    return EXIT_SUCCESS;
    
}