#pragma once

#include <stdint.h>
#include <stdbool.h>
#include "stm32f4xx_hal.h"

#define RX_BUF_SIZE 512U


void uart_ring_init(UART_HandleTypeDef *huart);
bool uart_ring_read(uint8_t *out_byte);
void uart_ring_write(const uint8_t *data, uint16_t len);


