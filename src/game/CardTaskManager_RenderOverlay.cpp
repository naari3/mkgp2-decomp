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
extern unsigned char lbl_806D3290[], lbl_806D3294[], lbl_806D3298[], lbl_806D32A0[], lbl_806D32A4[];
/* owned pool .rodata 0x80312850..0x80312DEC (tools/data2c.py) */
extern const char Card_rodata_80312850[12] = "CHECKING...";
static const char *const g_cardTaskStateNames[6] = {
    (const char *)lbl_806D3290, Card_rodata_80312850, (const char *)lbl_806D3294,
    (const char *)lbl_806D3298, (const char *)lbl_806D3290, (const char *)lbl_806D3290
};
extern const char data_803FE480_rodata_80312874[16] = "予想しない例外";
extern const char lbl_80312884[] = "Program error";
extern const char data_803FE480_rodata_80312894[36] = "ハンドルに手を触れないでください";
extern const char lbl_803128B8[] = "Do not touch wheel";
extern const char CardTaskManager_RenderOverlay_rodata_803128CC[24] = "係員を呼んでください";
extern const char lbl_803128E4[] = "Please call an attendant";
extern const char data_803FE480_rodata_80312900[28] = "ハンドルに異常があります";
extern const char lbl_8031291C[] = "Wheel error";
extern const char lbl_80312928[] = "JVS I/O ERROR";
extern const char data_803FE480_rodata_80312938[32] = "アイテムボタンに異常があります";
extern const char lbl_80312958[] = "Item button Error";
extern const char data_803FE480_rodata_8031296C[40] = "対戦キャンセルボタンに異常があります";
extern const char lbl_80312994[] = "Versus Cancel button Error";
extern const char CardTaskManager_RenderOverlay_rodata_803129B0[28] = "カードR／Wは使用できません";
extern const char lbl_803129CC[] = "Card R/W is out of order";
extern const char CardTaskManager_RenderOverlay_rodata_803129E8[60] = "アイテムボタンまたは対戦キャンセルボタンを押してください";
extern const char lbl_80312A24[] = "Press Item button or Versus Cancel button";
extern const char CardTaskManager_RenderOverlay_rodata_80312A50[24] = "カードが払い出されます";
extern const char lbl_80312A68[] = "Card will be ejected";
extern const char CardTaskManager_RenderOverlay_rodata_80312A80[24] = "カードをお取りください";
extern const char lbl_80312A98[] = "Take card";
extern const char CardTaskManager_RenderOverlay_rodata_80312AA4[36] = "カードR／Wのクリーニング時期です";
extern const char lbl_80312AC8[] = "Please clean the card R/W";
extern const char CardTaskManager_RenderOverlay_rodata_80312AE4[44] = "カードR／Wのクリーニングを実行してください";
extern const char CardTaskManager_RenderOverlay_rodata_80312B10[32] = "起動後にカードクリーニングを";
extern const char lbl_80312B30[] = "          Skip";
extern const char CardTaskManager_RenderOverlay_rodata_80312B40[12] = "して下さい";
extern const char lbl_80312B4C[] = "when activating";
extern const char CardTaskManager_RenderOverlay_rodata_80312B5C[24] = "カードクリーニングを";
extern const char lbl_80312B74[] = "Card R/W will be cleaned";
extern const char CardTaskManager_RenderOverlay_rodata_80312B90[12] = "実行します";
extern const char CardTaskManager_RenderOverlay_rodata_80312B9C[12] = "スキップ";
extern const void *const g_printerCheckerTexts[26] = {
    (void *)&CardTaskManager_RenderOverlay_rodata_803128CC,
    (void *)&lbl_803128E4,
    (void *)&CardTaskManager_RenderOverlay_rodata_803129B0,
    (void *)&lbl_803129CC,
    (void *)&CardTaskManager_RenderOverlay_rodata_803129E8,
    (void *)&lbl_80312A24,
    (void *)&CardTaskManager_RenderOverlay_rodata_80312A50,
    (void *)&lbl_80312A68,
    (void *)&CardTaskManager_RenderOverlay_rodata_80312A80,
    (void *)&lbl_80312A98,
    (void *)&CardTaskManager_RenderOverlay_rodata_80312AA4,
    (void *)&lbl_80312AC8,
    (void *)&CardTaskManager_RenderOverlay_rodata_80312AE4,
    (void *)&lbl_806D32A0,
    (void *)&CardTaskManager_RenderOverlay_rodata_80312B10,
    (void *)&lbl_80312B30,
    (void *)&CardTaskManager_RenderOverlay_rodata_80312B40,
    (void *)&lbl_80312AC8,
    (void *)&lbl_806D32A0,
    (void *)&lbl_80312B4C,
    (void *)&CardTaskManager_RenderOverlay_rodata_80312B5C,
    (void *)&lbl_80312B74,
    (void *)&CardTaskManager_RenderOverlay_rodata_80312B90,
    (void *)&lbl_806D32A0,
    (void *)&CardTaskManager_RenderOverlay_rodata_80312B9C,
    (void *)&lbl_806D32A4
};
extern const char CardTaskManager_RenderOverlay_rodata_80312C10[24] = "カメラに異常があります";
extern const char lbl_80312C28[] = "CAMERA ERROR";
extern const char CardTaskManager_RenderOverlay_rodata_80312C38[24] = "カメラは使用できません";
extern const char lbl_80312C50[] = "CAMERA DISABLED";
extern const char CardTaskManager_RenderOverlay_rodata_80312C60[56] = "アイテムボタンまたは対戦キャンセルボタンを押して下さい";
extern const void *const g_cameraCheckerTexts[64] = {
    (void *)0x43540000,
    (void *)0x43800000,
    (void *)&CardTaskManager_RenderOverlay_rodata_803128CC,
    (void *)0x1,
    (void *)0xFF,
    (void *)0xFF,
    (void *)0xFF,
    (void *)0xFF,
    (void *)0x42EE0000,
    (void *)0x43700000,
    (void *)&lbl_803128E4,
    (void *)0x1,
    (void *)0xFF,
    (void *)0xFF,
    (void *)0xFF,
    (void *)0xFF,
    (void *)0x43700000,
    (void *)0x43960000,
    (void *)&CardTaskManager_RenderOverlay_rodata_80312C10,
    (void *)0x0,
    (void *)0xFF,
    (void *)0xFF,
    (void *)0xFF,
    (void *)0xFF,
    (void *)0x43820000,
    (void *)0x43960000,
    (void *)&lbl_80312C28,
    (void *)0x0,
    (void *)0xFF,
    (void *)0xFF,
    (void *)0xFF,
    (void *)0xFF,
    (void *)0x43480000,
    (void *)0x43800000,
    (void *)&CardTaskManager_RenderOverlay_rodata_80312C38,
    (void *)0x1,
    (void *)0xFF,
    (void *)0xFF,
    (void *)0xFF,
    (void *)0xFF,
    (void *)0x43480000,
    (void *)0x43800000,
    (void *)&lbl_80312C50,
    (void *)0x1,
    (void *)0xFF,
    (void *)0xFF,
    (void *)0xFF,
    (void *)0xFF,
    (void *)0x42C80000,
    (void *)0x43B40000,
    (void *)&CardTaskManager_RenderOverlay_rodata_80312C60,
    (void *)0x0,
    (void *)0xFF,
    (void *)0xFF,
    (void *)0xFF,
    (void *)0xFF,
    (void *)0x43040000,
    (void *)0x43B40000,
    (void *)"Press Item button or Versus Cancel Button",
    (void *)0x0,
    (void *)0xFF,
    (void *)0xFF,
    (void *)0xFF,
    (void *)0xFF
};
static const char lbl_80312DC4[] = "Device Check";
static const char lbl_80312DD4[] = "MK2100-1-NA-MPR0-A36";

}
extern "C" {
extern const char lbl_80312DEC[] = "time out error\n";
extern const char lbl_80312DFC[] = "data recive error. retry %d\n";
extern const char lbl_80312E1C[] = "trans extend font to card printer\n";
extern const char CardTaskPrintJob_StepNoCardPrinter_rodata_80312E40[92] = {
    110, 111, 32, 117, 115, 101, 100, 32, 99, 97, 114, 100,
    32, 112, 114, 105, 110, 116, 101, 114, 10, 0, 0, 0,
    99, 97, 114, 100, 32, 112, 114, 105, 110, 116, 101, 114,
    32, 110, 111, 32, 101, 120, 101, 99, 10, 0, 0, 0,
    116, 114, 97, 110, 115, 102, 101, 114, 32, 116, 105, 109,
    101, 32, 105, 115, 32, 37, 102, 10, 0, 0, 0, 0,
    99, 97, 114, 100, 32, 114, 101, 109, 97, 105, 110, 32,
    99, 104, 101, 99, 107, 10, 0, 0
};
extern const char CardPrinterChecker_State_WaitStatus_rodata_80312E9C[88] = {
    119, 97, 105, 116, 32, 115, 116, 97, 116, 117, 115, 10,
    0, 0, 0, 0, 115, 101, 116, 117, 112, 32, 99, 108,
    101, 97, 110, 105, 110, 103, 10, 0, 99, 108, 101, 97,
    110, 105, 110, 103, 32, 115, 101, 108, 101, 99, 116, 10,
    0, 0, 0, 0, 99, 97, 114, 100, 32, 101, 106, 101,
    99, 116, 10, 0, 114, 101, 109, 97, 105, 110, 32, 99,
    97, 114, 100, 32, 106, 111, 98, 32, 101, 110, 100, 32,
    10, 0, 0, 0
};
extern const char lbl_80312EF4[] = "exec cleaning\n";
extern const char lbl_80312F04[] = "cleaning error\n";
extern const char lbl_80312F14[] = "error exec mode %d\n";
}
#include "game/types/CardTaskEntry.h"
#include "game/types/CardTaskManager.h"
#include "game/types/CardTaskFactory.h"
extern "C" { void SpriteHandle_DrawSingleLayer(int); extern const char lbl_806D32CC[5],lbl_806D32DC[3],lbl_806D32E0[6]; extern const float lbl_806D32D4,lbl_806D32D8,lbl_806D32E8,lbl_806D32F0; extern float lbl_806D32F4; }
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
extern char lbl_806D32AC[], lbl_806D32B4[], lbl_806D32BC[], lbl_806D32C4[];
CardTaskFactory g_cardTaskFactories[4] = {
    { CardTaskWelcome_New, lbl_806D32AC },
    { CardTaskWaitInput_New, lbl_806D32B4 },
    { CardTaskPrintJob_New, lbl_806D32BC },
    { CameraChecker_Alloc, lbl_806D32C4 },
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
    self->entries[0].task = 0;
    self->entries[1].task = 0;
    self->entries[2].task = 0;
    self->entries[3].task = 0;
}
extern "C" CardTaskManager *card_task_manager_create(CardTaskManager *self,
    unsigned char welcome, unsigned char card, unsigned char other)
{
    self->entries = 0;
    self->count = 0;
    self->current = 0;
    self->frame = 0;
    self->linger = 60;
    Initialize(self);
    if (welcome == 1) AddTask(self, g_cardTaskFactories[0].create(), 0);
    AddTask(self, g_cardTaskFactories[1].create(), 1);
    if (card == 1) AddTask(self, g_cardTaskFactories[2].create(), 2);
    if (other == 1) AddTask(self, g_cardTaskFactories[3].create(), 3);
    self->entries[self->current].task->Init();
    return self;
}
inline nsWakeup::clInterface::~clInterface() {}
namespace ManagerABI {
extern "C" CardTaskManager *DestroyCardTaskManager(CardTaskManager *self, short flag)
{
    int i;

    if (self != 0) {
        if (self->entries != 0) {
            for (i = 0; i < self->count; i++) {
                delete self->entries[i].task;
            }
        }
        MemoryManager_Free(self->entries);
        if (flag > 0) {
            MemoryManager_TimedFree(self);
        }
    }
    return self;
}
}
inline void nsWakeup::clInterface::After() {}
inline void nsWakeup::clInterface::Init() {}
extern "C" int CardTaskManager_Tick(CardTaskManager *self)
{
    int state;
    clInterface *task;

    self->frame++;
    if (self->current >= self->count) {
        self->linger--;
        return self->linger <= 0 ? 0 : 2;
    }
    task = self->entries[self->current].task;
    task->state = task->Tick();
    state = task->state;
    if (state == 2 || state == 4 || state == 5) {
        task->After();
        ServiceButtonExtra_Set(0);
        if (state == 5) {
            return 3;
        }
        self->current++;
        if (self->current < self->count) {
            self->entries[self->current].task->Init();
        }
    }
    return 2;
}
inline unsigned char nsWakeup::clInterface::Ready() { return 0; }
inline void nsWakeup::clInterface::Draw() {}
#pragma use_lmw_stmw on
extern "C" void CardTaskManager_RenderOverlay(CardTaskManager *m) {
    if (m->current < m->count) {
        clInterface *t = m->entries[m->current].task;
        if (t != 0) {
            TexMgr_DrawText_Format_Variant2(1, lbl_806D32D4, lbl_806D32D8, lbl_806D32DC,
                                            lbl_806D32CC[(m->frame >> 4) % 4U]);
            if (t->Ready() == 1) {
                t->Draw();
                for (int i = 0; i < 8; i++) {
                    SpriteHandle_DrawSingleLayer(7 - i);
                }
                return;
            }
        }
    }

    for (int i = 0; i < m->count; i++) {
        CardTaskEntry *e = &m->entries[i];
        clInterface *t = e->task;
        const char *desc = g_cardTaskFactories[e->kind].text;
        const char *name = g_cardTaskStateNames[t->state];
        if (i > m->current) {
            name = lbl_806D32E0;
        }
        TexMgr_DrawText_Format_Variant2(1, lbl_806D32E8, 0x3C + i * 0x26, lbl_806D32EC, desc);
        TexMgr_DrawText_Format_Variant2(1, lbl_806D32F0, 0x3C + i * 0x26, lbl_806D32EC, name);
        TexMgr_DrawText_Format_Variant2(1, lbl_806D32F4, lbl_806D32F4, lbl_80312DC4);
        TexMgr_DrawText_Format_Variant2(1, lbl_806D32F4, lbl_806D32D8, lbl_80312DD4);
        if (i == m->current) {
            t->Draw();
        }
        for (int j = 0; j < 8; j++) {
            SpriteHandle_DrawSingleLayer(j);
        }
    }
}
