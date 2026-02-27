# SPI Communication using nrf52dk with BMP390 Sensor

This comprehensive solution is designed for the nrf52dk development board and demonstrates how to configure SPI on the Zephyr RTOS.

The goal is to perform a single registry read (Chip ID registry 0x00), expecting a value of 0x60 for the Bosch BMP 360.

I encountered difficulties getting the standard examples to function in my environment, which led me to document this solution for the benefit of others.

The key to success was adding a "spi-dev-a" node to the SPI bus in the overlay file for the board.

I discovered that, without this node, the chip select would not operate correctly, even when manually set low before transmission and high afterwards.

```json
&spi1 {
	compatible = "nordic,nrf-spim";
	status = "okay";
    pinctrl-0 = <&spi1_default>;
    pinctrl-1 = <&spi1_sleep>;
    pinctrl-names = "default", "sleep";
    cs-gpios = <&gpio0 11 GPIO_ACTIVE_LOW>;
    spi_node: spi-dev-a@0 {
		reg = <0>;
	};
};
```

Specifically it refers to the Nordic thread:

https://devzone.nordicsemi.com/f/nordic-q-a/127113/issues-with-spi-and-nrf52dk

## Required Hardware

- Nrf52Dk
- Bosch Bmp390 SPI sensor

## Connections

| BMP 390 Label | SPI               | Nrf52Dk Pin |
|---------------|-------------------|-------------|
| CS            | Chip Select       | PO.11       |
| SDA           | MOSI              | P0.30       |
| SDO           | MISO              | P0.29       |
| SCL           | Clock             | P0.31       |

![Setup](images/nrf52dk-bmp390.png)

## Build Configuration

![Setup](images/build-configuration.png)

## Expected Output

Once the solution is compiled and flashed onto target, you should expect the following output from the nrf serial terminal.

![Setup](images/expected-output.png)