STM32F4xx Device Drivers (Bare-Metal)

This repository contains bare-metal device drivers developed for
STM32F4xx microcontrollers, written in C with a focus on clarity,
modularity, and reusability.

Repository Structure

. ├── inc/ │ ├── stm32f4xx.h │ ├── stm32f4xx_gpio_driver.h │ ├──
stm32f4xx_usart_driver.h │ ├── stm32f4xx_i2c_driver.h │ ├──
stm32f4xx_spi_driver.h │ ├── stm32f4xx_rcc_driver.h │ ├── src/ │ ├──
stm32f4xx_gpio_driver.c │ ├── stm32f4xx_usart_driver.c │ ├──
stm32f4xx_i2c_driver.c │ ├── stm32f4xx_spi_driver.c │ ├──
stm32f4xx_rcc_driver.c

Features

-   Bare-metal implementation (No HAL / No CubeMX)
-   Modular driver design
-   Register-level programming
-   Clean API abstraction
-   Easy to integrate into custom projects

Drivers Implemented

GPIO, USART, SPI, I2C, RCC

Getting Started

1.  Clone the repository
2.  Include inc/ in your project
3.  Add required .c files from src/

Example (GPIO)

GPIO_Handle_t GpioLed; /* Configure and toggle LED */

Author

M M Shanmukh
