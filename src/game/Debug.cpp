/* Debug output: DebugPrintf formats and reports a line while the backup
 * option debugDisplay is on; the game's own OSReport and OSPanic are empty
 * in this build. */
#include "game/types/va_list.h"
#include "game/Debug.h"

/* dolphin/os.h needs MSL's stdarg.h, not on the game units' include path */
extern "C" int OSDisableInterrupts(void);
extern "C" void OSRestoreInterrupts(int);
extern "C" int vsprintf(char *, const char *, va_list); /* MSL_C/printf.h needs MSL's ansi_files.h, not on the game units' include path */

#include "game/types/BackupData.h"

/* Formats into a stack buffer with interrupts off and reports it, while
 * the debug display option is on. */
void DebugPrintf(const char *fmt, ...) {
    char buf[1028];
    va_list args;
    int enabled;

    if (g_backupData.options.debugDisplay != 0) {
        enabled = OSDisableInterrupts();
        va_start(args, fmt);
        vsprintf(buf, fmt, args);
        va_end(args);
        OSRestoreInterrupts(enabled);
        OSReport(buf);
    }
}

void OSReport(const char *msg, ...) {
}

void OSPanic(const char *file, int line, const char *msg, ...) {
}
