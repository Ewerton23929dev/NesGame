#ifndef N64_TIMER_API_H
#define N64_TIMER_API_H
#include <stdbool.h>
#include <stdint.h>

void N64_RegistreTimerSystem();

volatile bool N64_GetTickPeding();
void N64_ResetTickPeding();
volatile uint32_t N64_GetFrame();

#endif