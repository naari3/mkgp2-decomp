#include "game/types/va_list.h"
#include "game/Debug.h"

/* dolphin/os.h needs MSL's stdarg.h, not on the game units' include path */
extern "C" int OSDisableInterrupts(void);
extern "C" void OSRestoreInterrupts(int);
extern "C" int vsprintf(char *, const char *, va_list); /* MSL_C/printf.h needs MSL's ansi_files.h, not on the game units' include path */

#include "game/types/BackupData.h"


void OSPanic(const char *file, int line, const char *msg, ...) {
}

void OSReport(const char *msg, ...) {
}

void DebugPrintf(const char *fmt, ...) {
    char buf[1028];
    va_list args;
    int enabled;

    if (g_backupData.debugDisplay != 0) {
        enabled = OSDisableInterrupts();
        va_start(args, fmt);
        vsprintf(buf, fmt, args);
        va_end(args);
        OSRestoreInterrupts(enabled);
        OSReport(buf);
    }
}
