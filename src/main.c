#include <stdio.h>
#include <zephyr/kernel.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/drivers/spi.h>
#include <zephyr/device.h>
#include <zephyr/devicetree.h>

#define SLEEP_TIME_MS   5000
#define LED0_NODE DT_ALIAS(led0)
#define SPI1_CS GPIO_DT_SPEC_GET(DT_NODELABEL(spi1_cs_gpio), gpios)

static const struct device *spi1_dev = DEVICE_DT_GET(DT_NODELABEL(spi1));
static const struct gpio_dt_spec led = GPIO_DT_SPEC_GET(LED0_NODE, gpios);
static struct spi_config spi_cfg = {
	.frequency = 1000000U,
	.operation = SPI_WORD_SET(8) | SPI_TRANSFER_MSB | SPI_MODE_CPOL | SPI_MODE_CPHA,
	.slave = 0,
	.cs = {.gpio = SPI1_CS, .delay = 0},
};

static void readRegister(uint8_t reg, uint8_t values[], uint8_t size)
{
	uint8_t tx_buffer[1];
	tx_buffer[0] = reg | 0x80;

	struct spi_buf tx_spi_bufs[] = {
		{.buf = tx_buffer, .len = sizeof(tx_buffer)}
	};
	struct spi_buf_set spi_tx_buf_set = {
		.buffers = tx_spi_bufs, 
		.count = 1
	};
	struct spi_buf rx_spi_bufs[] = {
		{.buf = values, .len = size}
	};
	struct spi_buf_set spi_rx_buf_set = {
		.buffers = rx_spi_bufs, 
		.count = 1
	};

	int err = spi_transceive(spi1_dev, &spi_cfg,
                     &spi_tx_buf_set, &spi_rx_buf_set);

	if(err)
	{
		printk("SPI transmission failed %d", err);
	}
}

static void readChipID(void) {
	uint8_t rx_buf_chipid[2]; // Response is in the second byte.
	readRegister(0x00, rx_buf_chipid, 2);
	printk("Bmp 390 Sensor Chip ID: %#x\n", rx_buf_chipid[1]);
}

int main(void)
{
	int ret;
	if (!gpio_is_ready_dt(&led)) {
		return 0;
	}
	if(!device_is_ready(spi1_dev)) {
		return 0;
	}
	ret = gpio_pin_configure_dt(&led, GPIO_OUTPUT_ACTIVE);
	if (ret < 0) {
		return 0;
	}

	printk("Setup completed!\n");

	while (1) {
		ret = gpio_pin_toggle_dt(&led);
		if (ret < 0) {
			return 0;
		}
		readChipID();
		k_msleep(SLEEP_TIME_MS);
	}
	return 0;
}
