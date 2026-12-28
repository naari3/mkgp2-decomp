/* BootCheckManager (0x80089C58..0x8008C930): the start-up device checks that
 * BootDispatcher runs as nsWakeup tasks (the steering handle, the buttons,
 * the card reader and the camera), with the CHECKING / OK / NG overlay. */
#include "game/types/nsWakeup.h"
extern "C" {
static const char *const g_bootCheckStateNames[6] = {
    "NG", "CHECKING...", "OK", "Error", "NG", "NG"
};
}
#include "game/types/BootCheckEntry.h"
#include "game/types/BootCheckManager.h"
#include "game/types/BootCheckFactory.h"
/* One header per nsWakeup task class: states inline in the class body (the
 * compiler's pointer-to-member constants for them are this unit's .data from
 * 803FE5C0), virtuals inline after it. Built with -inline deferred and
 * -sym on, so each header gets its own .text section and the functions here
 * are generated last-defined first (RenderOverlay first). */
#include "game/nsWakeup/TexMgrText.h"
#include "game/nsWakeup/clSteerChecker.h"
#include "game/nsWakeup/clButtonChecker.h"
#include "game/nsWakeup/clCardPrinterChecker.h"
#include "game/nsWakeup/clCameraChecker.h"
extern "C" {
BootCheckFactory g_bootCheckFactories[BOOTCHECK_COUNT] = {
    { clSteerChecker_New, "HANDLE" },
    { clButtonChecker_New, "BUTTON" },
    { clCardPrinterChecker_New, "CARD" },
    { CameraChecker_Alloc, "CAMERA" },
};
}
inline void BootCheckManager::AddTask(clInterface *task, int kind) {
    this->entries[this->count].task = task;
    this->entries[this->count].kind = kind;
    this->count++;
}
inline void BootCheckManager::Initialize() {
    this->count = 0;
    this->entries = new BootCheckEntry[4];
    for (int i = 0; i < 4; i++) {
        this->entries[i].task = 0;
    }
}
/* Queues the boot checks: the wheel (when fitted), the buttons, the card
 * reader and the camera (when fitted), and starts the first. */
BootCheckManager::BootCheckManager(unsigned char handle, unsigned char card, unsigned char camera) {
    entries = 0;
    count = 0;
    current = 0;
    frame = 0;
    linger = 60;
    Initialize();
    if (handle == 1) {
        AddTask(g_bootCheckFactories[BOOTCHECK_HANDLE].create(), BOOTCHECK_HANDLE);
    }
    AddTask(g_bootCheckFactories[BOOTCHECK_BUTTON].create(), BOOTCHECK_BUTTON);
    if (card == 1) {
        AddTask(g_bootCheckFactories[BOOTCHECK_CARD].create(), BOOTCHECK_CARD);
    }
    if (camera == 1) {
        AddTask(g_bootCheckFactories[BOOTCHECK_CAMERA].create(), BOOTCHECK_CAMERA);
    }
    entries[current].task->Init();
}
inline nsWakeup::clInterface::~clInterface() {}
BootCheckManager::~BootCheckManager() {
    int i;

    if (entries != 0) {
        for (i = 0; i < count; i++) {
            delete entries[i].task;
        }
    }
    delete[] entries;
}
inline void nsWakeup::clInterface::After() {}
inline void nsWakeup::clInterface::Init() {}
/* Runs the current check; once it ends (OK, NG or abort) moves to the next.
 * An abort goes to test mode; after the last check, done 60 frames later. */
int BootCheckManager::Tick() {
    int state;
    clInterface *task;

    this->frame++;
    if (this->current >= this->count) {
        this->linger--;
        return this->linger <= 0 ? (int)BOOTRUN_DONE : (int)BOOTRUN_RUNNING;
    }
    task = this->entries[this->current].task;
    task->state = task->Tick();
    state = task->state;
    if (state == CHECK_OK || state == CHECK_NG || state == CHECK_ABORT) {
        task->After();
        ServiceMenuOpen_Set(0);
        if (state == CHECK_ABORT) {
            return BOOTRUN_TEST_MODE;
        }
        this->current++;
        if (this->current < this->count) {
            this->entries[this->current].task->Init();
        }
    }
    return BOOTRUN_RUNNING;
}
inline unsigned char nsWakeup::clInterface::Ready() {
    return 0;
}
inline void nsWakeup::clInterface::Draw() {}
/* A spinner in the corner while a check runs. A check that is Ready draws
 * its own screen alone (sprite layers 7 down to 0). Otherwise the list:
 * each check's name and state ("CHECK" for those not reached yet), the
 * "Device Check" title and the MK2100 id line, and the current check's own
 * drawing; the title, the id line and sprite layers 0-7 are drawn again
 * for every row. */
void BootCheckManager::RenderOverlay() {
    static const char spinner[] = "|\\-/";
    if (this->current < this->count) {
        clInterface *t = this->entries[this->current].task;
        if (t != 0) {
            TexMgr_DrawText_Format_Variant2(1, 612.0f, 444.0f, "%c", spinner[(this->frame >> 4) % 4U]);
            if (t->Ready() == 1) {
                t->Draw();
                for (int i = 0; i < 8; i++) {
                    SpriteHandle_DrawSingleLayer(7 - i);
                }
                return;
            }
        }
    }

    for (int i = 0; i < this->count; i++) {
        BootCheckEntry *e = &this->entries[i];
        clInterface *t = e->task;
        const char *desc = g_bootCheckFactories[e->kind].text;
        const char *name = g_bootCheckStateNames[t->state];
        if (i > this->current) {
            name = "CHECK";
        }
        TexMgr_DrawText_Format_Variant2(1, 60.0f, 0x3C + i * 0x26, "%s", desc);
        TexMgr_DrawText_Format_Variant2(1, 250.0f, 0x3C + i * 0x26, "%s", name);
        TexMgr_DrawText_Format_Variant2(1, 32.0f, 32.0f, "Device Check");
        TexMgr_DrawText_Format_Variant2(1, 32.0f, 444.0f, "MK2100-1-NA-MPR0-A36");
        if (i == this->current) {
            t->Draw();
        }
        for (int j = 0; j < 8; j++) {
            SpriteHandle_DrawSingleLayer(j);
        }
    }
}
