/*
 * The race HUD manager @ 0x80253294..0x80254398: part factory, draw passes,
 * per-frame update, the result overlays, the display setters, the
 * constructor and destructor, and the scene list lookups.
 *
 * The manager owns a FlowSceneList at +0x00 and 23 HUD part slots at +0x10.
 */

#include "game/HudManager.h"
#include "game/FlowScene.h"
#include "game/types/RaceHudSlots.h"
#include "game/types/size_t.h"
#include "game/types/clCSResultChallenge.h"
#include "game/types/clCSResultTA.h"
#include "game/types/clCSResultGP.h"
#include "game/types/clTimeupDisp.h"

extern "C" {
extern int g_gameMode;
extern char s_clCDispInterface[8];
extern char s_clLapDisp[8];
void *__dynamic_cast(void *p, int offset, void *from, void *to, int rethrow);
bool FlowSceneList_Contains(FlowSceneList *list, unsigned int id);
clMnTaskInterface *FlowSceneList_Find(FlowSceneList *list, unsigned int id);
void TaskList_Add(FlowSceneList *list, void *task, int mode);
}

/* ---- was src/game/HudManager.cpp ---- */

extern "C" {
HudPart *EnemyFace_Create(int mode, int layer);
HudPart *clLapDisp_Create(int mode, int layer);
HudPart *clRnkDisp_Create(int layer);
HudPart *clRecDisp_Create(int mode, int layer);
HudPart *clTimDisp_Create(int layer);
HudPart *clCoinDisp_Create(int layer);
HudPart *clTitleDisp2_Create(int layer);
HudPart *clCrsDisp_Create(int mode, int layer);
HudPart *clFRnkDisp_Create(int layer);
HudPart *clMrrDisp2_Create(int layer);
HudPart *clNameDisp_Create(int layer);
HudPart *clNoDisp_Create(int layer);
unsigned char ServiceEnable_Get(void);
unsigned char ServiceValue_Get(void);
unsigned char Sci2Card_IsCardInReader(void);
void SpriteHandle_DrawLayerMask(int flags);
void SpriteHandle_DrawSingleLayer(int mode);
void clCSResultGP_DrawModels(clMnTaskInterface *task);
void SpriteHandle_DrawAllLayersThunk2(void);
}

HudPart *HudManager::CreatePart(int idx, unsigned char force) {
    int gm = g_gameMode;
    switch (idx) {
    case 0:
        if (force) {
            return EnemyFace_Create(mode, 0);
        }
        if (gm == 2) {
            return EnemyFace_Create(mode, 0);
        }
        return 0;
    case 6:
        return clTimDisp_Create(1);
    case 3:
        return clLapDisp_Create(gm, 1);
    case 5:
        return clRecDisp_Create(gm, 1);
    case 1:
        return 0;
    case 2:
        return 0;
    case 10:
        return clCrsDisp_Create(gm, 1);
    case 11:
        if (force) {
            return clFRnkDisp_Create(1);
        }
        return clFRnkDisp_Create(1);
    case 4:
        if (force) {
            return clRnkDisp_Create(1);
        }
        if (gm == 1) {
            return 0;
        }
        return clRnkDisp_Create(1);
    case 7:
        return 0;
    case 8:
        return clCoinDisp_Create(1);
    case 9:
        if (ServiceEnable_Get() && !ServiceValue_Get()) {
            if (Sci2Card_IsCardInReader()) {
                return clTitleDisp2_Create(1);
            }
            return 0;
        }
        return 0;
    case 12:
        if (force) {
            return clMrrDisp2_Create(1);
        }
        if (gm == 1) {
            return 0;
        }
        return clMrrDisp2_Create(1);
    case 21:
        return clNameDisp_Create(4);
    case 22:
        return clNoDisp_Create(4);
    }
    return 0;
}

void HudManager::DrawMasked(unsigned int mask) {
    int flags;
    for (int i = 0; i < 23; i++) {
        if ((mask & (1 << i)) && parts[i]) {
            parts[i]->Draw();
        }
    }
    flags = 0;
    if (mask & 1) {
        flags |= 1;
    }
    if (mask & 0x601FFE) {
        flags |= 2;
    }
    if (mask & 0xEE000) {
        flags |= 0x10;
    }
    SpriteHandle_DrawLayerMask(flags);
    if (mask & 0x10000) {
        clMnTaskInterface *t = FlowSceneList_Find(list.p, 0x10);
        if (t && t->CanDraw()) {
            t->Draw();
            switch (style) {
            case 0:
                SpriteHandle_DrawSingleLayer(5);
                clCSResultGP_DrawModels(t);
                SpriteHandle_DrawSingleLayer(6);
                break;
            case 2:
                SpriteHandle_DrawSingleLayer(5);
                SpriteHandle_DrawSingleLayer(6);
                break;
            case 1:
            default:
                SpriteHandle_DrawSingleLayer(5);
                SpriteHandle_DrawSingleLayer(6);
                break;
            }
        }
    }
}

void HudManager::DrawAll() {
    for (int i = 0; i < 23; i++) {
        if (parts[i]) {
            parts[i]->Draw();
        }
    }
    list.p->Draw();
    SpriteHandle_DrawAllLayersThunk2();
}

/* ---- was src/game/HUD_FrameUpdate.c ---- */
/* HUD_FrameUpdate @ 0x80253658: per-frame update of the race HUD manager.
 *
 * Updates every HUD part, adds the next start-countdown popup (digit, or the
 * "GO" flash at 0) when the global countdown phase reaches the manager's
 * own phase, runs the final-seconds time warning (digit popup + SE 3) while
 * the timer part exists, then updates the manager's scene list.
 */

#define HUD_PART_COUNT 23
#define HUD_PART_TIMER 6

extern "C" {
extern int g_countdownPhase;
extern unsigned char g_raceEnded;

void SoundMgr_PlaySE(int se);
unsigned char SoundMgr_IsActive(int se);
void SoundMgr_Stop(int se);
void *clStartGo_Create(int layer, int id);
void *clStartNum_Create(int kind, int layer, int id);
void *clRaceCountNum_Create(int kind, int layer, int id);
}

extern "C" void HUD_FrameUpdate(HudManager *self)
{
    FlowSceneList *list;
    int i;
    float next;

    for (i = 0; i < HUD_PART_COUNT; i++) {
        if (self->parts[i] != 0) {
            self->parts[i]->Update();
        }
    }

    if (self->phase == g_countdownPhase) {
        int id = self->phase + 50;
        if (g_countdownPhase == 0) {
            list = self->list.p;
            TaskList_Add(list, clStartGo_Create(4, id), 0);
        } else {
            list = self->list.p;
            TaskList_Add(list, clStartNum_Create(self->phase, 4, id), 0);
        }
        self->phase--;
    }

    if (self->parts[HUD_PART_TIMER] != 0) {
        next = self->warnSecond + 1;
        if (self->timeLeft <= next && next > 1.0f) {
            if (!g_raceEnded) {
                list = self->list.p;
                TaskList_Add(list, clRaceCountNum_Create(self->warnSecond, 4, self->warnSecond + 60), 0);
                self->warnSecond--;
            }
            if (SoundMgr_IsActive(3) == 1) {
                SoundMgr_Stop(3);
            }
            SoundMgr_PlaySE(3);
        }
    }

    self->list.p->Update();
}

/* ---- was src/game/HudManagerHide.cpp ---- */
/*
 * HUD manager: start the slide-out of the visible parts @ 0x802537E8..0x80253B14.
 */

void HudManager::HideAll() {
    int gm = g_gameMode;
    Delay(5, 0);
    Delay(12, 0);
    Delay(8, 0);
    Delay(0, 0);
    Delay(9, 0);
    Delay(21, 0);
    Delay(22, 0);
    if (gm == 1) {
        Delay(10, 0);
        Delay(3, 0);
        Delay(6, 5);
        Delay(11, 0);
    } else if (gm == 2) {
        Delay(4, 0);
        Delay(10, 0);
        Delay(3, 0);
        Delay(11, 0);
        Delay(6, 0);
        Delay(22, 0);
    } else {
        Delay(4, 0);
        Delay(10, 0);
        Delay(7, 5);
        Delay(3, 5);
        Delay(6, 10);
        Delay(11, 0);
    }
}

/* ---- was src/game/HUD_RegisterOverlay.c ---- */
extern "C" {
/* Overlay slots are created lazily, then attached to the active display. */
typedef struct OverlayRegistry {
    char pad[0xc];
    void *display;
    void *overlays[13];
} OverlayRegistry;

extern void *HudManager_CreatePart(OverlayRegistry *, int, int);
extern void clCrsDisp_SetPath(void *, void *);
extern void clMrrDisp2_SetPath(void *, void *);
extern unsigned int HUD_RegisterOverlay_data_806D0A60[2];
extern unsigned int HUD_RegisterOverlay_data_806D0A68[2];

void HUD_RegisterOverlay(OverlayRegistry *self, int kind, int flag)
{
    void *display;
    if (!self->overlays[kind]) {
        self->overlays[kind] = HudManager_CreatePart(self, kind, flag);
    }
    if (!self->overlays[kind]) {
        return;
    }
    display = self->display;
    if (!display) {
        return;
    }
    switch (kind) {
    case 10:
        clCrsDisp_SetPath(__dynamic_cast(self->overlays[kind], 0, HUD_RegisterOverlay_data_806D0A68,
                              s_clCDispInterface, 0), display);
        break;
    case 11:
        break;
    case 12:
        clMrrDisp2_SetPath(__dynamic_cast(self->overlays[kind], 0, HUD_RegisterOverlay_data_806D0A60,
                              s_clCDispInterface, 0), display);
        break;
    }
}
}

/* ---- was src/game/HudManagerModes.cpp ---- */
/*
 * HUD manager: result overlay tasks @ 0x80253BE4..0x80253DF0.
 *
 * Each entry point adds one overlay task to the manager's list unless a
 * task with that id is already there, then starts hiding the race parts.
 */

extern "C" {
void *clTimeupDisp_Create(int layer, int id);
void clStartNum_Unload(void);
void clStartGo_Unload(void);
void clRaceCountNum_Unload(void);
}

extern "C" void HudManager_ShowTimeUp(HudManager *self) {
    if (!FlowSceneList_Contains(self->list.p, 0x13)) {
        FlowSceneList *list = self->list.p;
        TaskList_Add(list, clTimeupDisp_Create(4, 0x13), 0);
    }
}

extern "C" bool HudManager_ResultOverlayDone(const HudManager *self) {
    return !FlowSceneList_Contains(self->list.p, 0x10);
}

extern "C" void HudManager_ShowChallengeResult(HudManager *self, unsigned char active, int unused, int mode) {
    if (!FlowSceneList_Contains(self->list.p, 0x10)) {
        FlowSceneList *list = self->list.p;
        TaskList_Add(list, new clCSResultChallenge(5, active, mode, 0x10), 0);
        self->style = 2;
        self->HideAll();
    }
}

extern "C" void HudManager_ShowFinish(HudManager *self) {
    if (!FlowSceneList_Contains(self->list.p, 0x10)) {
        if (g_gameMode != 2) {
            clStartNum_Unload();
            clStartGo_Unload();
            clRaceCountNum_Unload();
            clTimeupDisp::Unload();
        }
        if (g_gameMode == 1) {
            FlowSceneList *list = self->list.p;
            TaskList_Add(list, new clCSResultTA(5, 0x10), 0);
            self->style = 1;
        } else {
            FlowSceneList *list = self->list.p;
            TaskList_Add(list, new clCSResultGP(5, 0x10), 0);
            self->style = 0;
        }
        self->HideAll();
    }
}

/* ---- was src/game/HudManager_ShowFinalLap.c ---- */
/* HudManager: the final-lap banner hook. Only the scene-list lookup is
 * left (the callers set g_finalLapBannerShown themselves). */

extern "C" {

void HudManager_ShowFinalLap(HudManager *self) {
    FlowSceneList_Contains(self->list.p, 0xF);
}
}

/* ---- was src/game/HudManagerDisp.cpp ---- */
/*
 * HUD manager: forward a value to the clCDispInterface part (slot 8)
 * @ 0x80253E18..0x80253E68.
 */

extern "C" {
extern char HudManagerDisp_data_806D0A58[8];
void SetValue__10clCoinDispFi(void *disp, int value);
}

extern "C" void HudManager_SetCoinCount(HudManager *self, int value) {
    if (self->parts[8]) {
        SetValue__10clCoinDispFi(__dynamic_cast(self->parts[8], 0, HudManagerDisp_data_806D0A58, s_clCDispInterface, 0), value);
    }
}

/* ---- was src/game/HUD_SetRacePosition.c ---- */
extern "C" {
/*
 * HUD_SetRacePosition @ 0x80253E68 (size 0x50, 21 instr).
 *
 * Forward the new race position to the RnkDisp owned by the HUD object at
 * offset 0x20 (a generic class-instance pointer). The __dynamic_cast call
 * looks like a CDispInterface lookup factory: it takes the parent object,
 * an empty key (0), the two sdata vtable pointers (HUD_SetRacePosition_data_806D0A50 = clRnkDisp,
 * s_clCDispInterface = clCDispInterface), and another null arg, and returns the
 * RnkDisp slot pointer in r3. That return is then passed to
 * RnkDisp_SetPosition along with the new position value (preserved in r31
 * across the first call).
 *
 * The two sdata labels are referenced via @sda21 (1-instr `li rD, lbl@sda21`)
 * so they must be declared as `extern char lbl_XXX[8]` to keep CW on the
 * SDA21 path (target sdata size = 0x8 each).
 */

extern char HUD_SetRacePosition_data_806D0A50[8];
extern void RnkDisp_SetPosition(void *disp, int newPosition);

void HUD_SetRacePosition(RaceHudSlots *hud, int newPosition) {
    void *disp;
    if (hud->rankDisp != 0) {
        disp = __dynamic_cast((void *)hud->rankDisp, 0,
                           HUD_SetRacePosition_data_806D0A50, s_clCDispInterface, 0);
        RnkDisp_SetPosition(disp, newPosition);
    }
}
}

/* ---- was src/game/HudManager_SetScale.c ---- */
extern "C" {
/* Empty HUD hooks: the race scenes call them every frame (scale after
 * building the HUD, speed readouts while racing). */
void HudManager_SetScale(void) {
}

void HudManager_SetSpeedPercent(void) {
}

void HudManager_SetKartSpeed(void) {
}
}

/* ---- was src/game/HudManagerLap.cpp ---- */
/*
 * HUD manager: forward the lap scale to the slot 5 part @ 0x80253EC4..0x80253F2C.
 */

extern "C" {
extern char HudManagerLap_data_806D0A48[8];
void SetLapTime__9clRecDispFif(void *part, int lap, float v);
}

void HudManager::SetLapScale(float v) {
    lapScale = v;
    if (parts[5]) {
        SetLapTime__9clRecDispFif(__dynamic_cast(parts[5], 0, HudManagerLap_data_806D0A48, s_clCDispInterface, 0), lap - 1, v);
    }
}

/* ---- was src/game/HudManager_SetBestLapTime.c ---- */

extern "C" void HudManager_SetBestLapTime(HudManager *self, float time) {
    self->bestLapTime = time;
}

/* ---- was src/game/HUD_SetTotalLaps.c ---- */
extern "C" {
/*
 * HUD_SetTotalLaps @ 0x80253F34 (size 0x50).
 *
 * Forwards `totalLaps` to the LapDisp display owned by the HUD. The LapDisp
 * pointer lives at HUD offset 0x1c; if it is non-null, the slot id is
 * resolved through __dynamic_cast (the same generic interface resolver used by
 * HUD_SetRacePosition at 0x80253E68, which targets offset 0x20 / RnkDisp via
 * sda21 pointers 0x806D0A20 / 0x806D0A10) and the resulting display object
 * is passed to LapDisp_SetTotalLaps along with the original totalLaps value.
 *
 * Mirror of HUD_SetRacePosition with three differences:
 *   - HUD field offset 0x20 -> 0x1c
 *   - sda21 ptr s_clRnkDisp / s_clCDispInterface -> s_clLapDisp / s_clCDispInterface
 *     (data_804EF1F0_data_806D0A20 / data_804EF0C8_data_806D0A10 -> lbl_806D0A40 / lbl_806D0A30)
 *   - callee RnkDisp_SetPosition -> LapDisp_SetTotalLaps
 *
 * extab/extabindex entries are present in the target (Large Frame: Yes,
 * Saved GPR range: r31, 0x8/0xC bytes). Emitted via #pragma exceptions
 * on/reset so CW auto-generates them -- same pattern as
 * game/LapDisp_SetTotalLaps.c.
 */

extern void LapDisp_SetTotalLaps(void *disp, int totalLaps);

void HUD_SetTotalLaps(RaceHudSlots *self, int totalLaps) {
    void *disp;
    if (self->lapDisp != 0) {
        disp = __dynamic_cast((void *)self->lapDisp, 0, s_clLapDisp, s_clCDispInterface, 0);
        LapDisp_SetTotalLaps(disp, totalLaps);
    }
}
}

/* ---- was src/game/HUD_SetCurrentLap.c ---- */
extern "C" {
/*
 * HUD_SetCurrentLap @ 0x80253F84 (size 0x54).
 *
 * Sibling of HUD_SetTotalLaps (0x80253F34) and LapDisp_SetCurrentLap
 * (0x8023FAEC). Caches the lap number into `hud->currentLap` (offset 0x6c),
 * then -- if `hud->lapDispBase` (offset 0x1c) is non-null -- performs a
 * `__dynamic_cast`-style lookup via __dynamic_cast against the LapDisp /
 * CDispInterface RTTI pair (s_clLapDisp / s_clCDispInterface in sdata) and
 * forwards to LapDisp_SetCurrentLap on the recovered subobject.
 *
 * extab/extabindex entries are present in the target (Large Frame: Yes
 * flag, 0x8 / 0xC bytes). Emitted via #pragma exceptions on/reset so CW
 * auto-generates them -- same pattern as LapDisp_SetTotalLaps.
 */

extern void LapDisp_SetCurrentLap(int lapDisp, int currentLap);

void HUD_SetCurrentLap(RaceHudSlots *hud, int currentLap) {
    unsigned int disp;
    hud->currentLap = currentLap;
    disp = hud->lapDisp;
    if (disp != 0) {
        disp = (unsigned int)__dynamic_cast((void *)disp, 0, s_clLapDisp, s_clCDispInterface, 0);
        LapDisp_SetCurrentLap((int)disp, currentLap);
    }
}
}

/* ---- was src/game/HudManagerLife.cpp ---- */
/*
 * HUD manager: speed gauge feed and destructor @ 0x80253FD8..0x8025421C.
 */

extern "C" {
extern const float lbl_806DC1C8;
extern const float lbl_806DC1CC;
extern const float lbl_806DC1D0;
extern const float lbl_806DC1D4;
extern const float lbl_806DC1D8;
extern char HudManagerLife_data_806D0A38[8];
void SetValue__9clTimDispFf(void *gauge, float v);
void TaskListBase_KillAll(FlowSceneList *list);
void SpriteHandle_ResetAll(void);
}

void HudManager::SetSpeed(float v) {
    if (parts[6]) {
        SetValue__9clTimDispFf(__dynamic_cast(parts[6], 0, HudManagerLife_data_806D0A38, s_clCDispInterface, 0), v);
    }
    timeLeft = v;
    if (timeLeft <= lbl_806DC1C8 && timeLeft > lbl_806DC1CC && warnSecond < 0) {
        warnSecond = 1;
    }
    if (timeLeft <= lbl_806DC1D0 && timeLeft > lbl_806DC1C8 && warnSecond < 1) {
        warnSecond = 2;
    }
    if (timeLeft <= lbl_806DC1D4 && timeLeft > lbl_806DC1D0 && warnSecond < 2) {
        warnSecond = 3;
    }
    if (timeLeft <= lbl_806DC1D8 && timeLeft > lbl_806DC1D4 && warnSecond < 3) {
        warnSecond = 4;
    }
    if (timeLeft > lbl_806DC1D8 && warnSecond < 4) {
        warnSecond = 5;
    }
}

HudManager::~HudManager() {
    if (list.p->entries.count > 0) {
        TaskListBase_KillAll(list.p);
    }
    for (int i = 22; i >= 0; i--) {
        if (parts[i]) {
            delete parts[i];
            parts[i] = 0;
        }
    }
    SpriteHandle_ResetAll();
}

/* ---- was src/game/HUD_Init.c ---- */
/* Constructor-only observed lifetime views; no complete HUD class claimed.
 * Nontrivial owner and new expression generate the original cleanup actions. */
void *operator new(size_t);
void operator delete(void *);
extern "C" {
void DoublyLinkedList_Init(void *list);
void *memset(void *destination, int value, unsigned long size);
void clCSResultChallenge_Load(void);
void clCSResultGP_Load(void);
void clRaceCountNum_Load(void);
void clCoinDisp_Load(void);
void clCpopSuccess_Preload(void);
void clCpopFail_Preload(void);
void EnemyFace_Preload(void);
void clMrrDisp2_Load(void);
void clStartNum_Load(void);
void clStartGo_Load(void);
void clTitleDisp2_Load(void);
extern int g_cupId;
extern const float lbl_806DC1DC;
extern const float lbl_806DC1E0;
}

struct HUDListBase {
    virtual void key();
    unsigned int list[3];
    HUDListBase() { DoublyLinkedList_Init(list); }
};
struct HUDList : HUDListBase {
    virtual void key();
    HUDList() {}
};
struct HUDListOwner {
    HUDList *pointer;
    HUDListOwner(HUDList *p) : pointer(p) {}
    ~HUDListOwner() throw();
};
struct HUDInitView {
    HUDListOwner owner;
    int phase;
    int warnSecond;
    int mode;
    unsigned char entries[0x5c];
    int lap;
    float timeLeft;
    float field74;
    float lapScale;
    int style;
    HUDInitView(int);
};

HUDInitView::HUDInitView(int value) : owner(new HUDList)
{
    phase = 3;
    warnSecond = 5;
    mode = value;
    lap = 0;
    timeLeft = lbl_806DC1DC;
    lapScale = lbl_806DC1E0;
    field74 = lbl_806DC1E0;
    style = -1;
    memset(entries, 0, sizeof(entries));
    if (g_cupId >= 9 && g_cupId <= 16) {
        clStartGo_Load();
        clCpopSuccess_Preload();
        clCpopFail_Preload();
        clCSResultChallenge_Load();
    } else {
        clStartNum_Load();
        clStartGo_Load();
        clRaceCountNum_Load();
        clTimeupDisp::Preload();
        EnemyFace_Preload();
        clTitleDisp2_Load();
        clMrrDisp2_Load();
        clCoinDisp_Load();
    }
    if (g_gameMode == 2) {
        clCSResultGP_Load();
    }
}

/* ---- was src/game/HudFind.cpp ---- */
/*
 * Flow scene list lookups by task id @ 0x80254330..0x80254398.
 */

namespace {
struct It {
    ListNode *node;
    It(ListNode *n) : node(n) {}
    It &operator++() {
        node = node->next;
        return *this;
    }
    bool operator!=(const It &o) const { return node != o.node; }
};

inline It End(FlowSceneList *list) { return It(list->entries.End()); }
inline It Begin(FlowSceneList *list) { return It(list->entries.first); }
}

extern "C" bool FlowSceneList_Contains(FlowSceneList *list, unsigned int id) {
    for (It it = Begin(list); it != End(list); ++it) {
        if (id == (unsigned int)it.node->task->id) {
            return 1;
        }
    }
    return 0;
}

extern "C" clMnTaskInterface *FlowSceneList_Find(FlowSceneList *list, unsigned int id) {
    for (It it = Begin(list); it != End(list); ++it) {
        if (id == (unsigned int)it.node->task->id) {
            return it.node->task;
        }
    }
    return 0;
}
