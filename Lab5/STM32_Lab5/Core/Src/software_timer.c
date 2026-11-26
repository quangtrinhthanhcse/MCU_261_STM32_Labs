#include "software_timer.h"

static int timer_counter[NUM_TIMERS] = {0};
static int timer_flag[NUM_TIMERS] = {0};

/**
 * @brief Dat thoi gian dem nguoc (ms) cho kenh timer phan mem.
 */
void setTimer(int index, int duration_ms)
{
    if (index < 0 || index >= NUM_TIMERS) return;
    timer_counter[index] = duration_ms / TIMER_TICK_MS;
    timer_flag[index] = 0;
}

/**
 * @brief Dung va xoa co cua kenh timer khi khong can cho nua.
 */
void clearTimer(int index)
{
    if (index < 0 || index >= NUM_TIMERS) return;
    timer_counter[index] = 0;
    timer_flag[index] = 0;
}

/**
 * @brief Kiem tra kenh timer da het han hay chua.
 */
int isTimerExpired(int index)
{
    if (index < 0 || index >= NUM_TIMERS) return 0;
    return timer_flag[index];
}

/**
 * @brief Cap nhat tat ca cac kenh timer, goi moi 10ms trong ngat TIM2.
 */
void timerRun(void)
{
    for (int i = 0; i < NUM_TIMERS; i++)
    {
        if (timer_counter[i] > 0)
        {
            timer_counter[i]--;
            if (timer_counter[i] <= 0)
            {
                timer_flag[i] = 1;
            }
        }
    }
}
