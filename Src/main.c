#include "stm32f401xc.h"


int main(void)
{
	return 0;
}

void EXTI0_IRQHandler(void)
{
	// Handle the interrupt
	GPIO_IRQHandling(0);
}
