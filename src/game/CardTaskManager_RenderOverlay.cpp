#include "game/types/nsWakeup.h"
#include "game/types/text_word.h"
extern "C" {

/* sdata symbols referenced from asm */
/* === extracted from auto_CardTaskManager_Rend_text === */
/* Copy into the TU between forward decls and function bodies; */
/* keep emit order = target section layout (do not sort). */

/* --- extern decls: branch callees (bl/b targets) --- */
/* Open prototype (`extern void Foo();`) accepts any call signature; */
/* refine if the real prototype matters for header consumers. */

/* --- extern decls: sda21-referenced data --- */

/* --- extern decls: large-data refs (@ha/@l pairs) --- */
/* Open array (`[]`) avoids sda21 strict-mode link errors when a future */
/* promote rewrites the asm_fn to C and references the symbol as `arr[i]`. */
/* owned pool .rodata 0x80312850..0x80312DEC (tools/data2c.py) */
extern const char kMsgChecking[12] = "CHECKING...";
static const char *const g_cardTaskStateNames[6] = {
    "NG", kMsgChecking, "OK", "Error", "NG", "NG"
};
extern const char kMsgProgramErrorJa[16] = "予想しない例外";
extern const char kMsgProgramError[] = "Program error";
extern const char kMsgDoNotTouchWheelJa[36] = "ハンドルに手を触れないでください";
extern const char kMsgDoNotTouchWheel[] = "Do not touch wheel";
extern const char kMsgCallAttendantJa[24] = "係員を呼んでください";
extern const char kMsgCallAttendant[] = "Please call an attendant";
extern const char kMsgWheelErrorJa[28] = "ハンドルに異常があります";
extern const char kMsgWheelError[] = "Wheel error";
extern const char kMsgJvsIoError[] = "JVS I/O ERROR";
extern const char kMsgItemButtonErrorJa[32] = "アイテムボタンに異常があります";
extern const char kMsgItemButtonError[] = "Item button Error";
extern const char kMsgVsCancelButtonErrorJa[40] = "対戦キャンセルボタンに異常があります";
extern const char kMsgVsCancelButtonError[] = "Versus Cancel button Error";
extern const char kMsgCardRwOutOfOrderJa[28] = "カードR／Wは使用できません";
extern const char kMsgCardRwOutOfOrder[] = "Card R/W is out of order";
extern const char kMsgPressItemOrCancelJa[60] = "アイテムボタンまたは対戦キャンセルボタンを押してください";
extern const char kMsgPressItemOrCancel[] = "Press Item button or Versus Cancel button";
extern const char kMsgCardEjectedJa[24] = "カードが払い出されます";
extern const char kMsgCardEjected[] = "Card will be ejected";
extern const char kMsgTakeCardJa[24] = "カードをお取りください";
extern const char kMsgTakeCard[] = "Take card";
extern const char kMsgCleanCardRwJa[36] = "カードR／Wのクリーニング時期です";
extern const char kMsgCleanCardRw[] = "Please clean the card R/W";
extern const char kMsgRunCardRwCleaningJa[44] = "カードR／Wのクリーニングを実行してください";
extern const char kMsgCleanOnStartJa1[32] = "起動後にカードクリーニングを";
extern const char kMsgSkipPadded[] = "          Skip";
extern const char kMsgCleanOnStartJa2[12] = "して下さい";
extern const char kMsgWhenActivating[] = "when activating";
extern const char kMsgCleaningNowJa1[24] = "カードクリーニングを";
extern const char kMsgCardRwWillBeCleaned[] = "Card R/W will be cleaned";
extern const char kMsgCleaningNowJa2[12] = "実行します";
extern const char kMsgSkipJa[12] = "スキップ";
extern const char *const g_printerCheckerTexts[26] = {
    kMsgCallAttendantJa,
    kMsgCallAttendant,
    kMsgCardRwOutOfOrderJa,
    kMsgCardRwOutOfOrder,
    kMsgPressItemOrCancelJa,
    kMsgPressItemOrCancel,
    kMsgCardEjectedJa,
    kMsgCardEjected,
    kMsgTakeCardJa,
    kMsgTakeCard,
    kMsgCleanCardRwJa,
    kMsgCleanCardRw,
    kMsgRunCardRwCleaningJa,
    "",
    kMsgCleanOnStartJa1,
    kMsgSkipPadded,
    kMsgCleanOnStartJa2,
    kMsgCleanCardRw,
    "",
    kMsgWhenActivating,
    kMsgCleaningNowJa1,
    kMsgCardRwWillBeCleaned,
    kMsgCleaningNowJa2,
    "",
    kMsgSkipJa,
    "Skip"
};
extern const char kMsgCameraErrorJa[24] = "カメラに異常があります";
extern const char kMsgCameraError[] = "CAMERA ERROR";
extern const char kMsgCameraDisabledJa[24] = "カメラは使用できません";
extern const char kMsgCameraDisabled[] = "CAMERA DISABLED";
extern const char kMsgPressItemOrCancelJa2[56] = "アイテムボタンまたは対戦キャンセルボタンを押して下さい";
extern const CardTextLine g_cameraCheckerTexts[8] = {
    { 212.0f, 256.0f, kMsgCallAttendantJa, 1, 255, 255, 255, 255 },
    { 119.0f, 240.0f, kMsgCallAttendant, 1, 255, 255, 255, 255 },
    { 240.0f, 300.0f, kMsgCameraErrorJa, 0, 255, 255, 255, 255 },
    { 260.0f, 300.0f, kMsgCameraError, 0, 255, 255, 255, 255 },
    { 200.0f, 256.0f, kMsgCameraDisabledJa, 1, 255, 255, 255, 255 },
    { 200.0f, 256.0f, kMsgCameraDisabled, 1, 255, 255, 255, 255 },
    { 100.0f, 360.0f, kMsgPressItemOrCancelJa2, 0, 255, 255, 255, 255 },
    { 132.0f, 360.0f, "Press Item button or Versus Cancel Button", 0, 255, 255, 255, 255 },
};
static const char sDeviceCheckTitle[] = "Device Check";
static const char sGameVersionCode[] = "MK2100-1-NA-MPR0-A36";

}
extern "C" {
extern const char g_cameraCheckTimeoutMsg[] = "time out error\n";
extern const char g_cameraCheckRetryMsg[] = "data recive error. retry %d\n";
extern const char g_printerFontTransferMsg[] = "trans extend font to card printer\n";
/* Two pools of printer log lines: the code prints the first line of each
 * by name; the lines after it are kept with their padding. */
extern const char g_printerJobMsgs[92] =
    "no used card printer\n\0\0\0"
    "card printer no exec\n\0\0\0"
    "transfer time is %f\n\0\0\0\0"
    "card remain check\n\0";
extern const char g_printerCheckerMsgs[88] =
    "wait status\n\0\0\0\0"
    "setup cleaning\n\0"
    "cleaning select\n\0\0\0\0"
    "card eject\n\0"
    "remain card job end \n\0\0";
extern const char g_printerCleaningMsg[] = "exec cleaning\n";
extern const char g_printerCleaningErrorMsg[] = "cleaning error\n";
extern const char g_printerExecModeErrorMsg[] = "error exec mode %d\n";
}
#include "game/types/CardTaskEntry.h"
#include "game/types/CardTaskManager.h"
#include "game/types/CardTaskFactory.h"
extern "C" {
}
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
CardTaskFactory g_cardTaskFactories[BOOTCHECK_COUNT] = {
    { CardTaskWelcome_New, "HANDLE" },
    { CardTaskWaitInput_New, "BUTTON" },
    { CardTaskPrintJob_New, "CARD" },
    { CameraChecker_Alloc, "CAMERA" },
};
}
static inline void AddTask(CardTaskManager *self, clInterface *task, int kind)
{
    self->entries[self->count].task = task;
    self->entries[self->count].kind = kind;
    self->count++;
}
static inline void Initialize(CardTaskManager *self)
{
    self->count = 0;
    self->entries = (CardTaskEntry *)AllocArray(32);
    for (int i = 0; i < 4; i++) {
        self->entries[i].task = 0;
    }
}
CardTaskManager::CardTaskManager(unsigned char handle, unsigned char card, unsigned char camera)
{
    entries = 0;
    count = 0;
    current = 0;
    frame = 0;
    linger = 60;
    Initialize(this);
    if (handle == 1) AddTask(this, g_cardTaskFactories[BOOTCHECK_HANDLE].create(), BOOTCHECK_HANDLE);
    AddTask(this, g_cardTaskFactories[BOOTCHECK_BUTTON].create(), BOOTCHECK_BUTTON);
    if (card == 1) AddTask(this, g_cardTaskFactories[BOOTCHECK_CARD].create(), BOOTCHECK_CARD);
    if (camera == 1) AddTask(this, g_cardTaskFactories[BOOTCHECK_CAMERA].create(), BOOTCHECK_CAMERA);
    entries[current].task->Init();
}
inline nsWakeup::clInterface::~clInterface() {}
CardTaskManager::~CardTaskManager()
{
    int i;

    if (entries != 0) {
        for (i = 0; i < count; i++) {
            delete entries[i].task;
        }
    }
    MemoryManager_Free(entries);
}
inline void nsWakeup::clInterface::After() {}
inline void nsWakeup::clInterface::Init() {}
int CardTaskManager::Tick() {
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
        ServiceButtonExtra_Set(0);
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
inline unsigned char nsWakeup::clInterface::Ready() { return 0; }
inline void nsWakeup::clInterface::Draw() {}
void CardTaskManager::RenderOverlay() {
    static const char spinner[] = "|\\-/";
    if (this->current < this->count) {
        clInterface *t = this->entries[this->current].task;
        if (t != 0) {
            TexMgr_DrawText_Format_Variant2(1, 612.0f, 444.0f, "%c",
                                            spinner[(this->frame >> 4) % 4U]);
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
        CardTaskEntry *e = &this->entries[i];
        clInterface *t = e->task;
        const char *desc = g_cardTaskFactories[e->kind].text;
        const char *name = g_cardTaskStateNames[t->state];
        if (i > this->current) {
            name = "CHECK";
        }
        TexMgr_DrawText_Format_Variant2(1, 60.0f, 0x3C + i * 0x26, "%s", desc);
        TexMgr_DrawText_Format_Variant2(1, 250.0f, 0x3C + i * 0x26, "%s", name);
        TexMgr_DrawText_Format_Variant2(1, 32.0f, 32.0f, sDeviceCheckTitle);
        TexMgr_DrawText_Format_Variant2(1, 32.0f, 444.0f, sGameVersionCode);
        if (i == this->current) {
            t->Draw();
        }
        for (int j = 0; j < 8; j++) {
            SpriteHandle_DrawSingleLayer(j);
        }
    }
}
