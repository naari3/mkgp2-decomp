#ifndef GAME_OS_TIME_H
#define GAME_OS_TIME_H

typedef long long OSTime;

#ifdef __cplusplus
extern "C" {
#endif

extern OSTime OSGetTime(void);

#ifdef __cplusplus
}
#endif

#define OS_BUS_CLOCK (*(unsigned long *)0x800000F8)
#define OS_TIMER_CLOCK (OS_BUS_CLOCK / 4)
#define OSTicksToSeconds(ticks) ((ticks) / OS_TIMER_CLOCK)
#define OSTicksToMilliseconds(ticks) ((ticks) / (OS_TIMER_CLOCK / 1000))
#define OSTicksToMicroseconds(ticks) (((ticks) * 8) / (OS_TIMER_CLOCK / 125000))

#endif
