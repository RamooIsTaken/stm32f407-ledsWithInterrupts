/*
 * butonDriver.c
 *
 *  Created on: Dec 17, 2025
 *      Author: remzi
 */


#include "stm32f4xx_hal.h"

void butonInit(){
	__HAL_RCC_GPIOA_CLK_ENABLE();

	__HAL_RCC_GPIOD_CLK_ENABLE();

	GPIOA->MODER &= ~(3<<(0*2));
	GPIOA->PUPDR &= ~(3 << (0 * 2));
	GPIOA->PUPDR |=  (2 << (0 * 2));

	GPIOD->MODER &= ~((3 << (12 * 2)) |(3 << (13 * 2)) |(3 << (14 * 2)) |(3 << (15 * 2)));
	GPIOD->MODER |= ((1 << (12 * 2)) |(1 << (13 * 2)) |(1 << (14 * 2)) |(1 << (15 * 2)));
	GPIOD->BSRR = (1 << 12) | (1 << 13) | (1 << (14 )) | (1 << (15));

	GPIOD->ODR ^= (GPIO_PIN_12 | GPIO_PIN_13 | GPIO_PIN_14 | GPIO_PIN_15);

}


void butonIntInit(){

	__HAL_RCC_SYSCFG_CLK_ENABLE();
	SYSCFG->EXTICR[0] &= ~SYSCFG_EXTICR1_EXTI0;
	SYSCFG->EXTICR[0] |= SYSCFG_EXTICR1_EXTI0_PA;

	EXTI->IMR |= (1<<0);  //EXTI_IMR_IM0

	EXTI->RTSR |= EXTI_RTSR_TR0;
	//EXTI->FTSR |= EXTI_FTSR_TR0;

	NVIC_SetPriority(EXTI0_IRQn,1);
	NVIC_EnableIRQ(EXTI0_IRQn);


}


int getButonState(){
	if (GPIOA->IDR & (1<<0)){
		return 1;
	}else{
		return 0;
	}
}



void EXTI0_IRQHandler(){




	static int control = 0;



	if (EXTI->PR & EXTI_PR_PR0){

		switch ((control % 5)) {
			case 0:
				GPIOD->ODR ^= (GPIO_PIN_12 | GPIO_PIN_13 | GPIO_PIN_14 | GPIO_PIN_15);

				break;
			case 1:
				GPIOD->ODR ^= (GPIO_PIN_12);
				break;
			case 2:
				GPIOD->ODR ^= (GPIO_PIN_13);
				break;
			case 3:
				GPIOD->ODR ^= (GPIO_PIN_14);
				break;
			case 4:
				GPIOD->ODR ^= (GPIO_PIN_15);
				break;
			default:
				break;
		}




		EXTI->PR |= EXTI_PR_PR0;
		control++;

	}
}


