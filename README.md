# STM32F401xC Drivers
## Description
Bare-metal peripheral drivers for STM32F401xC microcontrollers written in C from scratch based on RM0368, without using HAL, LL, or SPL.
## Hardware & Toolchain
### Hardware
- STM32F401CCU6 Board (Black Pill)
- ST-Link V2 Debugger
### Software
- STM32CubeIDE
### Documentation
- RM0368 Reference manual for STM32F401xB/C and STM32F401xD/E advanced ARM-based 32-bit MCUs
- STM32F401xB STM32F401xC Datasheet
- STM32F401xC Schematics
- PM0214 Programming manual

## Features & Roadmap
- [x] Device header with peripheral base addresses and RCC clock control macros
- [x] Register maps for RCC, GPIO, EXTI, SYSCFG, and Cortex-M4 NVIC
- [x] GPIO driver (pin init, port reset, pin/port read, write, and toggle)
- [x] External interrupt (EXTI) and NVIC configuration, priority setup, and ISR handling
- [ ] Timer / SysTick driver (timebase and non-blocking delays)
- [ ] ADC driver (single-channel analog conversion)
- [ ] SPI driver
- [ ] I2C driver
- [ ] USART driver

## Project Structure
```text
stm32f401xc_drivers:
|   .gitignore
|   STM32F401CCUX_FLASH.ld
|
+---drivers
|   +---Inc
|   |       stm32f401xc.h
|   |       stm32f401xc_gpio_driver.h
|   |
|   \---Src
|           stm32f401xc_gpio_driver.c
|
+---Inc
+---Src
|       001_led_toglle.c
|       002_led_button.c
|       main.c
|       syscalls.c
|       sysmem.c
|
\---Startup
        startup_stm32f401ccux.s
```

## Key Design Notes
- Memory-mapped registers via pointers to structures with `volatile` fields
- Read-Modify-Write (&= ~, |=) for standard/shared registers and direct writes (=) for Write-1-to-Clear / set-clear registers (EXTI->PR, NVIC_ISERx/ICERx)
- Bit masking and explicit unsigned (uint32_t) shifts to prevent undefined behavior and adjacent bitfield corruption

## Quick Usage Example
### LED Toggle
```c
#include "stm32f401xc.h"

void delay(void)
{
	for(uint32_t i = 0; i < 500000; i++);
}

int main(void)
{
	GPIO_Handle_t GpioLed = {0};

	GpioLed.pGPIOx = GPIOC;
	GpioLed.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_13;
	GpioLed.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_OUT;
	GpioLed.GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_FAST;
	GpioLed.GPIO_PinConfig.GPIO_PinOPType = GPIO_OP_TYPE_PP; 	
	GpioLed.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_NO_PUPD;	

	GPIO_PeriClockControl(GPIOC, ENABLE);
	GPIO_Init(&GpioLed);

	while(1)
	{
		GPIO_ToggleOutputPin(GPIOC, GPIO_PIN_NO_13);
		delay();
	}

	return 0;
}
```
---
## How to Use
### A. Clone and open the whole project 
1. ` git clone https://github.com/olexik1/stm32f401xc_drivers.git`
2. In STM32CubeIDE, open File -> Import -> General -> Existing Projects into Workspace
3. Select the repository's root folder, build it, and flash it via ST-Link.

### B. Link the drivers as a library in your own CubeIDE project
1. Copy the folder containing the drivers (`drivers/Inc` and `drivers/Src`) to the root of the new STM32CubeIDE project.
2. Add headers to the Include Paths: Project Properties -> C/C++ General -> Paths and Symbols -> Includes -> GNU C -> Add... -> specify the path to `drivers/Inc` or click Workspace and select drivers/Inc from the project
3. Add the folder containing the .c files to the build: in the same window, go to Paths and Symbols -> Source Location -> Add Folder... -> select `drivers/Src`
4. In `main.c`, include `#include "stm32f401xc.h"`
