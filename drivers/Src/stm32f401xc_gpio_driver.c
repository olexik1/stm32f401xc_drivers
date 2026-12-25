#include "stm32f401xc_gpio_driver.h"


/*
	Peripheral Clock setup
*/

/***********************************************************************************************************
 * @fn							- GPIO_PeriClockControl
 *
 * @brief						- This function enables or disables peripheral clock for the given GPIO port
 *
 * @param[in]					- Base address of the GPIO peripheral
 * @param[in]					- ENABLE or DISABLE macros
 *
 * @return						- none
 *
 * @Note						- none
 */

void GPIO_PeriClockControl(GPIO_RegDef_t *pGPIOx, uint8_t EnorDi)
{
	if(EnorDi == ENABLE)
	{
		if(pGPIOx == GPIOA)
		{
			GPIOA_PCLK_EN();
		}
		else if(pGPIOx == GPIOB)
		{
			GPIOB_PCLK_EN();
		}
		else if(pGPIOx == GPIOC)
		{
			GPIOC_PCLK_EN();
		}
		else if(pGPIOx == GPIOD)
		{
			GPIOD_PCLK_EN();
		}
		else if(pGPIOx == GPIOE)
		{
			GPIOE_PCLK_EN();
		}
		else if(pGPIOx == GPIOH)
		{
			GPIOH_PCLK_EN();
		}
	}
	else
	{
		if(pGPIOx == GPIOA)
		{
			GPIOA_PCLK_DI();
		}
		else if(pGPIOx == GPIOB)
		{
			GPIOB_PCLK_DI();
		}
		else if(pGPIOx == GPIOC)
		{
			GPIOC_PCLK_DI();
		}
		else if(pGPIOx == GPIOD)
		{
			GPIOD_PCLK_DI();
		}
		else if(pGPIOx == GPIOE)
		{
			GPIOE_PCLK_DI();
		}
		else if(pGPIOx == GPIOH)
		{
			GPIOH_PCLK_DI();
		}
	}
}

/*
	Init and De-init
*/

/***********************************************************************************************************
 * @fn							- GPIO_Init
 *
 * @brief						- This function initiates the GPIO pin
 *
 * @param[in]					- GPIO pin handler
 *
 * @return						- none
 *
 * @Note						- none
 */

void GPIO_Init(GPIO_Handle_t *pGPIO_Handle)
{
	uint32_t temp = 0; // Temporary register

	// 1) Configure the mode of the GPIO pin

	if(pGPIO_Handle->GPIO_PinConfig.GPIO_PinMode <= GPIO_MODE_ANALOG)
	{
		// The non interrupt mode
		temp = (pGPIO_Handle->GPIO_PinConfig.GPIO_PinMode << (2 * pGPIO_Handle->GPIO_PinConfig.GPIO_PinNumber));
		pGPIO_Handle->pGPIOx->MODER &= ~(0x3U << (2 * pGPIO_Handle->GPIO_PinConfig.GPIO_PinNumber)); // clearing
		pGPIO_Handle->pGPIOx->MODER |= temp; // setting
	}
	else
	{
		if(pGPIO_Handle->GPIO_PinConfig.GPIO_PinMode == GPIO_MODE_IT_FT)
		{
			// 1) Configure the FTSR
			EXTI->FTSR |= (0x1U << pGPIO_Handle->GPIO_PinConfig.GPIO_PinNumber);

			// Clear the corresponding RSTR bit
			EXTI->RTSR &= ~(0x1U << pGPIO_Handle->GPIO_PinConfig.GPIO_PinNumber);
		}
		else if(pGPIO_Handle->GPIO_PinConfig.GPIO_PinMode == GPIO_MODE_IT_RT)
		{
			// 1) Configure the RTSR
			EXTI->RTSR |= (0x1U << pGPIO_Handle->GPIO_PinConfig.GPIO_PinNumber);

			// Clear the corresponding FSTR bit
			EXTI->FTSR &= ~(0x1U << pGPIO_Handle->GPIO_PinConfig.GPIO_PinNumber);
		}
		else if(pGPIO_Handle->GPIO_PinConfig.GPIO_PinMode == GPIO_MODE_IT_RFT)
		{
			// 1) Configure both RTSR and FTSR
			EXTI->RTSR |= (0x1U << pGPIO_Handle->GPIO_PinConfig.GPIO_PinNumber);
			EXTI->FTSR |= (0x1U << pGPIO_Handle->GPIO_PinConfig.GPIO_PinNumber);
		}

		// 2) Configure the GPIO port select in SYSCFG_EXTICR
		uint8_t exticr_idx = pGPIO_Handle->GPIO_PinConfig.GPIO_PinNumber / 4;
		uint8_t exticr_sect = pGPIO_Handle->GPIO_PinConfig.GPIO_PinNumber % 4;
		uint8_t portcode = GPIO_BASEADDR_TO_CODE(pGPIO_Handle->pGPIOx);

		SYSCFG_PCLK_EN();
		SYSCFG->EXTICR[exticr_idx] = (portcode << (exticr_sect * 4));

		// 3) Enable the EXTI delivery using IMR
		EXTI->IMR |= (0x1U << pGPIO_Handle->GPIO_PinConfig.GPIO_PinNumber);
	}

	temp = 0;

	// 2) Configure the speed
	temp = (pGPIO_Handle->GPIO_PinConfig.GPIO_PinSpeed << (2 * pGPIO_Handle->GPIO_PinConfig.GPIO_PinNumber));
	pGPIO_Handle->pGPIOx->OSPEEDER &= ~(0x3U << (2 * pGPIO_Handle->GPIO_PinConfig.GPIO_PinNumber)); // clearing
	pGPIO_Handle->pGPIOx->OSPEEDER |= temp;

	temp = 0;

	// 3) Configure the PUPD settings
	temp = (pGPIO_Handle->GPIO_PinConfig.GPIO_PinPuPdControl << (2 * pGPIO_Handle->GPIO_PinConfig.GPIO_PinNumber));
	pGPIO_Handle->pGPIOx->PUPDR &= ~(0x3U << (2 * pGPIO_Handle->GPIO_PinConfig.GPIO_PinNumber)); // clearing
	pGPIO_Handle->pGPIOx->PUPDR |= temp;

	temp = 0;

	// 4) Configure the OPTYPE
	temp = (pGPIO_Handle->GPIO_PinConfig.GPIO_PinOPType << pGPIO_Handle->GPIO_PinConfig.GPIO_PinNumber);
	pGPIO_Handle->pGPIOx->OTYPER &= ~(0x1U << pGPIO_Handle->GPIO_PinConfig.GPIO_PinNumber); // clearing
	pGPIO_Handle->pGPIOx->OTYPER |= temp;

	temp = 0;

	// 5) Configure the alternate functionality
	if(pGPIO_Handle->GPIO_PinConfig.GPIO_PinMode == GPIO_MODE_ALTFN)
	{
		// Configure the alternate functionality registers
		uint8_t registerIndex, shift;

		registerIndex = pGPIO_Handle->GPIO_PinConfig.GPIO_PinNumber / 8;
		shift = pGPIO_Handle->GPIO_PinConfig.GPIO_PinNumber % 8;
		pGPIO_Handle->pGPIOx->AFR[registerIndex] &= ~(0xFU << (4 * shift));
		pGPIO_Handle->pGPIOx->AFR[registerIndex] |= (pGPIO_Handle->GPIO_PinConfig.GPIO_PinAltFunMode << (4 * shift));
	}
}

/***********************************************************************************************************
 * @fn							- GPIO_DeInit
 *
 * @brief						- This function disables the GPIO pin
 *
 * @param[in]					- Base address of the GPIO peripheral
 *
 * @return						- none
 *
 * @Note						- none
 */

void GPIO_DeInit(GPIO_RegDef_t *pGPIOx)
{
	if(pGPIOx == GPIOA)
	{
		GPIOA_REG_RESET();
	}
	else if(pGPIOx == GPIOB)
	{
		GPIOB_REG_RESET();
	}
	else if(pGPIOx == GPIOC)
	{
		GPIOC_REG_RESET();
	}
	else if(pGPIOx == GPIOD)
	{
		GPIOD_REG_RESET();
	}
	else if(pGPIOx == GPIOE)
	{
		GPIOE_REG_RESET();
	}
	else if(pGPIOx == GPIOH)
	{
		GPIOH_REG_RESET();
	}
}

/*
	Data read and write
*/

/***********************************************************************************************************
 * @fn							- GPIO_ReadFromInputPin
 *
 * @brief						- This function reads the value from the input pin
 *
 * @param[in]					- Base address of the GPIO peripheral
 * @param[in]					- Pin number to read from
 *
 * @return						- 0 or 1
 *
 * @Note						- none
 */

uint8_t GPIO_ReadFromInputPin(GPIO_RegDef_t *pGPIOx, uint8_t PinNumber)
{
	uint8_t value;
	value = (uint8_t)((pGPIOx->IDR >> PinNumber) & 0x00000001);
	return value;
}

/***********************************************************************************************************
 * @fn							- GPIO_ReadFromInputPort
 *
 * @brief						- This function reads the value from the input port
 *
 * @param[in]					- Base address of the GPIO peripheral
 *
 * @return						- From 0 to 65535
 *
 * @Note						- none
 */

uint16_t GPIO_ReadFromInputPort(GPIO_RegDef_t *pGPIOx)
{
	uint16_t value;
	value = pGPIOx->IDR;
	return value;
}

/***********************************************************************************************************
 * @fn							- GPIO_WriteToOutputPin
 *
 * @brief						- This function writes the value to the output pin
 *
 * @param[in]					- Base address of the GPIO peripheral
 * @param[in]					- Pin number to write the data to
 * @param[in]					- Value to write to the pin
 *
 * @return						- none
 *
 * @Note						- none
 */

void GPIO_WriteToOutputPin(GPIO_RegDef_t *pGPIOx, uint8_t PinNumber, uint8_t Value)
{
	if(Value == GPIO_PIN_SET)
	{
		pGPIOx->ODR |= ( 1 << PinNumber );
	}
	else
	{
		pGPIOx->ODR &= ~( 1 << PinNumber );
	}
}

/***********************************************************************************************************
 * @fn							- GPIO_WriteToOutputPort
 *
 * @brief						- This function writes the value to the output port
 *
 * @param[in]					- Base address of the GPIO peripheral
 * @param[in]					- Value to write to the port
 *
 * @return						- none
 *
 * @Note						- none
 */

void GPIO_WriteToOutputPort(GPIO_RegDef_t *pGPIOx, uint16_t Value)
{
	pGPIOx->ODR = Value;
}

/***********************************************************************************************************
 * @fn							- GPIO_ToggleOutputPin
 *
 * @brief						- This function toggles the GPIO pin
 *
 * @param[in]					- Base address of the GPIO peripheral
 * @param[in]					- Pin number to toggle
 *
 * @return						- none
 *
 * @Note						- none
 */

void GPIO_ToggleOutputPin(GPIO_RegDef_t *pGPIOx, uint8_t PinNumber)
{
	pGPIOx->ODR ^= ( 1 << PinNumber );
}

/*
	IRQ configuration and IRS handling
*/

void GPIO_IRQConfig(uint8_t IRQNumber, uint8_t IRQPriority, uint8_t EnorDi)
{

}

void GPIO_IRQHandling(uint8_t PinNumber)
{

}

