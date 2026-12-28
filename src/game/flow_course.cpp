/* Course select flow (0x801CE800..0x801D1800): one TU.
 * The TU owns .data 0x8049B1E0..0x8049B4A8 (row layouts, row animations,
 * cup map ids, then the compiler's RTTI/vtable and jump tables), .rodata
 * 0x8039B990..0x8039BF88 and the RTTI .sdata. The constructor addresses
 * the row table and the vtable off one pooled .data base.
 * Each former file keeps its own declarations in a namespace. */
#include "game/clFlow.h"
#include "game/InputMgr.h"
#include "game/types/ResCtrl.h"
#include "game/GameIds.h"
#include "game/types/CourseSelectEntry.h"
#include "game/sprite/Sprite.h"
#include "game/Rumble.h"
#include <stddef.h>
#include "game/types/PlayerData.h"
#include "game/types/pcb_link.h"
#include "game/types/PcbLinkSlot.h"
#include "game/clFlowCourse.h"
#include "game/singleton.h"
#include "game/CreditHud.h"

/* The cup id of course select slot i (each slot has a normal and a mirror row). */
static inline int FlowCourseCup(int i) {
    switch (i) {
    case 0:
        return CUP_YI;
    case 1:
        return CUP_MR;
    case 2:
        return CUP_DN;
    case 3:
        return CUP_DK;
    case 4:
        return CUP_WC;
    case 5:
        return CUP_PC;
    case 6:
        return CUP_KP;
    case 7:
        return CUP_RB;
    default:
        return CUP_MR;
    }
}

namespace course_rows {
#include "game/C8CourseRowsPrivate.h"
}

/* === .data 0x8049B1E0 === */
namespace course_data {
using course_rows::RowLayout;
using course_rows::RowAnimation;
extern "C" {
RowLayout g_courseRowLayouts[18] = {
    {0x19DC, 0x19E0, 0x19DE, 0, 92.0f, 260.0f, 245.0f},
    {0x19DD, 0x19E1, 0x19DF, 0, 158.0f, 168.0f, 188.0f},
    {0x19AC, 0x19B0, 0x19AF, 0, 214.0f, 260.0f, 245.0f},
    {0x19AD, 0x19B1, 0x19AE, 0, 282.0f, 168.0f, 188.0f},
    {0x19D1, 0x19D4, 0x19D2, 0, 336.0f, 260.0f, 245.0f},
    {0x19D0, 0x19D5, 0x19D3, 0, 404.0f, 168.0f, 188.0f},
    {0x1994, 0x1998, 0x1996, 0, 458.0f, 260.0f, 245.0f},
    {0x1995, 0x1999, 0x1997, 0, 526.0f, 168.0f, 188.0f},
    {0x1988, 0x198C, 0x198A, 0, 742.0f, 168.0f, 188.0f},
    {0x1989, 0x198D, 0x198B, 0, 818.0f, 260.0f, 245.0f},
    {0x19B8, 0x19BC, 0x19BA, 0, 874.0f, 168.0f, 188.0f},
    {0x19B9, 0x19BD, 0x19BB, 0, 932.0f, 260.0f, 245.0f},
    {0x19A0, 0x19A4, 0x19A2, 0, 986.0f, 168.0f, 188.0f},
    {0x19A1, 0x19A5, 0x19A3, 0, 1054.0f, 260.0f, 245.0f},
    {0x19C4, 0x19C8, 0x19C6, 0, 1108.0f, 168.0f, 188.0f},
    {0x19C5, 0x19C9, 0x19C7, 0, 1176.0f, 260.0f, 245.0f},
    {0, 0, 0, 0, 0.0f, 0.0f, 0.0f},
    {0, 0, 0, 0, 0.0f, 0.0f, 0.0f}
};
RowAnimation g_courseRowAnims[8] = {
    {0, 1.0f}, {34, 1.0f}, {151, 1.0f}, {152, 1.0f},
    {150, 1.0f}, {364, 0.6f}, {440, 0.6f}, {113, 0.6f}
};
short g_cupMapIds[8][2] = {
    {0x1777, 0x1780}, {0x1778, 0x1781}, {0x1779, 0x1782}, {0x177A, 0x1783},
    {0x177B, 0x1784}, {0x177C, 0x1785}, {0x177D, 0x1786}, {0x177E, 0x1787}
};
}
}

namespace course_sel {
extern "C" {
/* Course select: applies the cup/variant pair at index and loads its course. */
short GetCourseShortIdByCupAndMirror(int cup, int mirror);

}
}
/* SpriteHandle.h takes a ResCtrl *; the course icons are passed as they are
 * (CourseIcon *), so this file keeps a void * view and cannot include
 * SpriteHandle.h (PreloadResource below comes from it too). */
namespace course_update {

/* clFlowCourse::Update, 801CF360..801D0C30 (6352 bytes). */

typedef course_rows::RowLayout CourseLayout;
struct ArrowLayout { float x, y, angle, x2, y2, angle2; };
#include "game/types/clInputInterface.h"
/* Shared constant pool, 8039B990..8039BF3C. The leading three scales and
 * eighteen seven-key XY curves are also read by the course slot helpers.
 * Keeping each table distinct lets MWCC address it from one pooled base. */
extern const float motionCurves[255] = {
        1.0f, 0.7f, 0.9f, 0.0f, 0.0f, 500.0f, 66.66667f,
        1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f,
        66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f, 66.66667f,
        1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f,
        66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f, 66.66667f,
        1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f,
        66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f, 66.66667f,
        1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f,
        66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f, 66.66667f,
        1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f,
        66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f, 66.66667f,
        1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f,
        66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f, 66.66667f,
        1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f,
        66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f, 66.66667f,
        1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f,
        66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f, 66.66667f,
        1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f,
        66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f, 66.66667f,
        1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f,
        66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f, 66.66667f,
        1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f,
        66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f, 66.66667f,
        1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f,
        66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f, 83.333336f,
        1000.0f, 83.333336f, 2000.0f, 83.333336f, 3000.0f, 83.333336f, 4000.0f,
        83.333336f, 5000.0f, 83.333336f, 0.0f, 0.0f, 500.0f, 83.333336f,
        1000.0f, 83.333336f, 2000.0f, 83.333336f, 3000.0f, 83.333336f, 4000.0f,
        83.333336f, 5000.0f, 83.333336f, 0.0f, 0.0f, 500.0f, 83.333336f,
        1000.0f, 83.333336f, 2000.0f, 83.333336f, 3000.0f, 83.333336f, 4000.0f,
        83.333336f, 5000.0f, 83.333336f, 0.0f, 0.0f, 500.0f, 83.333336f,
        1000.0f, 83.333336f, 2000.0f, 83.333336f, 3000.0f, 83.333336f, 4000.0f,
        83.333336f, 5000.0f, 83.333336f, 0.0f, 0.0f, 500.0f, 83.333336f,
        1000.0f, 83.333336f, 2000.0f, 83.333336f, 3000.0f, 83.333336f, 4000.0f,
        83.333336f, 5000.0f, 83.333336f, 0.0f, 0.0f, 500.0f, 83.333336f,
        1000.0f, 83.333336f, 2000.0f, 83.333336f, 3000.0f, 83.333336f, 4000.0f,
        83.333336f, 5000.0f, 83.333336f,
    };
static const float iconOffsets[4][2] = { { -28.0f, -28.0f }, { 28.0f, -28.0f }, { -28.0f, 28.0f }, { 28.0f, 28.0f } };
static const short animIds[8] = { 6511, 6512, 6513, 6514, 6515, 6516, 6517, 6518 };
static const ArrowLayout courseArrows[16] = {
        { 0.0f, 0.0f, 0.0f, 145.0f, 185.0f, -50.0f },
        { 115.0f, 225.0f, 130.0f, 205.0f, 225.0f, 50.0f },
        { 170.0f, 185.0f, -130.0f, 260.0f, 185.0f, -50.0f },
        { 240.0f, 225.0f, 130.0f, 330.0f, 225.0f, 50.0f },
        { 295.0f, 185.0f, -130.0f, 385.0f, 185.0f, -50.0f },
        { 365.0f, 225.0f, 130.0f, 455.0f, 225.0f, 50.0f },
        { 420.0f, 185.0f, -130.0f, 510.0f, 185.0f, -50.0f },
        { 490.0f, 225.0f, 130.0f, 580.0f, 225.0f, 50.0f },
        { 60.0f, 225.0f, 130.0f, 150.0f, 225.0f, 50.0f },
        { 134.0f, 185.0f, -130.0f, 224.0f, 185.0f, -50.0f },
        { 192.0f, 225.0f, 130.0f, 282.0f, 225.0f, 50.0f },
        { 248.0f, 185.0f, -130.0f, 338.0f, 185.0f, -50.0f },
        { 284.0f, 225.0f, 130.0f, 394.0f, 225.0f, 50.0f },
        { 372.0f, 185.0f, -130.0f, 460.0f, 185.0f, -50.0f },
        { 426.0f, 225.0f, 130.0f, 516.0f, 225.0f, 50.0f },
        { 492.0f, 185.0f, -130.0f, 0.0f, 0.0f, 0.0f },
    };

using course_data::g_courseRowLayouts;
/* This block is inside namespace course_update: the later sections of the
 * merged file take these names from it with using-declarations
 * (using course_update::g_playerData, ...), so they are declared here and
 * not through the headers, which a namespace cannot include. */
extern "C" {
extern short g_cupMapIds[][2];
extern int g_gameMode, g_roundIndex, g_localPcbRole, g_syncCupId;
extern signed char g_flowHintFade, g_flowHintVariant;
extern PlayerData g_playerData;
short GetCourseShortIdByCupAndMirror(int cup, int round);
/* (still course_update's block; see the note above) */
int SetCourseParams(int cup, int longRound, int variant, int reverse);
void SetSyncTarget(int);
bool IsSyncReached(void);
int GetDisplayBufferIndex(void);
}

static inline clMenuInput *CourseInput() {
    return teSingleton<clMenuInput>::GetInstance();
}

static inline void SetSpritePosition(Sprite *sprite, float x, float y) {
    sprite->x = x;
    sprite->y = y;
}

static inline void SetWhiteAlpha(ResCtrl *ctrl, float a) {
    unsigned char alpha = (unsigned char)(int)(255.0f*a);
    ctrl->SetColor(0xFFFFFF00u|alpha);
}

static inline void UpdatePreview(clFlowCourse *self, int selection) {
    int cup = selection / 2;
    *self->mapIdA = g_cupMapIds[cup][0];
    *self->mapIdB = g_cupMapIds[cup][1];
    self->preview.Clear();
    self->preview.resId = GetCourseShortIdByCupAndMirror(FlowCourseCup(cup), selection % 2);
    self->preview.Show(265.0f, 388.0f, 1.0f);
}
static inline void UpdateArrows(clFlowCourse *self, const ArrowLayout *arrows) {
    self->prevArrowShown = 0;
    if (self->prevArrow) {
        float y;
        float x = arrows[self->selection].x;
        y = arrows[self->selection].y;
        SetSpritePosition(self->prevArrow, x, y);
        self->prevArrow->rot = arrows[self->selection].angle;
        if (self->selection != 0) self->prevArrowShown = 1;
    }
    self->nextArrowShown = 0;
    if (self->nextArrow) {
        float y;
        float x = arrows[self->selection].x2;
        y = arrows[self->selection].y2;
        SetSpritePosition(self->nextArrow, x, y);
        self->nextArrow->rot = arrows[self->selection].angle2;
        if (self->selection != 15) self->nextArrowShown = 1;
        if (self->firstHalfOnly == 1 && self->selection == 7) self->nextArrowShown = 0;
    }
}
static inline void ActivatePulse(CoursePulse *p) {
    if ( (p->active != 1 || p->flag != 0)) {
        p->active = 1; p->flag = 0; p->timer = 0;
    }
}
static inline void DeactivatePulse(CoursePulse *p) {
    if (p->active != 0 && p->flag != 1) {
        p->flag = 1; p->timer = 0;
    }
}
static inline void ShowPulse(CoursePulse *p) { if (p) ActivatePulse(p); }
static inline void HidePulse(CoursePulse *p) { if (p) DeactivatePulse(p); }
static inline float PulseAlpha(CoursePulse *p) {
    if (p->flag == 0) return (float)p->timer / 8.0f;
    return 1.0f - (float)p->timer / 8.0f;
}
static inline void SetupExitSprites(clFlowCourse *self) {
    if (self->left) self->left->SetupAnim(0x23, 1, 0);
    if (self->right) self->right->SetupAnim(0x26, 1, 0);
    if (self->cupName) {
        self->cupName->SetupAnim(0x83, 1, 0);
        self->cupName->SetAnimParam(0x1970, animIds[self->selection / 2]);
    }
}

}

/* 801D0C30..801D1800 share an exception table in reverse function order. */

#include "game/types/CourseData.h"
extern "C" {
extern int g_gameMode, g_cupId, g_roundIndex, g_longRoundFlag; extern enum CcClass g_ccClass;
#include "game/PCBCheck.h"
#include "game/Debug.h"
/* from SpriteHandle.h, which this file cannot include (see the note at the top) */
unsigned char PreloadResource(int id);
#include "game/clGame.h"
#include "game/CourseUiTables.h"
#include "game/types/teSingleton.h"
#include "game/types/clMenuInput.h"
#include "game/MenuInputEnable.h"
}

static inline void FlowSetSpritePosition(Sprite *sprite, float x, float y) {
    sprite->x = x;
    sprite->y = y;
}

inline CoursePulse::CoursePulse() {
    active = 0;
    flag = 0;
    timer = 0;
    sprite = new Sprite(0x9E, 1, 394.0f, 394.0f, 1.0f, 1.0f, 0.0f, 0.0f);
}
inline CourseIcon::CourseIcon(int n) {
    layer = 5;
    index = n;
    ctrl.resId = (short)(index + RES_VS_ID_ICON_1);
    ctrl.Show(-300.0f, -300.0f, 1.0f);
    ctrl.SetColor(0xFFFFFF00);
}
inline CourseBanner::CourseBanner() : state(STATE_HIDDEN), timer(0) {
    main.mode = RESCTRL_TEV_COLOR;
    main.width = 640.0f;
    main.height = 480.0f;
    main.Show(320.0f, 240.0f, 1.0f);
    labels[0].resId = RES_VS_WAIT_BAR;
    labels[0].Show(320.0f, 240.0f, 1.0f);
    labels[1].resId = 0x1B13;
    labels[1].Show(320.0f, 232.0f, 1.0f);
    main.SetColor(0);
    labels[0].SetColor(0xFFFFFF00);
    labels[1].SetColor(0xFFFFFF00);
}

static inline int FadeAlpha(int timer) {
    return (int)(255.0f * ((float)timer / 5.0f));
}
static inline int FadeOutAlpha(int timer) {
    return (int)(255.0f * (1.0f - (float)timer / 5.0f));
}
/* With -inline deferred CW generates the functions at the end of the TU in
 * reverse source order, so they are defined here from last to first. */
extern "C" int FlowCourse_GetCup(int i) {
    return FlowCourseCup(i);
}

/* The repeated sprite arguments are float literals: a named constant read
 * twice is merged before the arguments are ordered, a literal is not. */
clFlowCourse::clFlowCourse() {
    int cup;
    int sel;
    int i;
    short(*mapIds)[2];
    SpriteSystem_EnsureInit();
    if (!PCBComm_PackAndTriggerCardSnapshot()) {
        DebugPrintf("Send card error!!  - %s %d\n", "flow_course.cpp", 0xA1);
    }
    for (i = 0; i < 9; i++) {
        PreloadResource(course_data::g_courseRowLayouts[i].a);
        PreloadResource(course_data::g_courseRowLayouts[i].a + 6);
    }
    PreloadResource(RES_ROUND_BANNER_YOSHI);
    PreloadResource(RES_ROUND_BANNER_GLOW);
    PreloadResource(RES_CUPSEL_ICON_YOSHI);
    PreloadResource(RES_CUPSEL_ICON_GLOW);
    PreloadResource(RES_COURSESEL_BG_E);
    PreloadResource(RES_COURSESEL_BG_E_GLOW);
    PreloadResource(RES_COURSESEL_BG_H);
    PreloadResource(RES_COURSESEL_BG_H_GLOW);
    PreloadResource(RES_REVERSE_ICON);
    PreloadResource(RES_REVERSE_ICON_GLOW);
    PreloadResource(RES_RING_GLOW);
    PreloadResource(RES_JOU_PEDALS_0);
    PreloadResource(RES_JOU_PEDALS_GLOW);
    PreloadResource(RES_VS_ID_ICON_1);
    PreloadResource(RES_VS_ID_ICON_GLOW);
    PreloadResource(RES_VS_WAIT_BAR);
    PreloadResource(RES_VS_WAIT_BAR_GLOW);
    if (g_gameMode == GAMEMODE_TA) {
        SetSyncTarget(FLOW_COURSE);
    } else {
        SetSyncTarget(FLOW_COURSE_BT);
    }
    for (int i = 0; i < 18; i++) {
        slots[i].sprite = 0;
        slots[i].state = ROW_NONE;
    }
    decided = 0;
    selection = 0;
    reverse = 0;
    nextFlow = -1;
    state = STATE_INTRO;
    advance = 0;
    timer = 0;
    scrollX = 0.0f;
    left = new Sprite(0x24, 1, 0);
    right = new Sprite(0x27, 1, 0);
    cupName = 0;
    exiting = 0;
    pageHintA = 0;
    pageHintB = 0;
    selected = 0;
    centerSelected = 0;
    firstHalfOnly = 0;
    timeLeft = 20.0f;
    FlowSetSpritePosition(left, 320.0f, 213.0f);
    FlowSetSpritePosition(right, 960.0f, 213.0f);
    map = new Sprite(0x17F, 1, 92.0f, 383.0f, 0.6f, 0.6f, 0.0f, 0.0f);
    mapIdA = map->FindParam(0x1777);
    mapIdB = map->FindParam(0x1780);
    sel = selection;
    cup = sel / 2;
    mapIds = course_data::g_cupMapIds;
    *mapIdA = mapIds[cup][0];
    *mapIdB = mapIds[cup][1];
    preview.Clear();
    preview.resId = GetCourseShortIdByCupAndMirror(FlowCourseCup(cup), sel % 2);
    preview.Show(265.0f, 388.0f, 1.0f);
    preview.SetColor(0xFFFFFF00);
    leftFrame = new Sprite(0x16E, 1, 310.0f, 215.0f, 1.0f, 1.0f, 0.0f, 0.0f);
    rightFrame = new Sprite(0x170, 1, 960.0f, 215.0f, 1.0f, 1.0f, 0.0f, 1.0f);
    pulse = new CoursePulse;
    pulse->sprite->x = 418.0f;
    pulse->sprite->layer = 5;
    prevArrow = new Sprite(0x9C, 1, 0.0f, 0.0f, 0.7f, 0.7f, 0.0f, 1.0f);
    nextArrow = new Sprite(0x9C, 1, 0.0f, 0.0f, 0.7f, 0.7f, 0.0f, 1.0f);
    prevArrowShown = 0;
    nextArrowShown = 0;
    for (int i = 0; i < 4; i++) {
        icons[i] = new CourseIcon(i);
    }
    banner = new CourseBanner;
    if (g_ccClass == CCCLASS_50 && g_gameMode == GAMEMODE_VS) {
        firstHalfOnly = 1;
    }
    if (teSingleton<clMenuInput>::GetInstance()) {
        MenuInput_SetEnabled(1);
    }
    FlowTimer_Set(-1.0f);
    FlowGuide_Open(0x1AE5);
    InitBGM();
    SetupBgSprites(1);
    g_syncCupId = 0;
    InitRumbleController(1);
}

/* g_roundIndex is the round of the cup (0 or 1) plus one of these. The
 * conditional below has this enum type: the compiler turns an int
 * `reverse ? 4 : 0` into a mask, and leaves an enum one as a branch
 * (docs/thread_tips.md). */
enum RoundBase { ROUND_BASE_NORMAL = 0, ROUND_BASE_REVERSE = 4 };

clFlowCourse::~clFlowCourse() {
    DestroyRumbleController();
    if (teSingleton<clMenuInput>::GetInstance()) {
        MenuInput_SetEnabled(0);
    }
    FlowTimer_Set(-1.0f);
    if (g_gameMode == GAMEMODE_VS) {
        g_syncCupId = selected;
        g_cupId = FlowCourseCup(selected / 2);
        SetReverseRoundFlag(reverse);
        g_roundIndex = selected % 2 + (!reverse ? ROUND_BASE_NORMAL : ROUND_BASE_REVERSE);
        g_longRoundFlag = selected % 2;
    }
    for (int i = 0; i < 4; ++i) {
        delete icons[i];
    }
    delete banner;
    delete prevArrow;
    delete nextArrow;
    delete pulse;
    delete map;
    delete leftFrame;
    delete rightFrame;
    delete left;
    delete right;
    delete cupName;
    delete pageHintA;
    delete pageHintB;
    for (int i = 0; i < 18; ++i) {
        delete slots[i].sprite;
    }
    FlowGuide_Close();
    SpriteSystem_ReleaseResources();
}

namespace course_update {
static inline bool HasRole(const PcbLinkSlot *slot, int role) { return slot->hdr.bytes.head.role == role; }
static inline CourseLayout *PeerCourse(const PcbLinkSlot *slot, int *out) {
    int selected = slot->info.round.round;
    *out = selected;
    return &g_courseRowLayouts[selected];
}

static inline float ShowPeerIcon(CourseIcon &icon, const CourseLayout &row, float x) {
    float alpha = 1.0f;
    icon.ctrl.Show(x + iconOffsets[icon.index][0], row.y + iconOffsets[icon.index][1], alpha);
    return alpha;
}
void UpdateRemoteIcons(clFlowCourse *self, float &pageX);

}
#include "game/clFlowCourseBanner.h"
void TickDecision(clFlowCourse *self);
int clFlowCourse::Update() {
    using course_update::CourseLayout;
    using course_update::g_playerData;
    using course_update::g_flowHintVariant;
    using course_update::g_flowHintFade;
    using course_update::animIds;
    using course_update::courseArrows;
    using course_update::g_courseRowLayouts;
    using course_update::SetCourseParams;
    using course_update::IsSyncReached;
    using course_update::CourseInput;
    using course_update::SetSpritePosition;
    using course_update::SetWhiteAlpha;
    using course_update::UpdatePreview;
    using course_update::UpdateArrows;
    using course_update::ActivatePulse;
    using course_update::DeactivatePulse;
    using course_update::ShowPulse;
    using course_update::HidePulse;
    using course_update::PulseAlpha;
    using course_update::SetupExitSprites;
    using course_update::UpdateRemoteIcons;
    RumbleUpdate();
    if (this->advance) {
        this->state++;
        this->advance = 0;
    }
    this->timer++;
    switch (this->state) {
    case clFlowCourse::STATE_INTRO:
        if (this->timer == 1) {
            this->SetRowState(0, ROW_APPEAR);
        }
        if (this->timer == 6) {
            this->SetRowState(1, ROW_APPEAR);
        }
        if (this->timer == 10) {
            this->SetRowState(2, ROW_APPEAR);
        }
        if (this->timer == 14) {
            this->SetRowState(3, ROW_APPEAR);
        }
        if (this->timer == 18) {
            this->SetRowState(4, ROW_APPEAR);
        }
        if (this->timer == 22) {
            this->SetRowState(5, ROW_APPEAR);
        }
        if (this->timer == 26) {
            this->SetRowState(6, ROW_APPEAR);
        }
        if (this->timer == 30) {
            this->SetRowState(7, ROW_APPEAR);
        }
        if (this->timer == 25) {
            this->cupName = new Sprite(0x84, 0, 320.0f, 386.0f, 1.0f, 1.0f, 0.0f, 1.0f);
            this->cupName->SetAnimParam(0x1970, RES_ROUND_BANNER_YOSHI);
        }
        if (this->timer >= 54) {
            float a = (float)(this->timer - 50) / 10.0f;
            this->map->alpha = a;
            this->leftFrame->alpha = a;
            this->rightFrame->alpha = a;
            SetWhiteAlpha(&this->preview, a);
        }
        if (this->timer == 60) {
            FlowTimer_Set(this->timeLeft);
            g_flowHintFade = 1;
            g_flowHintVariant = 0;
            UpdateArrows(this, courseArrows);
            this->SetRowState(0, ROW_SELECTED);
            for (int i = 1; i < 8; i++) {
                this->SetRowState(i, ROW_UNSELECTED);
            }
            for (int i = 8; i < 16; i++) {
                this->SetRowState(i, ROW_IDLE);
            }
            this->pageHintA = new Sprite(0x25, 1, 585.0f, 280.0f, 1.0f, 1.0f, 0.0f, 1.0f);
            this->pageHintB = new Sprite(0x28, 1, 704.0f, 280.0f, 1.0f, 1.0f, 0.0f, 1.0f);
            this->advance = 1;
            SetRumbleOutput(0, 1);
            SetRumbleOutput(1, 1);
            if (this->firstHalfOnly) {
                this->pageHintA->alpha = 0.0f;
                this->pageHintB->alpha = 0.0f;
            }
        }
        break;
    case clFlowCourse::STATE_SELECT: {
        int previous = this->selection;
        if (CourseInput()) {
            clMenuInput *in = CourseInput();
            this->selection += in->dir;
            if (this->selection > 15) {
                this->selection = 15;
            }
            if (this->selection < 0) {
                this->selection = 0;
            }
            if (this->firstHalfOnly && this->selection > 7) {
                this->selection = 7;
            }
        }
        if (previous != this->selection) {
            this->SetRowState(previous, ROW_UNSELECTED);
            this->SetRowState(this->selection, ROW_SELECTED);
            UpdatePreview(this, this->selection);
            UpdateArrows(this, courseArrows);
            if (previous == 7 && this->selection == 8) {
                this->state = clFlowCourse::STATE_SCROLL_NEXT;
                this->timer = 0;
                this->prevArrowShown = 0;
                this->nextArrowShown = 0;
            }
            if (previous == 8 && this->selection == 7) {
                this->state = clFlowCourse::STATE_SCROLL_PREV;
                this->timer = 0;
                this->prevArrowShown = 0;
                this->nextArrowShown = 0;
            }
            if (this->cupName) {
                delete this->cupName;
                this->cupName = new Sprite(0x1BF, 0, 0);
                this->cupName->SetAnimParam(0x1970, animIds[this->selection / 2]);
                this->cupName->Preload();
                SetSpritePosition(this->cupName, 320.0f, 386.0f);
                this->cupName->SetFlag(1);
            }
            PlaySelectChangeSE();
            g_syncCupId = this->selection;
        }
        if (GetInputManager()->GetPlayer(0)->GetHeld(0x400)) {
            this->reverse = 1;
            ShowPulse(this->pulse);
        } else {
            this->reverse = 0;
            HidePulse(this->pulse);
        }
        int next = this->nextFlow;
        switch (next) {
        case -1: {
            TickDecision(this);
            next = this->nextFlow;
            break;
        }
        default:
            break;
        }
        if (next != -1 || this->decided) {
            this->SetRowState(this->selection, ROW_CHOSEN);
            delete this->pageHintA;
            delete this->pageHintB;
            this->pageHintA = 0;
            this->pageHintB = 0;
            this->timer = 0;
            if (g_gameMode == GAMEMODE_VS) {
                CourseBanner *banner = this->banner;
                if (banner->state == CourseBanner::STATE_HIDDEN) {
                    banner->state = CourseBanner::STATE_FADE_IN;
                    banner->timer = 0;
                }
                this->advance = 1;
            } else {
                this->state = clFlowCourse::STATE_DECIDED;
                for (int i = 0; i < 18; i++) {
                    if (i != this->selection) {
                        this->SetRowState(i, ROW_DISMISS);
                    }
                }
            }
        }
        break;
    }
    case clFlowCourse::STATE_VS_SYNC:
        SetSyncTarget(FLOW_COURSE_BT + 1);
        if (IsSyncReached()) {
            if (g_playerData.cardUse) {
                this->nextFlow = FLOW_ITEM;
            } else {
                this->nextFlow = FLOW_ROULETTE;
            }
            CourseBanner *banner = this->banner;
            if (banner->state == CourseBanner::STATE_FADE_IN || banner->state == CourseBanner::STATE_SHOWN) {
                banner->state = CourseBanner::STATE_FADE_OUT;
                banner->timer = 0;
            }
        }
        if (this->nextFlow != -1) {
            this->selected = PCB_CHOICE_TRACK(SyncSlot_GetRecv()->choice.value);
            this->reverse = SyncSlot_GetRecv()->choice.bytes.option;
            CoursePulse *pulse = this->pulse;
            if (pulse) {
                if (this->reverse == 0) {
                    DeactivatePulse(pulse);
                } else {
                    ActivatePulse(pulse);
                }
            }
            UpdatePreview(this, this->selected);
            this->timer = 0;
            this->advance = 1;
        }
        break;
    case clFlowCourse::STATE_VS_SHOW_PICK:
        if (this->timer < 5) {
            break;
        }
        if (this->timer == 5) {
            for (int i = 0; i < 18; i++) {
                if (i != this->selected) {
                    this->SetRowState(i, ROW_DISMISS);
                }
            }
            this->SetRowState(this->selected, ROW_CHOSEN);
        }
        if (this->timer <= 10) {
            float a = 1.0f - (float)(this->timer - 5) / 5.0f;
            this->leftFrame->alpha = a;
            this->rightFrame->alpha = a;
        }
        if (this->timer < 20) {
            break;
        }
        if (this->timer <= 30) {
            float t = (float)(this->timer - 20) / 10.0f;
            float y =
                g_courseRowLayouts[this->selected].y + t * (218.0f - g_courseRowLayouts[this->selected].y);
            float x;
            if (this->selection > 8) {
                float from = g_courseRowLayouts[this->selected].x - 640.0f;
                x = from + t * (320.0f - from);
            } else {
                x = g_courseRowLayouts[this->selected].x +
                    t * (320.0f - g_courseRowLayouts[this->selected].x);
            }
            SetSpritePosition(this->slots[this->selected].sprite, x, y);
        }
        if (this->timer == 30) {
            this->centerSelected = 1;
        }
        if (this->timer == 120) {
            this->SetRowState(this->selected, ROW_LEAVE);
            SetupExitSprites(this);
            this->exiting = 1;
            this->timer = 0;
            this->state = clFlowCourse::STATE_EXIT;
        }
        break;
    case clFlowCourse::STATE_DECIDED:
        if (this->timer <= 5 && this->leftFrame->alpha > 0.0f) {
            float a = 1.0f - (float)this->timer / 5.0f;
            this->leftFrame->alpha = a;
            this->rightFrame->alpha = a;
        }
        if (this->timer > 42) {
            this->SetRowState(this->selection, ROW_LEAVE);
            SetupExitSprites(this);
            this->exiting = 1;
            this->advance = 1;
            this->timer = 0;
        }
        break;
    case clFlowCourse::STATE_EXIT:
        if (this->timer <= 5) {
            float a = 1.0f - (float)this->timer / 5.0f;
            this->map->alpha = a;
            SetWhiteAlpha(&this->preview, a);
            HidePulse(this->pulse);
        }
        if (this->timer >= 30) {
            SetRumbleOutput(0, 0);
            SetRumbleOutput(1, 0);
            return this->nextFlow;
        }
        break;
    case clFlowCourse::STATE_SCROLL_NEXT:
        this->scrollX = -(32.0f * (float)this->timer);
        {
            Sprite *sprite;
            CourseLayout *row;
            int i;
            for (i = 0; i < 18; ++i) {
                sprite = this->slots[i].sprite;
                row = &g_courseRowLayouts[i];
                if (sprite) {
                    sprite->x = this->scrollX + row->x;
                }
            }
        }
        if (this->leftFrame) {
            this->leftFrame->x = 310.0f + this->scrollX;
        }
        if (this->rightFrame) {
            this->rightFrame->x = 960.0f + this->scrollX;
        }
        if (this->timer >= 20) {
            this->state = clFlowCourse::STATE_SELECT;
            UpdateArrows(this, courseArrows);
        }
        break;
    case clFlowCourse::STATE_SCROLL_PREV:
        this->scrollX = 32.0f * (float)this->timer + (-640.0f);
        {
            Sprite *sprite;
            CourseLayout *row;
            int i;
            for (i = 0; i < 18; ++i) {
                sprite = this->slots[i].sprite;
                row = &g_courseRowLayouts[i];
                if (sprite) {
                    sprite->x = this->scrollX + row->x;
                }
            }
        }
        if (this->leftFrame) {
            this->leftFrame->x = 310.0f + this->scrollX;
        }
        if (this->rightFrame) {
            this->rightFrame->x = 960.0f + this->scrollX;
        }
        if (this->timer >= 20) {
            this->state = clFlowCourse::STATE_SELECT;
            UpdateArrows(this, courseArrows);
        }
        break;
    }
    if (this->left) {
        if (!this->left->AdvanceAnim(0.0165f) && !this->exiting) {
            this->left->SetupAnim(0x16D, 1, 0);
            this->left->SetFlag(1);
        }
        SetSpritePosition(this->left, 320.0f + this->scrollX, 213.0f);
    }
    if (this->right) {
        if (!this->right->AdvanceAnim(0.0165f) && !this->exiting) {
            this->right->SetupAnim(0x16F, 1, 0);
            this->right->SetFlag(1);
        }
        SetSpritePosition(this->right, 960.0f + this->scrollX, 213.0f);
    }
    if (this->cupName && !this->cupName->AdvanceAnim(0.0165f) && !this->exiting) {
        this->cupName->SetupAnim(0x1BF, 0, 0);
        this->cupName->SetAnimParam(0x1970, RES_ROUND_BANNER_YOSHI);
        this->cupName->Preload();
        this->cupName->SetFlag(1);
    }
    if (this->pageHintA) {
        this->pageHintA->AdvanceAnim(0.0165f);
        this->pageHintA->x = 585.0f + this->scrollX;
    }
    if (this->pageHintB) {
        this->pageHintB->AdvanceAnim(0.0165f);
        this->pageHintB->x = 704.0f + this->scrollX;
    }
    if (this->leftFrame) {
        this->leftFrame->AdvanceAnim(0.0165f);
    }
    if (this->rightFrame) {
        this->rightFrame->AdvanceAnim(0.0165f);
    }
    if (this->map) {
        this->map->AdvanceAnim(0.0165f);
    }
    CoursePulse *p = this->pulse;
    if (p && p->active) {
        if (p->timer <= 8) {
            p->sprite->alpha = PulseAlpha(p);
            if (p->timer++ == 8 && p->flag) {
                p->active = 0;
                p->flag = 0;
            }
        }
        p->sprite->AdvanceAnim(0.0165f);
    }
    if (this->prevArrow) {
        this->prevArrow->AdvanceAnim(0.0165f);
    }
    if (this->nextArrow) {
        this->nextArrow->AdvanceAnim(0.0165f);
    }
    for (int i = 0; i < 18; i++) {
        this->AdvanceRow(i);
    }
    if (this->centerSelected == 1 && this->slots[this->selected].sprite) {
        SetSpritePosition(this->slots[this->selected].sprite, 320.0f, 218.0f);
    }
    if (g_gameMode == GAMEMODE_VS) {
        float pageX;
        UpdateRemoteIcons(this, pageX);
        if (this->banner) {
            CourseBanner_Update(this->banner);
        }
    }
    return -1;
}

/* The decision countdown of the selecting state. An ordinary function
 * defined behind Update: its literals (1/60, -1) are numbered ahead of
 * Update's, as in the target; inlined into Update, the copy is dropped by
 * the linker. ASSUMED name. */
void TickDecision(clFlowCourse *self) {
    using course_update::CourseLayout;
    using course_update::g_playerData;
    using course_update::g_flowHintVariant;
    using course_update::g_flowHintFade;
    using course_update::animIds;
    using course_update::courseArrows;
    using course_update::g_courseRowLayouts;
    using course_update::SetCourseParams;
    using course_update::IsSyncReached;
    using course_update::CourseInput;
    using course_update::SetSpritePosition;
    using course_update::SetWhiteAlpha;
    using course_update::UpdatePreview;
    using course_update::UpdateArrows;
    using course_update::ActivatePulse;
    using course_update::DeactivatePulse;
    using course_update::ShowPulse;
    using course_update::HidePulse;
    using course_update::PulseAlpha;
    using course_update::SetupExitSprites;
    using course_update::UpdateRemoteIcons;
    self->timeLeft -= 0.016666668f;
    GetInputManager()->GetPlayer(0);
    if (CourseInput()->held == 1 || self->timeLeft < 0.0f) {
        SetRumbleMode(0, RUMBLE_FLASH, 1);
        if (CourseInput()) {
            clMenuInput *input = CourseInput();
            input->enabled = 0;
            input->held = 0;
            input->edge = 0;
        }
        CourseSelectEntry *params = GetCourseSelectEntry(self->selection);
        g_syncCupId = self->selection;
        SetCourseParams(params->cup, params->longRound, params->variant, self->reverse);
        g_roundIndex = self->selection % 2 + (!self->reverse ? ROUND_BASE_NORMAL : ROUND_BASE_REVERSE);
        if (g_gameMode == GAMEMODE_TA) {
            self->nextFlow = FLOW_TA_PLEASE;
        } else {
            self->decided = 1;
        }
        self->timeLeft = -1.0f;
        PlayDecideSE();
        g_flowHintFade = -1;
        self->prevArrowShown = 0;
        self->nextArrowShown = 0;
    }
    FlowTimer_Set(self->timeLeft);
}

void clFlowCourse::Draw() {
    CourseBanner *b;
    int i;
    int j;

    if (left != 0) {
        left->Draw();
    }
    if (right != 0) {
        right->Draw();
    }
    if (cupName != 0) {
        cupName->Draw();
    }
    if (pageHintA != 0) {
        pageHintA->Draw();
    }
    if (pageHintB != 0) {
        pageHintB->Draw();
    }
    if (map != 0) {
        map->Draw();
    }
    if (leftFrame != 0) {
        leftFrame->Draw();
    }
    if (rightFrame != 0) {
        rightFrame->Draw();
    }
    preview.DrawOnce(5);
    if (pulse != 0 && pulse->active) {
        pulse->sprite->Draw();
    }
    for (i = 0; i < 18; i++) {
        if (i != selection && slots[i].sprite != 0) {
            slots[i].sprite->Draw();
        }
    }
    if (slots[selection].sprite != 0) {
        slots[selection].sprite->Draw();
    }
    if (prevArrow != 0 && prevArrowShown) {
        prevArrow->Draw();
    }
    if (nextArrow != 0 && nextArrowShown) {
        nextArrow->Draw();
    }
    if (g_gameMode == GAMEMODE_VS) {
        for (j = 0; j < 4; j++) {
            icons[j]->ctrl.DrawOnce(icons[j]->layer);
        }
        b = banner;
        if (b != 0 && b->state != CourseBanner::STATE_HIDDEN) {
            b->main.DrawOnce(6);
            b->labels[0].DrawOnce(6);
            b->labels[1].DrawOnce(6);
        }
    }
}
int clFlowCourse::SetRowState(int index, int state) {
    using course_rows::RowAnimation;
    using course_rows::RowLayout;
    using course_rows::g_courseRowAnims;
    using course_rows::g_courseRowLayouts;
    using course_rows::SetRowScale;
    CourseSlot *row = &slots[index];
    if (state != ROW_IDLE) {
        if (state == ROW_APPEAR) {
            if (row->state != ROW_NONE) {
                return 0;
            }
        } else {
            if (row->state == ROW_NONE) {
                return 0;
            }
        }
    }
    row->state = state;
    switch (state) {
    case ROW_APPEAR: {
        RowAnimation *animations = g_courseRowAnims;
        RowLayout *layout = &g_courseRowLayouts[index];
        if (!row->sprite) {
            row->sprite = new Sprite(animations[1].resource, 0, 0);
        } else {
            row->sprite->SetupAnim(animations[1].resource, 0, 0);
        }
        row->sprite->SetAnimParam(RES_COURSE_THUMB_MARIO_BEACH, layout->a);
        row->sprite->SetAnimParam(RES_COURSE_MAP_MARIO_BEACH, layout->b);
        row->sprite->SetAnimParam(RES_COURSE_NAME_MARIO_BEACH, layout->c);
        row->sprite->Preload();
        SetRowScale(row->sprite, animations[1].scale);
        row->sprite->SetPos(layout->x + scrollX, layout->y);
        break;
    }
    case ROW_SELECTED: {
        RowAnimation *animations = g_courseRowAnims;
        RowLayout *layout = &g_courseRowLayouts[index];
        if (!row->sprite) {
            row->sprite = new Sprite(animations[2].resource, 0, 0);
        } else {
            row->sprite->SetupAnim(animations[2].resource, 0, 0);
        }
        row->sprite->SetAnimParam(RES_COURSE_THUMB_MARIO_BEACH, layout->a);
        row->sprite->SetAnimParam(RES_COURSE_MAP_MARIO_BEACH, layout->b);
        row->sprite->SetAnimParam(RES_COURSE_NAME_MARIO_BEACH, layout->c);
        row->sprite->Preload();
        SetRowScale(row->sprite, animations[2].scale);
        row->sprite->SetPos(layout->x + scrollX, layout->alternateY);
        row->sprite->SetFlag(1);
        break;
    }
    case ROW_CHOSEN: {
        RowAnimation *animations = g_courseRowAnims;
        RowLayout *layout = &g_courseRowLayouts[index];
        if (!row->sprite) {
            row->sprite = new Sprite(animations[3].resource, 0, 0);
        } else {
            row->sprite->SetupAnim(animations[3].resource, 0, 0);
        }
        row->sprite->SetAnimParam(RES_COURSE_THUMB_MARIO_BEACH, layout->a);
        row->sprite->SetAnimParam(RES_COURSE_MAP_MARIO_BEACH, layout->b);
        row->sprite->SetAnimParam(RES_COURSE_NAME_MARIO_BEACH, layout->c);
        row->sprite->Preload();
        SetRowScale(row->sprite, animations[3].scale);
        row->sprite->SetPos(layout->x + scrollX, layout->alternateY);
        break;
    }
    case ROW_LEAVE: {
        RowAnimation *animations = g_courseRowAnims;
        RowLayout *layout = &g_courseRowLayouts[index];
        if (!row->sprite) {
            row->sprite = new Sprite(animations[4].resource, 0, 0);
        } else {
            row->sprite->SetupAnim(animations[4].resource, 0, 0);
        }
        row->sprite->SetAnimParam(RES_COURSE_THUMB_MARIO_BEACH, layout->a);
        row->sprite->SetAnimParam(RES_COURSE_MAP_MARIO_BEACH, layout->b);
        row->sprite->SetAnimParam(RES_COURSE_NAME_MARIO_BEACH, layout->c);
        row->sprite->Preload();
        SetRowScale(row->sprite, animations[4].scale);
        row->sprite->SetPos(layout->x + scrollX, layout->alternateY);
        break;
    }
    case ROW_IDLE: {
        RowAnimation *animations = g_courseRowAnims;
        RowLayout *layout = &g_courseRowLayouts[index];
        if (!row->sprite) {
            row->sprite = new Sprite(animations[5].resource, 0, 0);
        } else {
            row->sprite->SetupAnim(animations[5].resource, 0, 0);
        }
        row->sprite->SetAnimParam(RES_COURSE_THUMB_MARIO_BEACH, layout->a);
        row->sprite->SetAnimParam(RES_COURSE_MAP_MARIO_BEACH, layout->b);
        row->sprite->SetAnimParam(RES_COURSE_NAME_MARIO_BEACH, layout->c);
        row->sprite->Preload();
        SetRowScale(row->sprite, animations[5].scale);
        row->sprite->SetPos(layout->x + scrollX, layout->y);
        row->sprite->SetFlag(1);
        break;
    }
    case ROW_UNSELECTED: {
        RowAnimation *animations = g_courseRowAnims;
        RowLayout *layout = &g_courseRowLayouts[index];
        if (!row->sprite) {
            row->sprite = new Sprite(animations[6].resource, 0, 0);
        } else {
            row->sprite->SetupAnim(animations[6].resource, 0, 0);
        }
        row->sprite->SetAnimParam(RES_COURSE_THUMB_MARIO_BEACH, layout->a);
        row->sprite->SetAnimParam(RES_COURSE_MAP_MARIO_BEACH, layout->b);
        row->sprite->SetAnimParam(RES_COURSE_NAME_MARIO_BEACH, layout->c);
        row->sprite->Preload();
        SetRowScale(row->sprite, animations[6].scale);
        row->sprite->SetPos(layout->x + scrollX, layout->y);
        row->sprite->SetFlag(1);
        break;
    }
    case ROW_DISMISS: {
        RowAnimation *animations = g_courseRowAnims;
        RowLayout *layout = &g_courseRowLayouts[index];
        if (!row->sprite) {
            row->sprite = new Sprite(animations[7].resource, 0, 0);
        } else {
            row->sprite->SetupAnim(animations[7].resource, 0, 0);
        }
        row->sprite->SetAnimParam(RES_COURSE_THUMB_MARIO_BEACH, layout->a);
        row->sprite->SetAnimParam(RES_COURSE_MAP_MARIO_BEACH, layout->b);
        row->sprite->SetAnimParam(RES_COURSE_NAME_MARIO_BEACH, layout->c);
        row->sprite->Preload();
        SetRowScale(row->sprite, animations[7].scale);
        row->sprite->SetPos(layout->x + scrollX, layout->y);
        break;
    }
    }
    return 1;
}

int clFlowCourse::AdvanceRow(int index) {
    using course_rows::RowAnimation;
    using course_rows::RowLayout;
    using course_rows::g_courseRowAnims;
    using course_rows::g_courseRowLayouts;
    using course_rows::SetRowScale;
    CourseSlot *row = &slots[index];
    if (!row->sprite) {
        return 0;
    }
    if (row->sprite->AdvanceAnim(0.0165f) == 1) {
        return 1;
    }
    switch (row->state) {
    case ROW_APPEAR: {
        RowAnimation *animations = g_courseRowAnims;
        RowLayout *layout = &g_courseRowLayouts[index];
        if (!row->sprite) {
            row->sprite = new Sprite(animations[5].resource, 0, 0);
        } else {
            row->sprite->SetupAnim(animations[5].resource, 0, 0);
        }
        row->sprite->SetAnimParam(RES_COURSE_THUMB_MARIO_BEACH, layout->a);
        row->sprite->SetAnimParam(RES_COURSE_MAP_MARIO_BEACH, layout->b);
        row->sprite->SetAnimParam(RES_COURSE_NAME_MARIO_BEACH, layout->c);
        row->sprite->Preload();
        SetRowScale(row->sprite, animations[5].scale);
        row->sprite->SetPos(layout->x + scrollX, layout->y);
        row->sprite->SetFlag(1);
        break;
    }
    case ROW_SELECTED:
        break;
    case ROW_CHOSEN: {
        RowAnimation *animations = g_courseRowAnims;
        RowLayout *layout = &g_courseRowLayouts[index];
        if (!row->sprite) {
            row->sprite = new Sprite(animations[2].resource, 0, 0);
        } else {
            row->sprite->SetupAnim(animations[2].resource, 0, 0);
        }
        row->sprite->SetAnimParam(RES_COURSE_THUMB_MARIO_BEACH, layout->a);
        row->sprite->SetAnimParam(RES_COURSE_MAP_MARIO_BEACH, layout->b);
        row->sprite->SetAnimParam(RES_COURSE_NAME_MARIO_BEACH, layout->c);
        row->sprite->Preload();
        SetRowScale(row->sprite, animations[2].scale);
        row->sprite->SetPos(layout->x + scrollX, layout->alternateY);
        row->sprite->SetFlag(1);
        break;
    }
    case ROW_LEAVE:
    case ROW_DISMISS:
        delete row->sprite;
        row->state = ROW_NONE;
        row->sprite = 0;
        return 0;
    }
    return 1;
}

void clFlowCourse::SetCourse(int index) {
    int cup = index / 2;
    int cupId;

    *this->mapIdA = course_data::g_cupMapIds[cup][0];
    *this->mapIdB = course_data::g_cupMapIds[cup][1];
    this->preview.Clear();
    switch (cup) {
    case 0:
        cupId = CUP_YI;
        break;
    case 1:
        cupId = CUP_MR;
        break;
    case 2:
        cupId = CUP_DN;
        break;
    case 3:
        cupId = CUP_DK;
        break;
    case 4:
        cupId = CUP_WC;
        break;
    case 5:
        cupId = CUP_PC;
        break;
    case 6:
        cupId = CUP_KP;
        break;
    case 7:
        cupId = CUP_RB;
        break;
    default:
        cupId = CUP_MR;
        break;
    }
    this->preview.resId = course_sel::GetCourseShortIdByCupAndMirror(cupId, index % 2);
    this->preview.Show(265.0f, 388.0f, 1.0f);
}
namespace course_update {
/* The other cabinets' cursors on the course rows. An ordinary function
 * defined last in the file: -inline deferred generates it first, so its
 * literals (640, 1, 0, 255) open the unit's float pool as in the target;
 * Update's call is inlined and the linker drops this copy. ASSUMED name. */
void UpdateRemoteIcons(clFlowCourse *self, float &pageX) {
    for (int i = 0; i < 4; ++i) {
        if (i != GetDisplayBufferIndex()) {
            int role = g_localPcbRole;
            if (HasRole(PcbSlot_GetByIndex(i), role)) {
                int selected;
                CourseLayout *layout = PeerCourse(PcbSlot_GetByIndex(i), &selected);
                pageX = layout->x;
                float a;
                if (self->selection >= 8) pageX -= 640.0f;
                CourseIcon **slot = &self->icons[i];
                CourseIcon *icon = *slot;
                a = ShowPeerIcon(*icon, *layout, pageX);
                if (self->state >= 3) a = 0.0f;
                if (self->selection / 8 != selected / 8) a = 0.0f;
                SetWhiteAlpha(&(*slot)->ctrl, a);
            }
        }
    }
}
}
