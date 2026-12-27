#ifndef GAME_OS_TIME_H
#define GAME_OS_TIME_H

/* The few OS time declarations game units need without dolphin/os.h, whose
 * dolphin/types.h can clash with MSL in units that use MSL headers. A unit that
 * already has dolphin/os.h takes them from there. */
#ifndef _DOLPHIN_OS_H_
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
#endif /* _DOLPHIN_OS_H_ */

#endif
