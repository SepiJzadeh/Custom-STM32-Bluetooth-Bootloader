/*
 * bootloader.c
 *
 *  Created on: Nov 28, 2026
 *      Author: sepehr
 */

#include "bootloader.h"
#include "stm32f4xx_hal.h"
#include "uart_ring.h"
#include "usart.h"


void jump_to_app(uint32_t app_addr){

	uint32_t app_msp = *(volatile uint32_t *) app_addr;
	if (app_msp < 0x20000000U || app_msp > 0x20030000U){				//checks to see if the value is within the acceptable range



	return;


	}


	uint32_t app_reset_addr = *(volatile uint32_t *)(app_addr + 4U);

	__disable_irq();					//silence interrupts

	SysTick->CTRL = 0;			//zeros out the registers for when the new app starts
	SysTick->LOAD = 0;
	SysTick->VAL  = 0;

	HAL_RCC_DeInit();
	HAL_DeInit();


	typedef void (*pFunction)(void);
	static pFunction app_entry;

	app_entry = (pFunction)app_reset_addr;

	SCB->VTOR = app_addr;
	__set_MSP(app_msp);

	__enable_irq();
	app_entry();



}


uint8_t byte;

void bootloader_loop(void){

	uart_ring_init(&huart3);

	while(1){

		if(uart_ring_read(&byte)){

			uart_ring_write(&byte, 1);
			HAL_GPIO_TogglePin(GPIOB, GPIO_PIN_0);

		}



	}




}
