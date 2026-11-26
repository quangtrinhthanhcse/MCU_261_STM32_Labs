#ifndef INC_SOFTWARE_TIMER_H_
#define INC_SOFTWARE_TIMER_H_

#define TIMER_TICK_MS   10
#define NUM_TIMERS      2

#define TIMER_LED       0
#define TIMER_UART_ACK  1

void setTimer(int index, int duration_ms);
void clearTimer(int index);
int isTimerExpired(int index);
void timerRun(void);

#endif /* INC_SOFTWARE_TIMER_H_ */
