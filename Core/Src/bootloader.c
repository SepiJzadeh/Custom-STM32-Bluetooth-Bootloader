/*
 * bootloader.c
 *
 *  Created on: Nov 28, 2026
 *      Author: sepehr
 */

#include "bootloader.h"
#include "stm32f4xx_hal.h"



void jump_to_app(uint32_t app_addr){

	uint32_t app_msp = *(volatile uint32_t *) app_addr;
	if (app_msp < 0x20000000U || app_msp > 0x20030000U){				//checks to see if the value is within the acceptable range



	return;


	}


	uint32_t app_reset_addr = *(volatile uint32_t *)(app_addr + 4U);




}
