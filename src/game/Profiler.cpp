/* Debug text output, 0x8002FD4C..0x8002FFB8: the two printf-style entries,
 * the counters set at boot, and a global object whose class has a
 * destructor: the file's static initializer registers it for destruction at
 * exit and the (inline) destructor follows it. Nothing else refers to the
 * object.
 * One unit: its .bss holds the destructor record, g_profilerBuf and the
 * format buffer in that order, which two units linked one after the other
 * cannot give (the format buffer's functions come first in .text). */
#include "game/types/reg_args.h"
#include "game/types/va_list.h"
#include "game/types/BackupData.h"

extern "C" {
extern unsigned char IsDisplayModeEnabled(REG_ARGS1(int mode));
extern int OSDisableInterrupts(void);
extern void OSRestoreInterrupts(int);
extern int vsprintf(char *, const char *, va_list);
extern void OSReport(const char *msg, ...);

extern BackupData g_backupData;
extern char DebugTextOutput_bss_805960F0[0x2010];
extern unsigned char g_profilerBuf[0x2004];
extern unsigned short Profiler_bss_806D0FB8[4];
/* Eight bytes; only the first word is ever written. */
unsigned int DeadCounter_Set_ced48_data_806CED48[2] = { 7, 0 };

#pragma exceptions on
void DebugTextOutput(int channel, const char *fmt, ...) {
    va_list args;
    int enabled;

    if (IsDisplayModeEnabled(REG_ARGS1(channel)) && g_backupData.debugDisplay != 0) {
        enabled = OSDisableInterrupts();
        va_start(args, fmt);
        vsprintf(DebugTextOutput_bss_805960F0, fmt, args);
        va_end(args);
        OSRestoreInterrupts(enabled);
        OSReport("%s", DebugTextOutput_bss_805960F0);
    }
}

void OverlayText(int layer, int x, int y, const char *fmt, ...) {
    va_list args;
    int enabled;

    if (IsDisplayModeEnabled(REG_ARGS1(layer)) && g_backupData.debugDisplay != 0) {
        enabled = OSDisableInterrupts();
        va_start(args, fmt);
        vsprintf(DebugTextOutput_bss_805960F0, fmt, args);
        va_end(args);
        OSRestoreInterrupts(enabled);
    }
}
#pragma exceptions off

void DeadCounter_Set_ced48(unsigned int v) {
    DeadCounter_Set_ced48_data_806CED48[0] = v;
}

void Profiler_ResetWriteIndex(void) {
    g_profilerBuf[0] = 0;
}

void DeadCounter_SetIfPositive(int v) {
    if (v <= 0) return;
    Profiler_bss_806D0FB8[0] = (unsigned short)v;
}

void DeadCounters_PostBootReset(void) {
    Profiler_bss_806D0FB8[0] = 0x10;
    g_profilerBuf[0] = 0;
}
}

/* The four functions above have no exception table entry; the initializer
 * and the destructor have one. */
#pragma exceptions on
/* ASSUMED: two words. The object takes eight bytes of .sbss (the counter
 * behind it is not 8-aligned by itself); nothing reads them. */
struct CleanupObject {
    int words[2];
    ~CleanupObject() {}
};

CleanupObject Cleanup_DtorMinimal_bss_806D0FB0;

/* Defined behind the object: that is their place in .bss and .sbss. */
unsigned char g_profilerBuf[0x2004];
char DebugTextOutput_bss_805960F0[0x2010];
unsigned short Profiler_bss_806D0FB8[4];
