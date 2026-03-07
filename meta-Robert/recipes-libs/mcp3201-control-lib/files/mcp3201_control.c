#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <linux/spi/spidev.h>
#include <stdint.h>
#include "mcp3201_control.h"

/*-----------------------------------------------------------------------------
--- Local definitions
-----------------------------------------------------------------------------*/

#ifdef MCP3201_DEBUG
#define MCP3201_DEBUG   0
#endif

#define SPI_DATA_BUFFER_MAX_SIZE    10

#define MCP3201_MAX_ADC_VALUE         4095.0
#define MCP3201_DEFAULT_VREF          5.0

/*-----------------------------------------------------------------------------
--- Local function prototypes
-----------------------------------------------------------------------------*/

static int spi_open(const char *device_path, 
        uint32_t speed, uint8_t bits_per_word, uint8_t mode);
static void spi_close(int fd);

static void print_hex(const uint8_t *data, 
        unsigned int length, const char *label);

static int spi_read(int fd, uint8_t *rx_data, unsigned int length);

/*-----------------------------------------------------------------------------
--- Local variables
-----------------------------------------------------------------------------*/

static int spi_fd = -1;
static uint8_t tx_length = 0;
static uint8_t spi_rx_data_buffer[SPI_DATA_BUFFER_MAX_SIZE] = {0};

/*-----------------------------------------------------------------------------
--- MCP3201 Control Functions
-----------------------------------------------------------------------------*/

int mcp3201_init_dev(uint32_t f_spi_speed, char *f_spi_device, 
        uint8_t f_spi_bits_per_word, uint8_t f_tx_length, uint8_t f_spi_mode) {
    
    spi_fd = spi_open(
        f_spi_device, f_spi_speed, 
        f_spi_bits_per_word, f_spi_mode);

    if (spi_fd < 0) {
        fprintf(stderr, "Failed to initialize SPI device\n");
        return -1;
    }
    if(f_tx_length > SPI_DATA_BUFFER_MAX_SIZE) {
        f_tx_length = SPI_DATA_BUFFER_MAX_SIZE;
    }
    tx_length = f_tx_length;
    return 0;
}


int mcp3201_read_adc(uint16_t *adc_value) {


    if (spi_read(spi_fd, spi_rx_data_buffer, tx_length) < 0) {
        return -1;
    }

    // Combine received bytes into a single ADC value 
    uint16_t temp_val = ((spi_rx_data_buffer[0] & 0x3F) << 8)  // high 4 bits
            |spi_rx_data_buffer[1];                     // low 8 bits

    temp_val >>= 1; 

    *adc_value = temp_val;

    #if MCP3201_DEBUG==1
    print_hex(spi_rx_data_buffer, tx_length, "Received ADC Data");
    #endif
    return 0;
}

float mcp3201_convert_to_voltage(uint16_t adc_value) {
    return ((float)adc_value \
            / (float)MCP3201_MAX_ADC_VALUE) \
            * MCP3201_DEFAULT_VREF;
}



/*-----------------------------------------------------------------------------
--- Local function definitions
-----------------------------------------------------------------------------*/

static int spi_open(const char *device_path, 
        uint32_t speed, uint8_t bits_per_word, uint8_t mode) {
    int fd;
    int ret;

    /* Open the SPI device */
    fd = open(device_path, O_RDWR);
    if (fd < 0) {
        perror("Failed to open SPI device");
        return -1;
    }

    /* Set SPI mode (0-3) */
    ret = ioctl(fd, SPI_IOC_WR_MODE, &mode);
    if (ret == -1) {
        perror("Failed to set SPI mode");
        close(fd);
        return -1;
    }

    /* Set bits per word */
    ret = ioctl(fd, SPI_IOC_WR_BITS_PER_WORD, &bits_per_word);
    if (ret == -1) {
        perror("Failed to set bits per word");
        close(fd);
        return -1;
    }

    /* Set max speed */
    ret = ioctl(fd, SPI_IOC_WR_MAX_SPEED_HZ, &speed);
    if (ret == -1) {
        perror("Failed to set SPI speed");
        close(fd);
        return -1;
    }

    #if MCP3201_DEBUG==1
    printf("SPI device '%s' opened successfully\n", device_path);
    printf("  Mode: %d\n", mode);
    printf("  Bits per word: %d\n", bits_per_word);
    printf("  Speed: %d Hz\n", speed);
    #endif
    
    return fd;
}

static void spi_close(int fd) {
    if (fd >= 0) {
        close(fd);
        #if MCP3201_DEBUG==1
        printf("SPI device closed\n");
        #endif
    }
}

static int spi_read(int fd, uint8_t *rx_data, unsigned int length)
{
    int ret;
    struct spi_ioc_transfer xfer;

    memset(&xfer, 0, sizeof(xfer));

    xfer.tx_buf = (unsigned long)NULL;
    xfer.rx_buf = (unsigned long)rx_data;
    xfer.len = length;
    xfer.speed_hz = 0;  /* Use device default speed */
    xfer.delay_usecs = 0;
    xfer.bits_per_word = 0;  /* Use device default */
    xfer.cs_change = 0;  /* Keep chip select active */

    ret = ioctl(fd, SPI_IOC_MESSAGE(1), &xfer);
    if (ret < 0) {
        perror("SPI_IOC_MESSAGE failed");
        return -1;
    }

    return 0;
}

static void print_hex(const uint8_t *data, 
        unsigned int length, const char *label){
    printf("%s: ", label);
    for (unsigned int i = 0; i < length; i++) {
        printf("%02X ", data[i]);
    }
    printf("\n");
}