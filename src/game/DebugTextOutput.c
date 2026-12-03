#include "game/types/reg_args.h"
#include "game/types/va_list.h"

extern unsigned char IsDisplayModeEnabled(REG_ARGS1(int mode));
extern int OSDisableInterrupts(void);
extern void OSRestoreInterrupts(int);
extern int vsprintf(char *, const char *, va_list);
extern void OSReport(const char *msg, ...);

#include "game/types/BackupData.h"
extern BackupData g_backupData;
extern char DebugTextOutput_bss_805960F0[0x2010];
extern const char lbl_806D22D8[3];

void DebugTextOutput(int channel, const char *fmt, ...) {
    va_list args;
    int enabled;

    if (IsDisplayModeEnabled(REG_ARGS1(channel)) && g_backupData.debugDisplay != 0) {
        enabled = OSDisableInterrupts();
        va_start(args, fmt);
        vsprintf(DebugTextOutput_bss_805960F0, fmt, args);
        va_end(args);
        OSRestoreInterrupts(enabled);
        OSReport(lbl_806D22D8, DebugTextOutput_bss_805960F0);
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
