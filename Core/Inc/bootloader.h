#pragma once
#include <stdint.h>


#define APP_START_ADDR 0x08010000U
void bootloader_loop(void);


void jump_to_app(uint32_t app_addr);
