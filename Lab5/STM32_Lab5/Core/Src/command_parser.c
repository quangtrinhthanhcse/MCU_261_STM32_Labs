#include "command_parser.h"
#include "global.h"
#include <string.h>

#define MAX_CMD_LEN 10

static uint8_t parser_state = PARSER_WAIT_START;
static char cmd_buf[MAX_CMD_LEN];
static uint8_t cmd_idx = 0;
static uint8_t read_index = 0;

/**
 * @brief Bo phan tich khung lenh !RST# va !OK# tu ring buffer UART.
 */
void command_parser_fsm(void)
{
	while (read_index != index_buffer){
		uint8_t ch = buffer[read_index++];
		if(read_index >= MAX_BUFFER_SIZE)
			read_index = 0;
		switch (parser_state){
		case PARSER_WAIT_START:
			if(ch == '!'){
				cmd_idx = 0;
				parser_state = PARSER_READ_CMD;
			}
			break;

		case PARSER_READ_CMD:
			if(ch == '!'){
				cmd_idx = 0;
			}
			else if (ch == '#'){
				cmd_buf[cmd_idx] = '\0';
				if(strcmp(cmd_buf, "RST") == 0){
					command_data = CMD_RST;
					command_flag = 1;
				}
				else if (strcmp(cmd_buf, "OK") == 0){
					command_data = CMD_OK;
					command_flag = 1;
				}
				parser_state = PARSER_WAIT_START;
			}
			else if (ch == '\b' || ch == 0x7F){
				if(cmd_idx > 0)
					cmd_idx--;
			}
			else{
				if(cmd_idx < MAX_CMD_LEN-1)
					cmd_buf[cmd_idx++] = (char)ch;
				else {
					parser_state = PARSER_WAIT_START;
				}
			}
			break;
		default:
			parser_state = PARSER_WAIT_START;
			break;
		}
	}

}
