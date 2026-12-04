#ifndef BOOT_DISPATCHER_CLASSES_H
#define BOOT_DISPATCHER_CLASSES_H
/* The two helper classes of BootDispatcher.cpp. They live in a header
 * because the file is built with -sym on: the exception tables of their
 * destructors then follow BootDispatcher's (the first user) while the code
 * of the destructors goes behind the last function of the .cpp file. */
class BootWait {
    unsigned int start;
public:
    void Start() { start=OSGetTick(); }
    ~BootWait() {}
    unsigned char Done() {
        return (float)(((OSGetTick()-start)*8)/
            ((*(unsigned int *)0x800000F8/4)/125000))/lbl_806D2294 >= SAFE;
    }
};
class BootCardManager {
    unsigned char data[0x14];
public:
    BootCardManager(unsigned char, int, int);
};
class BootDisplay {
    unsigned char data[0xD8];
public:
    BootDisplay();
};
class BootNotice {
public:
    int remaining;
    void *display;
    BootNotice() {
        remaining=599;
        if (!g_displayContext) g_displayContext=new BootDisplay;
        display=g_displayContext;
    }
    ~BootNotice() {
        if (!g_displayContext) {
            DisplayContext_Dtor(g_displayContext,1);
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
                DrawText(display, 78, y, 7, lbl_806D22A8, *line);
            }
            DrawText(display,588,24,7,lbl_806D22A8,lbl_806D22AC,remaining/60);
            DisplayContext_Flush(display);
        }
    }
};
#endif
