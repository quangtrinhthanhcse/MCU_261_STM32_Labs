#include "uart_communication.h"
#include "global.h"
#include "software_timer.h"
#include "main.h"
#include <stdio.h>
#include <string.h>

extern ADC_HandleTypeDef hadc1;
extern UART_HandleTypeDef huart2;

static uint8_t uart_state = UART_IDLE;
static uint32_t saved_adc = 0;
static char tx_packet[24] = {0};

/**
 * @brief May trang thai giao tiep UART: nhan !RST#, gui !ADC=xxxx#,
 *        cho !OK# trong 3s va gui lai goi cu neu qua han.
 */
void uart_communication_fsm(void)
{
    switch (uart_state)
    {
        case UART_IDLE:
            if (command_flag == 1)
            {
                command_flag = 0;
                if (command_data == CMD_RST)
                {
                    saved_adc = HAL_ADC_GetValue(&hadc1);
                    int len = sprintf(tx_packet, "\r\n!ADC=%lu#\r\n", saved_adc);
                    HAL_UART_Transmit(&huart2, (uint8_t *)tx_packet, (uint16_t)len, 1000);
                    setTimer(TIMER_UART_ACK, 3000);
                    uart_state = UART_WAIT_OK;
                }
            }
            break;

        case UART_WAIT_OK:
            if (command_flag == 1)
            {
                command_flag = 0;
                if (command_data == CMD_OK)
                {
                    clearTimer(TIMER_UART_ACK);
                    uart_state = UART_IDLE;
                }
            }
            else if (isTimerExpired(TIMER_UART_ACK))
            {
                /* Het 3s chua nhan !OK# -> gui lai dung gia tri ADC cu */
                HAL_UART_Transmit(&huart2, (uint8_t *)tx_packet, (uint16_t)strlen(tx_packet), 1000);
                setTimer(TIMER_UART_ACK, 3000);
            }
            break;

        default:
            uart_state = UART_IDLE;
            break;
    }
}
