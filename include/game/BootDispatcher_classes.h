#ifndef BOOT_DISPATCHER_CLASSES_H
#define BOOT_DISPATCHER_CLASSES_H
#include "dolphin/os/OSTime.h"
#include "game/DisplayContext.h"
#include "game/types/Stopwatch.h"
/* The helper class of BootDispatcher.cpp. It lives in a header because the
 * file is built with -sym on: the exception table of its destructor then
 * follows BootDispatcher's (the first user) while the code of the destructor
 * goes behind the last function of the .cpp file. */
class BootNotice {
public:
    int remaining;
    DisplayContext *display;
    BootNotice() {
        remaining=599;
        if (!g_displayContext) g_displayContext=new DisplayContext;
        display=g_displayContext;
    }
    ~BootNotice() {
        if (!g_displayContext) {
            delete g_displayContext;
            g_displayContext=0;
        }
    }
    unsigned char Done() {
        if (remaining<=0) return 1;
        --remaining;
        return 0;
    }
    void Draw() {
        if (display) {
            unsigned int y;
            const char **line;
            unsigned int i;
            line = g_bootNoticeLines;
            for (i = 0, y = 32; i < 10; ++i, ++line, y += 36) {
                DrawText(display, 78, y, 7, 1.0f, *line);
            }
            DrawText(display,588,24,7,1.0f,"%02d",remaining/60);
            display->Flush();
        }
    }
};
#endif
