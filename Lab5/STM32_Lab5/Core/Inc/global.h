#ifndef INC_GLOBAL_H_
#define INC_GLOBAL_H_

#include <stdint.h>

#define MAX_BUFFER_SIZE     30

/* Ma lenh dau ra cua command_parser_fsm */
#define CMD_NONE            0
#define CMD_RST             1
#define CMD_OK              2

/* Trang thai cua command_parser_fsm */
#define PARSER_WAIT_START   0
#define PARSER_READ_CMD     1

/* Trang thai cua uart_communication_fsm */
#define UART_IDLE           0
#define UART_WAIT_OK        1

extern uint8_t temp;
extern uint8_t buffer[MAX_BUFFER_SIZE];
extern volatile uint8_t index_buffer;
extern volatile uint8_t buffer_flag;

extern uint8_t command_flag;
extern uint8_t command_data;

#endif /* INC_GLOBAL_H_ */
