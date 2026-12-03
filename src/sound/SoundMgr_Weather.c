/*
 * 0x8016C444..0x8016C730: weather / ambience channel toggles forwarded to
 * WeatherSystem_Command, and the weather system destructor.
 *
 * Names from the callers: StartRace when Lakitu's countdown releases the
 * karts, OnLap / OnFinalLap at a lap change, OnFinish(first place) at the
 * goal, SetReverseWarning from Lakitu's reverse-driving flag (SE 0x47).
 * Commands 6, 7 and 8 (item states and SE 0xBF) are not understood yet.
 */

#include "game/types/WeatherSystem.h"

extern WeatherSystem *g_weatherSystem;
extern void WeatherSystem_Command(WeatherSystem *, int, int);
extern void ClSound_Stop(int);
extern unsigned char clStream_IsPlaying(int);
extern void clStream_stop(int);
extern void ClSound_FadeOutGroup(int, int);
extern void MemoryManager_TimedFree(void *);


void fn_8016C444(unsigned char on) {
    if (g_weatherSystem) {
        WeatherSystem_Command(g_weatherSystem, 8, on != 0);
    }
}

void fn_8016C488(unsigned char on) {
    if (g_weatherSystem) {
        WeatherSystem_Command(g_weatherSystem, 7, on != 0);
    }
}

void fn_8016C4CC(unsigned char on) {
    if (g_weatherSystem) {
        WeatherSystem_Command(g_weatherSystem, 6, on != 0);
    }
}

void WeatherSystem_SetReverseWarning(unsigned char on) {
    if (g_weatherSystem) {
        WeatherSystem_Command(g_weatherSystem, 5, on != 0);
    }
}

void WeatherSystem_OnFinish(unsigned char on) {
    if (g_weatherSystem) {
        WeatherSystem_Command(g_weatherSystem, 4, on != 0);
    }
}

void WeatherSystem_OnFinalLap(void) {
    if (g_weatherSystem) {
        WeatherSystem_Command(g_weatherSystem, 3, 0);
    }
}

void WeatherSystem_OnLap(void) {
    if (g_weatherSystem) {
        WeatherSystem_Command(g_weatherSystem, 2, 0);
    }
}

void WeatherSystem_StartRace(void) {
    if (g_weatherSystem) {
        WeatherSystem_Command(g_weatherSystem, 0, 0);
    }
}

WeatherSystem *WeatherSystem_Dtor(WeatherSystem *self, short flag) {
    if (self) {
        ClSound_Stop(0x40000050);
        ClSound_Stop(0x40000051);
        if (self->bgm) {
            if (clStream_IsPlaying(self->bgm[0])) {
                clStream_stop(self->bgm[0]);
            }
            if (clStream_IsPlaying(self->bgm[1])) {
                clStream_stop(self->bgm[1]);
            }
        }
        self->bgm = 0;
        ClSound_FadeOutGroup(2, 5);
        ClSound_FadeOutGroup(3, 5);
        ClSound_FadeOutGroup(4, 5);
        ClSound_FadeOutGroup(5, 5);
        ClSound_FadeOutGroup(6, 5);
        ClSound_FadeOutGroup(7, 5);
        if (flag > 0) {
            MemoryManager_TimedFree(self);
        }
    }
    return self;
}

