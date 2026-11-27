#include "global.h"

uint8_t temp = 0;
uint8_t buffer[MAX_BUFFER_SIZE] = {0};
volatile uint8_t index_buffer = 0;
volatile uint8_t buffer_flag = 0;
uint8_t command_flag = 0;
uint8_t command_data = CMD_NONE;
