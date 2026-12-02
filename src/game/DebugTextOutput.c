#include "game/types/reg_args.h"
#ifdef __MWERKS__
typedef struct __va_list_struct {
    char gpr;
    char fpr;
    char reserved[2];
    char *input_arg_area;
    char *reg_save_area;
} __va_list[1];
typedef __va_list va_list;

#define va_start(ap, fmt) ((void)fmt, __builtin_va_info(&ap))
#define va_end(ap)        ((void)0)
#else
#include <stdarg.h>
#endif

extern unsigned char IsDisplayModeEnabled(REG_ARGS1(int mode));
extern int OSDisableInterrupts(void);
extern void OSRestoreInterrupts(int);
extern int vsprintf(char *, const char *, va_list);
extern void OSReport(const char *msg, ...);

#include "game/types/BackupData.h"
extern BackupData lbl_80598A60;
extern char DebugTextOutput_bss_805960F0[0x2010];
extern const char lbl_806D22D8[3];

void DebugTextOutput(int channel, const char *fmt, ...) {
    va_list args;
    int enabled;

    if (IsDisplayModeEnabled(REG_ARGS1(channel)) && lbl_80598A60.debugDisplay != 0) {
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

    if (IsDisplayModeEnabled(REG_ARGS1(layer)) && lbl_80598A60.debugDisplay != 0) {
        enabled = OSDisableInterrupts();
        va_start(args, fmt);
        vsprintf(DebugTextOutput_bss_805960F0, fmt, args);
        va_end(args);
        OSRestoreInterrupts(enabled);
    }
}
