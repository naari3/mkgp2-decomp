/* Debug text output, 0x8002FD4C..0x8002FFB8: the two printf-style entries,
 * the counters set at boot, and a global object whose class has a
 * destructor: the file's static initializer registers it for destruction at
 * exit and the (inline) destructor follows it. Nothing else refers to the
 * object.
 * One unit: its .bss holds the destructor record, g_profilerBuf and the
 * format buffer in that order, which two units linked one after the other
 * cannot give (the format buffer's functions come first in .text). */
#include "game/Profiler.h"
extern "C" unsigned char IsDisplayModeEnabled(int mode); /* Scene3D.cpp */
#include "game/types/va_list.h"
#include "game/types/BackupData.h"

extern "C" {
/* Not from dolphin/os.h or MSL_C/printf.h: with dolphin/os.h this unit
 * declares __va_list twice (game/types/va_list.h), and printf.h needs MSL's
 * ansi_files.h, not on the game units' include path. */
extern int OSDisableInterrupts(void);
extern void OSRestoreInterrupts(int);
extern int vsprintf(char *, const char *, va_list);
#include "game/Debug.h"

extern char g_debugTextBuffer[0x2010];
extern unsigned char g_profilerBuf[0x2004];
extern unsigned short sDeadCounterB[4];
/* Eight bytes; only the first word is ever written. */
unsigned int g_overlayTextColor[2] = { 7, 0 };
}

/* The four small functions below have no exception table entry; the
 * initializer and the destructor have one. */
/* ASSUMED: two words. The object takes eight bytes of .sbss (the counter
 * behind it is not 8-aligned by itself); nothing reads them. */
struct CleanupObject {
    int words[2];
    ~CleanupObject() {}
};

CleanupObject sProfilerCleanup;

/* Defined behind the object: that is their place in .bss and .sbss. */
unsigned char g_profilerBuf[0x2004];
char g_debugTextBuffer[0x2010];
unsigned short sDeadCounterB[4];

void DeadCounters_PostBootReset(void) {
    sDeadCounterB[0] = 0x10;
    g_profilerBuf[0] = 0;
}

void DeadCounter_SetIfPositive(int v) {
    if (v <= 0) return;
    sDeadCounterB[0] = (unsigned short)v;
}

void Profiler_ResetWriteIndex(void) {
    g_profilerBuf[0] = 0;
}

/* The colour of the next OverlayText line (the sound queue view sets 4, 7
 * or 0); nothing reads it back in this build. */
void OverlayText_SetColor(unsigned int color) {
    g_overlayTextColor[0] = color;
}

void OverlayText(int layer, int x, int y, const char *fmt, ...) {
    va_list args;
    int enabled;

    if (IsDisplayModeEnabled(layer) && g_backupData.options.debugDisplay != 0) {
        enabled = OSDisableInterrupts();
        va_start(args, fmt);
        vsprintf(g_debugTextBuffer, fmt, args);
        va_end(args);
        OSRestoreInterrupts(enabled);
    }
}

/* DebugPrintf for one display channel: only while that channel's display
 * mode and the debug display option are on (formats into g_debugTextBuffer). */
void DebugTextOutput(int channel, const char *fmt, ...) {
    va_list args;
    int enabled;

    if (IsDisplayModeEnabled(channel) && g_backupData.options.debugDisplay != 0) {
        enabled = OSDisableInterrupts();
        va_start(args, fmt);
        vsprintf(g_debugTextBuffer, fmt, args);
        va_end(args);
        OSRestoreInterrupts(enabled);
        OSReport("%s", g_debugTextBuffer);
    }
}
