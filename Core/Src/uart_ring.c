/*
 * uart_ring.c
 *
 *  Created on: Nov 28, 2026
 *      Author: sepehr
 */

#include "uart_ring.h"
#include "stm32f4xx_hal.h"
#include <stddef.h>



static uint8_t rx_buff[512];
static UART_HandleTypeDef *s_huart;
static size_t tail_index= 0;


void uart_ring_init(UART_HandleTypeDef *huart){

	s_huart = huart;
	tail_index = 0;
	HAL_UART_Receive_DMA(s_huart, rx_buff, RX_BUF_SIZE);


}






bool uart_ring_read(uint8_t *out_byte){

	uint16_t head = RX_BUF_SIZE - __HAL_DMA_GET_COUNTER(s_huart->hdmarx);

	if (head >= RX_BUF_SIZE){
		head = 0;
	}

	if (head==tail_index){

		return false;

	}

	else{

		*out_byte = rx_buff[tail_index];
		tail_index++;
		if (tail_index >= RX_BUF_SIZE){
				tail_index = 0;
			}
		return true;
	}

}






void uart_ring_write(const uint8_t *data, uint16_t len)
{
    if (s_huart == NULL) {
        return;
    }

    HAL_UART_Transmit(s_huart, (uint8_t *)data, len, 100);
}
