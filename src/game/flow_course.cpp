/* Course select flow (0x801CE800..0x801D1800): one TU.
 * The TU owns .data 0x8049B1E0..0x8049B4A8 (row layouts, row animations,
 * cup map ids, then the compiler's RTTI/vtable and jump tables), .rodata
 * 0x8039B990..0x8039BF88 and the RTTI .sdata. The constructor addresses
 * the row table and the vtable off one pooled .data base.
 * Each former file keeps its own declarations in a namespace. */
#include "game/SpriteAnimIds.h"
#include "game/types/Vec2.h"
#include "game/InputButtons.h"
#include "game/clFlow.h"
#include "game/InputMgr.h"
#include "game/types/ResCtrl.h"
#include "game/GameIds.h"
#include "game/types/CourseSelectEntry.h"
#include "game/sprite/Sprite.h"
#include "game/Rumble.h"
#include <stddef.h>
#include "game/PlayerData.h"
#include "game/types/pcb_link.h"
#include "game/types/PcbLinkSlot.h"
#include "game/clFlowCourse.h"
#include "game/CreditHud.h"
#include "game/CourseUiTables.h"
#include "game/clGame.h"

/* The cup id of course select slot i (each slot has a normal and a mirror row). */
namespace course_rows {
#include "game/sprite/Sprite.h"
#include "game/CreditHud.h"
/* One course row of the course select: the course's thumbnail, map and
 * name resources, which stand in for Mario Beach's (RES_COURSE_THUMB_,
 * _MAP_ and _NAME_MARIO_BEACH) in the row sprite's animation (SetAnimParam;
 * thumb and thumb + 6 are preloaded), then its position. */
struct RowLayout { short thumb,map,name,pad; float x,y,alternateY; };
struct RowAnimation { int resource; float scale; };
extern "C" {
extern RowLayout g_courseRowLayouts[];
extern RowAnimation g_courseRowAnims[];
}
inline void SetRowScale(Sprite *p, float scale) {
    p->scaleX = scale; p->scaleY = scale;
}
}

/* === .data 0x8049B1E0 === */
namespace course_data {
using course_rows::RowLayout;
using course_rows::RowAnimation;
extern "C" {
RowLayout g_courseRowLayouts[18] = {
    {RES_COURSE_THUMB_YI_1, RES_COURSE_MAPSEL_YI_1, RES_COURSE_NAMESEL_YI_1, 0, 92.0f, 260.0f, 245.0f},
    {RES_COURSE_THUMB_YI_2, RES_COURSE_MAPSEL_YI_2, RES_COURSE_NAMESEL_YI_2, 0, 158.0f, 168.0f, 188.0f},
    {RES_COURSE_THUMB_MR_1, RES_COURSE_MAPSEL_MR_1, RES_COURSE_NAMESEL_MR_1, 0, 214.0f, 260.0f, 245.0f},
    {RES_COURSE_THUMB_MR_2, RES_COURSE_MAPSEL_MR_2, RES_COURSE_NAMESEL_MR_2, 0, 282.0f, 168.0f, 188.0f},
    {RES_COURSE_THUMB_DN_1, RES_COURSE_MAPSEL_DN_1, RES_COURSE_NAMESEL_DN_1, 0, 336.0f, 260.0f, 245.0f},
    {RES_COURSE_THUMB_DN_2, RES_COURSE_MAPSEL_DN_2, RES_COURSE_NAMESEL_DN_2, 0, 404.0f, 168.0f, 188.0f},
    {RES_COURSE_THUMB_DK_1, RES_COURSE_MAPSEL_DK_1, RES_COURSE_NAMESEL_DK_1, 0, 458.0f, 260.0f, 245.0f},
    {RES_COURSE_THUMB_DK_2, RES_COURSE_MAPSEL_DK_2, RES_COURSE_NAMESEL_DK_2, 0, 526.0f, 168.0f, 188.0f},
    {RES_COURSE_THUMB_WC_1, RES_COURSE_MAPSEL_WC_1, RES_COURSE_NAMESEL_WC_1, 0, 742.0f, 168.0f, 188.0f},
    {RES_COURSE_THUMB_WC_2, RES_COURSE_MAPSEL_WC_2, RES_COURSE_NAMESEL_WC_2, 0, 818.0f, 260.0f, 245.0f},
    {RES_COURSE_THUMB_PC_1, RES_COURSE_MAPSEL_PC_1, RES_COURSE_NAMESEL_PC_1, 0, 874.0f, 168.0f, 188.0f},
    {RES_COURSE_THUMB_PC_2, RES_COURSE_MAPSEL_PC_2, RES_COURSE_NAMESEL_PC_2, 0, 932.0f, 260.0f, 245.0f},
    {RES_COURSE_THUMB_KP_1, RES_COURSE_MAPSEL_KP_1, RES_COURSE_NAMESEL_KP_1, 0, 986.0f, 168.0f, 188.0f},
    {RES_COURSE_THUMB_KP_2, RES_COURSE_MAPSEL_KP_2, RES_COURSE_NAMESEL_KP_2, 0, 1054.0f, 260.0f, 245.0f},
    {RES_COURSE_THUMB_RB_1, RES_COURSE_MAPSEL_RB_1, RES_COURSE_NAMESEL_RB_1, 0, 1108.0f, 168.0f, 188.0f},
    {RES_COURSE_THUMB_RB_2, RES_COURSE_MAPSEL_RB_2, RES_COURSE_NAMESEL_RB_2, 0, 1176.0f, 260.0f, 245.0f},
    {0, 0, 0, 0, 0.0f, 0.0f, 0.0f},
    {0, 0, 0, 0, 0.0f, 0.0f, 0.0f}
};
RowAnimation g_courseRowAnims[8] = {
    {0, 1.0f}, {34, 1.0f}, {151, 1.0f}, {152, 1.0f},
    {150, 1.0f}, {364, 0.6f}, {440, 0.6f}, {113, 0.6f}
};
short g_cupMapIds[8][2] = {
    {RES_CUPSEL_ICON_YI, RES_CUPSEL_NAME_YI}, {RES_CUPSEL_ICON_MR, RES_CUPSEL_NAME_MR},
    {RES_CUPSEL_ICON_DN, RES_CUPSEL_NAME_DN}, {RES_CUPSEL_ICON_DK, RES_CUPSEL_NAME_DK},
    {RES_CUPSEL_ICON_WC, RES_CUPSEL_NAME_WC}, {RES_CUPSEL_ICON_PC, RES_CUPSEL_NAME_PC},
    {RES_CUPSEL_ICON_KP, RES_CUPSEL_NAME_KP}, {RES_CUPSEL_ICON_RB, RES_CUPSEL_NAME_RB}
};
}
}

namespace course_sel {
}
namespace course_update {

/* clFlowCourse::Update, 801CF360..801D0C30 (6352 bytes). */

typedef course_rows::RowLayout CourseLayout;
struct ArrowLayout { float x, y, angle, x2, y2, angle2; };
#include "game/types/clInputInterface.h"
/* .rodata 8039B990..8039BF3C: the shared curves, then the tables below. */
#include "game/speed_curves.h"
static const Vec2 iconOffsets[4] = { { -28.0f, -28.0f }, { 28.0f, -28.0f }, { -28.0f, 28.0f }, { 28.0f, 28.0f } };
static const short animIds[8] = {
    RES_ROUND_BANNER_YI, RES_ROUND_BANNER_MR, RES_ROUND_BANNER_DN, RES_ROUND_BANNER_DK, RES_ROUND_BANNER_WC,
    RES_ROUND_BANNER_PC, RES_ROUND_BANNER_KP, RES_ROUND_BANNER_RB
};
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
/* (still course_update's block; see the note above) */
int SetCourseParams(int cup, int longRound, int variant, int reverse);
bool IsSyncReached(void);
int GetDisplayBufferIndex(void);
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
    self->preview.resId = Course_GetNameSprite(FlowCourse_GetCup(cup), selection % 2);
    self->preview.Show(265.0f, 388.0f, 1.0f);
}
/* Puts the two page arrows beside the selected course; the left one hides
 * on the first course, the right one on the last (or on course 7 when only
 * the first page can be picked). */
static inline void UpdateArrows(clFlowCourse *self, const ArrowLayout *arrows) {
    self->prevArrowShown = 0;
    if (self->prevArrow) {
        float y;
        float x = arrows[self->selection].x;
        y = arrows[self->selection].y;
        self->prevArrow->SetPos(x, y);
        self->prevArrow->rot = arrows[self->selection].angle;
        if (self->selection != 0) self->prevArrowShown = 1;
    }
    self->nextArrowShown = 0;
    if (self->nextArrow) {
        float y;
        float x = arrows[self->selection].x2;
        y = arrows[self->selection].y2;
        self->nextArrow->SetPos(x, y);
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
    if (self->left) self->left->SetupAnim(SPR_ANI_COURSESEL_EBG_END, 1, 0);
    if (self->right) self->right->SetupAnim(SPR_ANI_COURSESEL_HBG_END, 1, 0);
    if (self->cupName) {
        self->cupName->SetupAnim(SPR_ANI_ROUNDINFO_BASE_END, 1, 0);
        self->cupName->SetAnimParam(RES_ROUND_BANNER_MR, animIds[self->selection / 2]);
    }
}

}

/* 801D0C30..801D1800 share an exception table in reverse function order. */

extern "C" {
extern int g_gameMode, g_cupId, g_roundIndex, g_longRoundFlag; extern enum CcClass g_ccClass;
#include "game/PCBCheck.h"
#include "game/Debug.h"
#include "game/SpriteHandle.h"
#include "game/clGame.h"
#include "game/CourseUiTables.h"
#include "game/types/teSingleton.h"
#include "game/types/clMenuInput.h"
#include "game/MenuInputReset.h"
#include "game/types/clMenuInput.h"
}

inline CoursePulse::CoursePulse() {
    active = 0;
    flag = 0;
    timer = 0;
    sprite = new Sprite(SPR_ANI_SP_REVERSE_ICON, 1, 394.0f, 394.0f, 1.0f, 1.0f, 0.0f, 0.0f);
}
inline CourseIcon::CourseIcon(int n) {
    layer = 5;
    index = n;
    ctrl.resId = (short)(index + RES_VS_ID_ICON_1);
    ctrl.Show(-300.0f, -300.0f, 1.0f);
    ctrl.SetColor(0xFFFFFF00);
}
/* The "waiting for the other players" screen: a black backing, the bar and
 * its text, hidden. */
inline CourseBanner::CourseBanner() : state(STATE_HIDDEN), timer(0) {
    main.mode = RESCTRL_TEV_COLOR;
    main.SetSize(640.0f, 480.0f);
    main.Show(320.0f, 240.0f, 1.0f);
    labels[0].resId = RES_VS_WAIT_BAR;
    labels[0].Show(320.0f, 240.0f, 1.0f);
    labels[1].resId = RES_VS_WAIT_TEXT;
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

/* The repeated sprite arguments are float literals: a named constant read
 * twice is merged before the arguments are ordered, a literal is not. */
clFlowCourse::clFlowCourse() {
    int cup;
    int sel;
    int i;
    short(*mapIds)[2];
    SpriteSystem_EnsureInit();
    if (!PCBComm_PackAndTriggerCardSnapshot()) {
        DebugPrintf("Send card error!!  - %s %d\n", "flow_course.cpp", 161);
    }
    for (i = 0; i < 9; i++) {
        PreloadResource(course_data::g_courseRowLayouts[i].thumb);
        PreloadResource(course_data::g_courseRowLayouts[i].thumb + 6);
    }
    PreloadResource(RES_ROUND_BANNER_YI);
    PreloadResource(RES_ROUND_BANNER_GLOW);
    PreloadResource(RES_CUPSEL_ICON_YI);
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
    left = new Sprite(SPR_ANI_COURSESEL_EBG_START, 1, 0);
    right = new Sprite(SPR_ANI_COURSESEL_HBG_START, 1, 0);
    cupName = 0;
    exiting = 0;
    pageHintA = 0;
    pageHintB = 0;
    selected = 0;
    centerSelected = 0;
    firstHalfOnly = 0;
    timeLeft = 20.0f;
    left->SetPos(320.0f, 213.0f);
    right->SetPos(960.0f, 213.0f);
    map = new Sprite(SPR_TAB_CUPFIG, 1, 92.0f, 383.0f, 0.6f, 0.6f, 0.0f, 0.0f);
    mapIdA = map->FindParam(RES_CUPSEL_ICON_YI);
    mapIdB = map->FindParam(RES_CUPSEL_NAME_YI);
    sel = selection;
    cup = sel / 2;
    mapIds = course_data::g_cupMapIds;
    *mapIdA = mapIds[cup][0];
    *mapIdB = mapIds[cup][1];
    preview.Clear();
    preview.resId = Course_GetNameSprite(FlowCourse_GetCup(cup), sel % 2);
    preview.Show(265.0f, 388.0f, 1.0f);
    preview.SetColor(0xFFFFFF00);
    leftFrame = new Sprite(SPR_TAB_COURSESEL_EBG_LINE, 1, 310.0f, 215.0f, 1.0f, 1.0f, 0.0f, 0.0f);
    rightFrame = new Sprite(SPR_TAB_COURSESEL_HBG_LINE, 1, 960.0f, 215.0f, 1.0f, 1.0f, 0.0f, 1.0f);
    pulse = new CoursePulse;
    pulse->sprite->x = 418.0f;
    pulse->sprite->layer = 5;
    prevArrow = new Sprite(SPR_ANI_SP_CURSOL_LOOP, 1, 0.0f, 0.0f, 0.7f, 0.7f, 0.0f, 1.0f);
    nextArrow = new Sprite(SPR_ANI_SP_CURSOL_LOOP, 1, 0.0f, 0.0f, 0.7f, 0.7f, 0.0f, 1.0f);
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
        teSingleton<clMenuInput>::GetInstance()->SetEnabled(1);
    }
    FlowTimer_Set(-1.0f);
    FlowGuide_Open(RES_TITLE_COURSE_SELECT);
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
    MenuInput_Disable();
    FlowTimer_Set(-1.0f);
    if (g_gameMode == GAMEMODE_VS) {
        g_syncCupId = selected;
        g_cupId = FlowCourse_GetCup(selected / 2);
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
    icon.ctrl.Show(x + iconOffsets[icon.index].x, row.y + iconOffsets[icon.index].y, 1.0f);
    return 1.0f;
}
void UpdateRemoteIcons(clFlowCourse *self, float &pageX);

}
#include "game/clFlowCourseBanner.h"
/* One frame of the course select (16 courses on two pages of 8, only the
 * first page while firstHalfOnly): STATE_INTRO brings the rows in;
 * STATE_SELECT moves the choice with the wheel (the page scrolls between the
 * eighth and ninth course, STATE_SCROLL_NEXT / PREV), holding the CANCEL
 * button picks the reverse course, and TickDecision decides; in versus
 * STATE_VS_SYNC then waits for the linked cabinets, takes the course they
 * agreed on and goes on to FLOW_ITEM with a card or FLOW_ROULETTE without,
 * and STATE_VS_SHOW_PICK moves the chosen row to the middle; STATE_EXIT
 * returns the next flow. Returns -1 until then. */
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
    if (advance) {
        state++;
        advance = 0;
    }
    timer++;
    switch (state) {
    case clFlowCourse::STATE_INTRO:
        if (timer == 1) {
            SetRowState(0, ROW_APPEAR);
        }
        if (timer == 6) {
            SetRowState(1, ROW_APPEAR);
        }
        if (timer == 10) {
            SetRowState(2, ROW_APPEAR);
        }
        if (timer == 14) {
            SetRowState(3, ROW_APPEAR);
        }
        if (timer == 18) {
            SetRowState(4, ROW_APPEAR);
        }
        if (timer == 22) {
            SetRowState(5, ROW_APPEAR);
        }
        if (timer == 26) {
            SetRowState(6, ROW_APPEAR);
        }
        if (timer == 30) {
            SetRowState(7, ROW_APPEAR);
        }
        if (timer == 25) {
            cupName = new Sprite(SPR_ANI_ROUNDINFO_BASE_START, 0, 320.0f, 386.0f, 1.0f, 1.0f, 0.0f, 1.0f);
            cupName->SetAnimParam(RES_ROUND_BANNER_MR, RES_ROUND_BANNER_YI);
        }
        if (timer >= 54) {
            float a = (float)(timer - 50) / 10.0f;
            map->alpha = a;
            leftFrame->alpha = a;
            rightFrame->alpha = a;
            SetWhiteAlpha(&preview, a);
        }
        if (timer == 60) {
            FlowTimer_Set(timeLeft);
            g_flowHintFade = 1;
            g_flowHintVariant = 0;
            UpdateArrows(this, courseArrows);
            SetRowState(0, ROW_SELECTED);
            for (int i = 1; i < 8; i++) {
                SetRowState(i, ROW_UNSELECTED);
            }
            for (int i = 8; i < 16; i++) {
                SetRowState(i, ROW_IDLE);
            }
            pageHintA = new Sprite(SPR_ANI_COURSESEL_EBG_TOHARD_LOOP, 1, 585.0f, 280.0f, 1.0f, 1.0f, 0.0f, 1.0f);
            pageHintB = new Sprite(SPR_ANI_COURSESEL_HBG_TOEASY_LOOP, 1, 704.0f, 280.0f, 1.0f, 1.0f, 0.0f, 1.0f);
            advance = 1;
            SetRumbleOutput(0, 1);
            SetRumbleOutput(1, 1);
            if (firstHalfOnly) {
                pageHintA->alpha = 0.0f;
                pageHintB->alpha = 0.0f;
            }
        }
        break;
    case clFlowCourse::STATE_SELECT: {
        int previous = selection;
        if (teSingleton<clMenuInput>::GetInstance()) {
            clMenuInput *in = teSingleton<clMenuInput>::GetInstance();
            selection += in->dir;
            if (selection > 15) {
                selection = 15;
            }
            if (selection < 0) {
                selection = 0;
            }
            if (firstHalfOnly && selection > 7) {
                selection = 7;
            }
        }
        if (previous != selection) {
            SetRowState(previous, ROW_UNSELECTED);
            SetRowState(selection, ROW_SELECTED);
            UpdatePreview(this, selection);
            UpdateArrows(this, courseArrows);
            if (previous == 7 && selection == 8) {
                state = clFlowCourse::STATE_SCROLL_NEXT;
                timer = 0;
                prevArrowShown = 0;
                nextArrowShown = 0;
            }
            if (previous == 8 && selection == 7) {
                state = clFlowCourse::STATE_SCROLL_PREV;
                timer = 0;
                prevArrowShown = 0;
                nextArrowShown = 0;
            }
            if (cupName) {
                delete cupName;
                cupName = new Sprite(SPR_TAB_ROUNDINFO_BASE, 0, 0);
                cupName->SetAnimParam(RES_ROUND_BANNER_MR, animIds[selection / 2]);
                cupName->Preload();
                cupName->SetPos(320.0f, 386.0f);
                cupName->SetLoop(1);
            }
            PlaySelectChangeSE();
            g_syncCupId = selection;
        }
        if (GetInputManager()->GetPlayer(0)->GetHeld(INPUT_CANCEL)) {
            reverse = 1;
            ShowPulse(this->pulse);
        } else {
            reverse = 0;
            HidePulse(this->pulse);
        }
        int next = nextFlow;
        switch (next) {
        case -1: {
            TickDecision();
            next = nextFlow;
            break;
        }
        default:
            break;
        }
        if (next != -1 || decided) {
            SetRowState(selection, ROW_CHOSEN);
            delete pageHintA;
            delete pageHintB;
            pageHintA = 0;
            pageHintB = 0;
            timer = 0;
            if (g_gameMode == GAMEMODE_VS) {
                CourseBanner *banner = this->banner;
                if (banner->state == CourseBanner::STATE_HIDDEN) {
                    banner->state = CourseBanner::STATE_FADE_IN;
                    banner->timer = 0;
                }
                advance = 1;
            } else {
                state = clFlowCourse::STATE_DECIDED;
                for (int i = 0; i < 18; i++) {
                    if (i != selection) {
                        SetRowState(i, ROW_DISMISS);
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
                nextFlow = FLOW_ITEM;
            } else {
                nextFlow = FLOW_ROULETTE;
            }
            CourseBanner *banner = this->banner;
            if (banner->state == CourseBanner::STATE_FADE_IN || banner->state == CourseBanner::STATE_SHOWN) {
                banner->state = CourseBanner::STATE_FADE_OUT;
                banner->timer = 0;
            }
        }
        if (nextFlow != -1) {
            selected = PCB_CHOICE_TRACK(SyncSlot_GetRecv()->choice.value);
            reverse = SyncSlot_GetRecv()->choice.bytes.reverse;
            CoursePulse *pulse = this->pulse;
            if (pulse) {
                if (reverse == 0) {
                    DeactivatePulse(pulse);
                } else {
                    ActivatePulse(pulse);
                }
            }
            UpdatePreview(this, selected);
            timer = 0;
            advance = 1;
        }
        break;
    case clFlowCourse::STATE_VS_SHOW_PICK:
        if (timer < 5) {
            break;
        }
        if (timer == 5) {
            for (int i = 0; i < 18; i++) {
                if (i != selected) {
                    SetRowState(i, ROW_DISMISS);
                }
            }
            SetRowState(selected, ROW_CHOSEN);
        }
        if (timer <= 10) {
            float a = 1.0f - (float)(timer - 5) / 5.0f;
            leftFrame->alpha = a;
            rightFrame->alpha = a;
        }
        if (timer < 20) {
            break;
        }
        if (timer <= 30) {
            float t = (float)(timer - 20) / 10.0f;
            float y =
                g_courseRowLayouts[selected].y + t * (218.0f - g_courseRowLayouts[selected].y);
            float x;
            /* Original bug: the page test uses this cabinet's own selection,
             * and `> 8` misses course 8, which is on the second page too
             * (UpdateRemoteIcons tests `>= 8`; original_bugs.md). */
            if (selection > 8) {
                float from = g_courseRowLayouts[selected].x - 640.0f;
                x = from + t * (320.0f - from);
            } else {
                x = g_courseRowLayouts[selected].x +
                    t * (320.0f - g_courseRowLayouts[selected].x);
            }
            slots[selected].sprite->SetPos(x, y);
        }
        if (timer == 30) {
            centerSelected = 1;
        }
        if (timer == 120) {
            SetRowState(selected, ROW_LEAVE);
            SetupExitSprites(this);
            exiting = 1;
            timer = 0;
            state = clFlowCourse::STATE_EXIT;
        }
        break;
    case clFlowCourse::STATE_DECIDED:
        if (timer <= 5 && leftFrame->alpha > 0.0f) {
            float a = 1.0f - (float)timer / 5.0f;
            leftFrame->alpha = a;
            rightFrame->alpha = a;
        }
        if (timer > 42) {
            SetRowState(selection, ROW_LEAVE);
            SetupExitSprites(this);
            exiting = 1;
            advance = 1;
            timer = 0;
        }
        break;
    case clFlowCourse::STATE_EXIT:
        if (timer <= 5) {
            float a = 1.0f - (float)timer / 5.0f;
            map->alpha = a;
            SetWhiteAlpha(&preview, a);
            HidePulse(this->pulse);
        }
        if (timer >= 30) {
            SetRumbleOutput(0, 0);
            SetRumbleOutput(1, 0);
            return nextFlow;
        }
        break;
    case clFlowCourse::STATE_SCROLL_NEXT:
        scrollX = -(32.0f * (float)timer);
        {
            Sprite *sprite;
            CourseLayout *row;
            int i;
            for (i = 0; i < 18; ++i) {
                sprite = slots[i].sprite;
                row = &g_courseRowLayouts[i];
                if (sprite) {
                    sprite->x = scrollX + row->x;
                }
            }
        }
        if (leftFrame) {
            leftFrame->x = 310.0f + scrollX;
        }
        if (rightFrame) {
            rightFrame->x = 960.0f + scrollX;
        }
        if (timer >= 20) {
            state = clFlowCourse::STATE_SELECT;
            UpdateArrows(this, courseArrows);
        }
        break;
    case clFlowCourse::STATE_SCROLL_PREV:
        scrollX = 32.0f * (float)timer + (-640.0f);
        {
            Sprite *sprite;
            CourseLayout *row;
            int i;
            for (i = 0; i < 18; ++i) {
                sprite = slots[i].sprite;
                row = &g_courseRowLayouts[i];
                if (sprite) {
                    sprite->x = scrollX + row->x;
                }
            }
        }
        if (leftFrame) {
            leftFrame->x = 310.0f + scrollX;
        }
        if (rightFrame) {
            rightFrame->x = 960.0f + scrollX;
        }
        if (timer >= 20) {
            state = clFlowCourse::STATE_SELECT;
            UpdateArrows(this, courseArrows);
        }
        break;
    }
    if (left) {
        if (!left->AdvanceAnim(0.0165f) && !exiting) {
            left->SetupAnim(SPR_TAB_COURSESEL_EBG, 1, 0);
            left->SetLoop(1);
        }
        left->SetPos(320.0f + scrollX, 213.0f);
    }
    if (right) {
        if (!right->AdvanceAnim(0.0165f) && !exiting) {
            right->SetupAnim(SPR_TAB_COURSESEL_HBG, 1, 0);
            right->SetLoop(1);
        }
        right->SetPos(960.0f + scrollX, 213.0f);
    }
    if (cupName && !cupName->AdvanceAnim(0.0165f) && !exiting) {
        cupName->SetupAnim(SPR_TAB_ROUNDINFO_BASE, 0, 0);
        cupName->SetAnimParam(RES_ROUND_BANNER_MR, RES_ROUND_BANNER_YI);
        cupName->Preload();
        cupName->SetLoop(1);
    }
    if (pageHintA) {
        pageHintA->AdvanceAnim(0.0165f);
        pageHintA->x = 585.0f + scrollX;
    }
    if (pageHintB) {
        pageHintB->AdvanceAnim(0.0165f);
        pageHintB->x = 704.0f + scrollX;
    }
    if (leftFrame) {
        leftFrame->AdvanceAnim(0.0165f);
    }
    if (rightFrame) {
        rightFrame->AdvanceAnim(0.0165f);
    }
    if (map) {
        map->AdvanceAnim(0.0165f);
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
    if (prevArrow) {
        prevArrow->AdvanceAnim(0.0165f);
    }
    if (nextArrow) {
        nextArrow->AdvanceAnim(0.0165f);
    }
    for (int i = 0; i < 18; i++) {
        AdvanceRow(i);
    }
    if (centerSelected == 1 && slots[selected].sprite) {
        slots[selected].sprite->SetPos(320.0f, 218.0f);
    }
    if (g_gameMode == GAMEMODE_VS) {
        float pageX;
        UpdateRemoteIcons(this, pageX);
        if (this->banner) {
            this->banner->Update();
        }
    }
    return -1;
}

/* The decision countdown of the selecting state. An ordinary function
 * defined behind Update: its literals (1/60, -1) are numbered ahead of
 * Update's, as in the target; inlined into Update, the copy is dropped by
 * the linker. ASSUMED name. */
void clFlowCourse::TickDecision() {
    using course_update::CourseLayout;
    using course_update::g_playerData;
    using course_update::g_flowHintVariant;
    using course_update::g_flowHintFade;
    using course_update::animIds;
    using course_update::courseArrows;
    using course_update::g_courseRowLayouts;
    using course_update::SetCourseParams;
    using course_update::IsSyncReached;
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
    timeLeft -= 1.0f / 60.0f;
    GetInputManager()->GetPlayer(0);
    if (teSingleton<clMenuInput>::GetInstance()->held == 1 || timeLeft < 0.0f) {
        SetRumbleMode(0, RUMBLE_FLASH, 1);
        if (teSingleton<clMenuInput>::GetInstance()) {
            clMenuInput *input = teSingleton<clMenuInput>::GetInstance();
            input->SetEnabled(0);
        }
        CourseSelectEntry *params = GetCourseSelectEntry(selection);
        g_syncCupId = selection;
        SetCourseParams(params->cup, params->longRound, params->variant, reverse);
        g_roundIndex = selection % 2 + (!reverse ? ROUND_BASE_NORMAL : ROUND_BASE_REVERSE);
        if (g_gameMode == GAMEMODE_TA) {
            nextFlow = FLOW_TA_PLEASE;
        } else {
            decided = 1;
        }
        timeLeft = -1.0f;
        PlayDecideSE();
        g_flowHintFade = -1;
        prevArrowShown = 0;
        nextArrowShown = 0;
    }
    FlowTimer_Set(timeLeft);
}

/* Draws the frame sprites, the course preview, the rows (the selected one
 * last, on top) and the arrows; in versus also the players' icons and the
 * banner of the course they picked. */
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
/* Puts the course's picture, map and name into the row sprite. */
static inline void SetRowPictures(CourseSlot *row, course_rows::RowLayout *layout) {
    row->sprite->SetAnimParam(RES_COURSE_THUMB_MR_1, layout->thumb);
    row->sprite->SetAnimParam(RES_COURSE_MAPSEL_MR_1, layout->map);
    row->sprite->SetAnimParam(RES_COURSE_NAMESEL_MR_2, layout->name);
    row->sprite->Preload();
}

/* Starts a row's animation for state (see RowState) from g_courseRowAnims,
 * at its place in g_courseRowLayouts moved by scrollX; the selected,
 * chosen and leaving rows stand at the alternate height. Returns 0 when
 * the row is in the wrong state for it. */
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
        SetRowPictures(row, layout);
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
        SetRowPictures(row, layout);
        SetRowScale(row->sprite, animations[2].scale);
        row->sprite->SetPos(layout->x + scrollX, layout->alternateY);
        row->sprite->SetLoop(1);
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
        SetRowPictures(row, layout);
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
        SetRowPictures(row, layout);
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
        SetRowPictures(row, layout);
        SetRowScale(row->sprite, animations[5].scale);
        row->sprite->SetPos(layout->x + scrollX, layout->y);
        row->sprite->SetLoop(1);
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
        SetRowPictures(row, layout);
        SetRowScale(row->sprite, animations[6].scale);
        row->sprite->SetPos(layout->x + scrollX, layout->y);
        row->sprite->SetLoop(1);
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
        SetRowPictures(row, layout);
        SetRowScale(row->sprite, animations[7].scale);
        row->sprite->SetPos(layout->x + scrollX, layout->y);
        break;
    }
    }
    return 1;
}

/* Steps a row's animation; when it ends, APPEAR goes on to IDLE, CHOSEN
 * to SELECTED, and LEAVE and DISMISS free the row. Returns 0 once the row
 * is empty. */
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
        SetRowPictures(row, layout);
        SetRowScale(row->sprite, animations[5].scale);
        row->sprite->SetPos(layout->x + scrollX, layout->y);
        row->sprite->SetLoop(1);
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
        SetRowPictures(row, layout);
        SetRowScale(row->sprite, animations[2].scale);
        row->sprite->SetPos(layout->x + scrollX, layout->alternateY);
        row->sprite->SetLoop(1);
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

/* UpdatePreview with FlowCourse_GetCup written out; nothing calls it. */
void clFlowCourse::SetCourse(int index) {
    int cup = index / 2;
    int cupId;

    *mapIdA = course_data::g_cupMapIds[cup][0];
    *mapIdB = course_data::g_cupMapIds[cup][1];
    preview.Clear();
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
    preview.resId = Course_GetNameSprite(cupId, index % 2);
    preview.Show(265.0f, 388.0f, 1.0f);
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
                /* hidden once the pick is shown, and while the page scrolls (98, 99) */
                if (self->state >= clFlowCourse::STATE_VS_SHOW_PICK) a = 0.0f;
                if (self->selection / 8 != selected / 8) a = 0.0f;
                SetWhiteAlpha(&(*slot)->ctrl, a);
            }
        }
    }
}
}
