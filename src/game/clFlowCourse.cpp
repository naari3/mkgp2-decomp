#ifdef __MWERKS__
#include "libc/stddef.h"
#include "game/types/PlayerData.h"
#else
#include <stddef.h>
#endif
/* Course select flow (0x801CE800..0x801D1800): one TU.
 * The TU owns .data 0x8049B1E0..0x8049B4A8 (row layouts, row animations,
 * cup map ids, then the compiler's RTTI/vtable and jump tables), .rodata
 * 0x8039B990..0x8039BF88 and the RTTI .sdata. clFlowCourse_Init addresses
 * the row table and the __vt__9clCGameKP off one pooled .data base.
 * Each former file keeps its own declarations in a namespace. */
#define CourseFlow clFlowCourse
#define CourseBase clFlowProcess
#define CLFLOWCOURSE_REAL_VTABLE
#include "game/types/pcb_link.h"
#include "game/clFlowCourse.h"
#include "game/singleton.h"
#include "game/CreditHud.h"

extern "C" {
extern const float CoursePageWidth;
extern const float CourseOne;
extern const float CourseZero;
extern const float CourseMaxAlpha;
extern const float CoursePreviewX;
extern const float CoursePreviewY;
extern const float CourseAnimStep;
extern const float CourseFrameStep;
extern const float CourseNegativeOne;
}
namespace course_rows {
#include "game/C8CourseRowsPrivate.h"
}
#ifndef __MWERKS__ /* defined at the end of the file; declared here for the views in course_update */
namespace course_rows { extern "C" { int CourseRows_SetState(CourseRows *self, int index, int state); int CourseRows_Advance(CourseRows *self, int index); } }
#endif

/* === .data 0x8049B1E0 === */
namespace course_data {
using course_rows::RowLayout;
using course_rows::RowAnimation;
extern "C" {
RowLayout clFlowCourse_data_8049B1E0[18] = {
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
RowAnimation clFlowCourse_data_8049B348[8] = {
    {0, 1.0f}, {34, 1.0f}, {151, 1.0f}, {152, 1.0f},
    {150, 1.0f}, {364, 0.6f}, {440, 0.6f}, {113, 0.6f}
};
short clFlowCourse_data_8049B388[8][2] = {
    {0x1777, 0x1780}, {0x1778, 0x1781}, {0x1779, 0x1782}, {0x177A, 0x1783},
    {0x177B, 0x1784}, {0x177C, 0x1785}, {0x177D, 0x1786}, {0x177E, 0x1787}
};
}
}

namespace course_sel {
extern "C" {
/* Course select: applies the cup/variant pair at index and loads its course. */
typedef struct CupNames {
    short first;
    short second;
} CupNames;

typedef struct CourseSel {
    char pad0[0xCC];
    short *nameA;
    short *nameB;
    int course;
    char padD8[0xC];
    unsigned char dirty;
    float fadeE8;
    float fadeEC;
    float fadeF0;
} CourseSel;

#ifdef __MWERKS__
extern CupNames clFlowCourse_data_8049B388[8];
#else /* this namespace sees clFlowCourse_data_8049B388 with another type: a view of the same object */
static CupNames *const clFlowCourse_data_8049B388 = (CupNames *)course_data::clFlowCourse_data_8049B388;
#endif
void ResCtrl_Clear(void *ctrl);
short GetCourseShortIdByCupAndMirror(int cup, int mirror);

}
}
namespace course_draw {
extern "C" {
typedef struct Sprite Sprite;
typedef struct ResCtrl ResCtrl;

typedef struct OptSprite {
    Sprite *sprite;
    unsigned char visible;
} OptSprite;

typedef struct LayeredCtrl {
    char pad0[0x58];
    int layer;
} LayeredCtrl;

typedef struct LinkBanner {
    int state;
    int pad4;
    char ctrl0[0x58];
    char ctrl1[0x58];
    char ctrl2[0x58];
} LinkBanner;

typedef struct ItemSlot {
    Sprite *sprite;
    int pad4;
} ItemSlot;

typedef struct ItemSelectView {
    char pad000[8];
    int selected;
    char pad00C[0x24 - 0xC];
    ItemSlot items[18];
    Sprite *bg;
    Sprite *frame;
    Sprite *title;
    Sprite *cursor;
    Sprite *arrowL;
    Sprite *arrowR;
    char pad0CC[0xD4 - 0xCC];
    char fade[0x12C - 0xD4];
    Sprite *help;
    Sprite *timer;
    OptSprite *badge;
    Sprite *extra0;
    Sprite *extra1;
    unsigned char showExtra0;
    unsigned char showExtra1;
    char pad142[2];
    LayeredCtrl *players[4];
    LinkBanner *banner;
} ItemSelectView;

extern int g_gameMode;
extern void SpriteAnim_Draw(Sprite *s);
extern void SpriteHandle_DrawOnce(void *ctrl, int layer);

}
}
#include "game/clFlowCourse_Update_private.h"
namespace course_update {

/* clFlowCourse_Update, 801CF360..801D0C30 (6352 bytes). */

typedef course_rows::RowLayout CourseLayout;
struct ArrowLayout { float x, y, angle, x2, y2, angle2; };
struct CourseParams { int cup, round, variant; };
struct CoursePlayerInput {
    virtual void slot08(); virtual void slot0C();
    virtual void slot10(); virtual void slot14();
    virtual void slot18(); virtual void slot1C();
    virtual void slot20(); virtual void slot24();
    virtual void slot28(); virtual unsigned int Test(int);
};
/* Shared constant pool, 8039B990..8039BF3C. The leading three scales and
 * eighteen seven-key XY curves are also read by the course slot helpers.
 * Keeping each table distinct lets MWCC address it from one pooled base. */
extern const float motionCurves[255] = {
        1.0f, 0.699999988f, 0.899999976f, 0.0f, 0.0f, 500.0f, 66.6666718f,
        1000.0f, 66.6666718f, 2000.0f, 66.6666718f, 3000.0f, 66.6666718f, 4000.0f,
        66.6666718f, 5000.0f, 66.6666718f, 0.0f, 0.0f, 500.0f, 66.6666718f,
        1000.0f, 66.6666718f, 2000.0f, 66.6666718f, 3000.0f, 66.6666718f, 4000.0f,
        66.6666718f, 5000.0f, 66.6666718f, 0.0f, 0.0f, 500.0f, 66.6666718f,
        1000.0f, 66.6666718f, 2000.0f, 66.6666718f, 3000.0f, 66.6666718f, 4000.0f,
        66.6666718f, 5000.0f, 66.6666718f, 0.0f, 0.0f, 500.0f, 66.6666718f,
        1000.0f, 66.6666718f, 2000.0f, 66.6666718f, 3000.0f, 66.6666718f, 4000.0f,
        66.6666718f, 5000.0f, 66.6666718f, 0.0f, 0.0f, 500.0f, 66.6666718f,
        1000.0f, 66.6666718f, 2000.0f, 66.6666718f, 3000.0f, 66.6666718f, 4000.0f,
        66.6666718f, 5000.0f, 66.6666718f, 0.0f, 0.0f, 500.0f, 66.6666718f,
        1000.0f, 66.6666718f, 2000.0f, 66.6666718f, 3000.0f, 66.6666718f, 4000.0f,
        66.6666718f, 5000.0f, 66.6666718f, 0.0f, 0.0f, 500.0f, 66.6666718f,
        1000.0f, 66.6666718f, 2000.0f, 66.6666718f, 3000.0f, 66.6666718f, 4000.0f,
        66.6666718f, 5000.0f, 66.6666718f, 0.0f, 0.0f, 500.0f, 66.6666718f,
        1000.0f, 66.6666718f, 2000.0f, 66.6666718f, 3000.0f, 66.6666718f, 4000.0f,
        66.6666718f, 5000.0f, 66.6666718f, 0.0f, 0.0f, 500.0f, 66.6666718f,
        1000.0f, 66.6666718f, 2000.0f, 66.6666718f, 3000.0f, 66.6666718f, 4000.0f,
        66.6666718f, 5000.0f, 66.6666718f, 0.0f, 0.0f, 500.0f, 66.6666718f,
        1000.0f, 66.6666718f, 2000.0f, 66.6666718f, 3000.0f, 66.6666718f, 4000.0f,
        66.6666718f, 5000.0f, 66.6666718f, 0.0f, 0.0f, 500.0f, 66.6666718f,
        1000.0f, 66.6666718f, 2000.0f, 66.6666718f, 3000.0f, 66.6666718f, 4000.0f,
        66.6666718f, 5000.0f, 66.6666718f, 0.0f, 0.0f, 500.0f, 66.6666718f,
        1000.0f, 66.6666718f, 2000.0f, 66.6666718f, 3000.0f, 66.6666718f, 4000.0f,
        66.6666718f, 5000.0f, 66.6666718f, 0.0f, 0.0f, 500.0f, 83.3333359f,
        1000.0f, 83.3333359f, 2000.0f, 83.3333359f, 3000.0f, 83.3333359f, 4000.0f,
        83.3333359f, 5000.0f, 83.3333359f, 0.0f, 0.0f, 500.0f, 83.3333359f,
        1000.0f, 83.3333359f, 2000.0f, 83.3333359f, 3000.0f, 83.3333359f, 4000.0f,
        83.3333359f, 5000.0f, 83.3333359f, 0.0f, 0.0f, 500.0f, 83.3333359f,
        1000.0f, 83.3333359f, 2000.0f, 83.3333359f, 3000.0f, 83.3333359f, 4000.0f,
        83.3333359f, 5000.0f, 83.3333359f, 0.0f, 0.0f, 500.0f, 83.3333359f,
        1000.0f, 83.3333359f, 2000.0f, 83.3333359f, 3000.0f, 83.3333359f, 4000.0f,
        83.3333359f, 5000.0f, 83.3333359f, 0.0f, 0.0f, 500.0f, 83.3333359f,
        1000.0f, 83.3333359f, 2000.0f, 83.3333359f, 3000.0f, 83.3333359f, 4000.0f,
        83.3333359f, 5000.0f, 83.3333359f, 0.0f, 0.0f, 500.0f, 83.3333359f,
        1000.0f, 83.3333359f, 2000.0f, 83.3333359f, 3000.0f, 83.3333359f, 4000.0f,
        83.3333359f, 5000.0f, 83.3333359f,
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

using course_data::clFlowCourse_data_8049B1E0;
extern "C" {
extern short clFlowCourse_data_8049B388[][2];
extern int g_gameMode, g_roundIndex, g_localPcbRole, lbl_806CF12C;
extern signed char lbl_806D184C, lbl_806D184D;
extern PlayerData g_playerData;
void RumbleUpdate();
#ifdef __MWERKS__
void CourseRows_SetState(CourseFlow *, int, int);
void CourseRows_Advance(CourseFlow *, int);
#else /* this namespace declares them with other types: views of the same functions */
static inline void CourseRows_SetState(CourseFlow *a0, int a1, int a2) { ((void (*)(CourseFlow *, int, int))&course_rows::CourseRows_SetState)(a0, a1, a2); }
static inline void CourseRows_Advance(CourseFlow *a0, int a1) { ((void (*)(CourseFlow *, int))&course_rows::CourseRows_Advance)(a0, a1); }
#endif
#ifdef __MWERKS__
void Sprite_SetAnimParam(CourseSprite *, int, short);
#else /* this namespace declares Sprite_SetAnimParam with other types: a view of the same object */
static inline void Sprite_SetAnimParam(CourseSprite * a0, int a1, short a2) { ((void (*)(CourseSprite *, int, short))&course_rows::Sprite_SetAnimParam)(a0, a1, a2); }
#endif
#ifdef __MWERKS__
void Sprite_SetupAnim(CourseSprite *, int, int, int);
#else /* this namespace declares Sprite_SetupAnim with other types: a view of the same object */
static inline void Sprite_SetupAnim(CourseSprite * a0, int a1, int a2, int a3) { ((void (*)(CourseSprite *, int, int, int))&course_rows::Sprite_SetupAnim)(a0, a1, a2, a3); }
#endif
#ifdef __MWERKS__
unsigned char Sprite_AdvanceAnim(CourseSprite *, float);
#else /* this namespace declares Sprite_AdvanceAnim with other types: a view of the same object */
static inline unsigned char Sprite_AdvanceAnim(CourseSprite * a0, float a1) { return (unsigned char)((unsigned char (*)(CourseSprite *, float))&course_rows::Sprite_AdvanceAnim)(a0, a1); }
#endif
#ifdef __MWERKS__
void fn_801A0550(CourseSprite *);
#else /* this namespace declares fn_801A0550 with other types: a view of the same object */
static inline void fn_801A0550(CourseSprite * a0) { ((void (*)(CourseSprite *))&course_rows::fn_801A0550)(a0); }
#endif
#ifdef __MWERKS__
void SpriteAnim_SetFlag(CourseSprite *, int);
#else /* this namespace declares SpriteAnim_SetFlag with other types: a view of the same object */
static inline void SpriteAnim_SetFlag(CourseSprite * a0, int a1) { ((void (*)(CourseSprite *, int))&course_rows::SpriteAnim_SetFlag)(a0, a1); }
#endif
#ifdef __MWERKS__
void ResCtrl_Clear(ResCtrl *);
#else /* this namespace declares ResCtrl_Clear with other types: a view of the same object */
static inline void ResCtrl_Clear(ResCtrl * a0) { ((void (*)(ResCtrl *))&course_sel::ResCtrl_Clear)(a0); }
#endif
short GetCourseShortIdByCupAndMirror(int, int);
void SetRumbleOutput(int, int);
void PlaySelectChangeSE();
void PlayDecideSE();
void *GetInputManager();
CoursePlayerInput *InputMgr_GetPlayer(void *, int);
void FlowTimer_Set(float);
void SetRumbleMode(int, int, int);
CourseParams *GetCourseSelectEntry(int);
int SetCourseParams(int, int, int, int);
void SetSyncTarget(int);
unsigned char IsSyncReached();
unsigned char *SyncSlot_GetRecv();
int GetDisplayBufferIndex();
CourseRecvSlot *PcbSlot_GetByIndex(int);
}

static inline InputState *CourseInput() {
    return SINGLETON_INSTANCE(g_pInputState);
}

static inline void SetSpritePosition(CourseSprite *sprite, float x, float y) {
    sprite->x = x;
    sprite->y = y;
}


static inline void SetWhiteAlpha(ResCtrl *ctrl, float a) {
    unsigned char alpha = (unsigned char)(int)(CourseMaxAlpha*a);
    ctrl->SetColor(0xFFFFFF00u|alpha);
}

static inline int CourseCup(int i) {
    switch (i) {
    case 0: return 7; case 1: return 1; case 2: return 8; case 3: return 2;
    case 4: return 3; case 5: return 4; case 6: return 5; case 7: return 6;
    default: return 1;
    }
}
static inline void UpdatePreview(CourseFlow *self, int selection) {
    int cup = selection / 2;
    *self->mapIdA = clFlowCourse_data_8049B388[cup][0];
    *self->mapIdB = clFlowCourse_data_8049B388[cup][1];
    ResCtrl_Clear(&self->preview);
    self->preview.resId = GetCourseShortIdByCupAndMirror(CourseCup(cup), selection % 2);
    self->preview.Show((CoursePreviewX), (CoursePreviewY), (CourseOne));
}
static inline void UpdateArrows(CourseFlow *self, const ArrowLayout *arrows) {
    self->prevArrowShown = 0;
    if (self->prevArrow) {
        float y;
        float x = arrows[self->selection].x;
        y = arrows[self->selection].y;
        SetSpritePosition(self->prevArrow, x, y);
        self->prevArrow->rotation = arrows[self->selection].angle;
        if (self->selection != 0) self->prevArrowShown = 1;
    }
    self->nextArrowShown = 0;
    if (self->nextArrow) {
        float y;
        float x = arrows[self->selection].x2;
        y = arrows[self->selection].y2;
        SetSpritePosition(self->nextArrow, x, y);
        self->nextArrow->rotation = arrows[self->selection].angle2;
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
    return CourseOne - (float)p->timer / 8.0f;
}
static inline void SetupExitSprites(CourseFlow *self) {
    if (self->left) Sprite_SetupAnim(self->left, 0x23, 1, 0);
    if (self->right) Sprite_SetupAnim(self->right, 0x26, 1, 0);
    if (self->cupName) {
        Sprite_SetupAnim(self->cupName, 0x83, 1, 0);
        Sprite_SetAnimParam(self->cupName, 0x1970, animIds[self->selection / 2]);
    }
}

}

/* 801D0C30..801D1800 share an exception table in reverse function order. */

struct CourseResource { short id; char pad02[18]; };
#include "game/types/CourseData.h"
extern "C" {
extern int g_gameMode, g_cupId, g_roundIndex, g_longRoundFlag, g_ccClass;
extern int lbl_806CF12C;
void DestroyRumbleController();
void FlowTimer_Set(float);
void SetReverseRoundFlag(int);
void FlowGuide_Close();
void SpriteSystem_ReleaseResources();
void SpriteSystem_EnsureInit();
unsigned char PCBComm_PackAndTriggerCardSnapshot();
void DebugPrintf(const char *, ...);
void PreloadResource(int);
void SetSyncTarget(int);
short *SpriteAnim_FindParam(CourseSprite *, int);
#ifdef __MWERKS__
void ResCtrl_Clear(ResCtrl *);
#else /* declared above as ResCtrl_Clear(void *): a view of the same function */
static inline void ResCtrl_Clear(ResCtrl *a0) { ((void (*)(ResCtrl *))&course_sel::ResCtrl_Clear)(a0); }
#endif
short GetCourseShortIdByCupAndMirror(int, int);
int FlowGuide_Open(int);
void InitBGM();
int SetupBgSprites(unsigned char);
void InitRumbleController(int);
}

static inline void FlowSetSpritePosition(CourseSprite *sprite, float x, float y) {
    sprite->x = x;
    sprite->y = y;
}

static inline int FlowCourseCup(int i) {
    switch (i) {
    case 0: return 7;
    case 1: return 1;
    case 2: return 8;
    case 3: return 2;
    case 4: return 3;
    case 5: return 4;
    case 6: return 5;
    case 7: return 6;
    default: return 1;
    }
}

inline CoursePulse::CoursePulse() {
    active = 0; flag = 0; timer = 0;
    sprite = new CourseSprite(0x9E, 1, (394.0f), (394.0f),
        (CourseOne), (CourseOne), (CourseZero), (CourseZero));
}
inline CourseIcon::CourseIcon(int n) {
    layer = 5;
    index = n;
    ctrl.resId = (short)(index + 0x1EC5);
    ctrl.Show((-3e+02f), (-3e+02f), (CourseOne));
    ctrl.SetColor(0xFFFFFF00);
}
inline CourseBanner::CourseBanner() : state(3), timer(0) {
    main.mode = 2;
    main.width = (CoursePageWidth);
    main.height = (4.8e+02f);
    main.Show((3.2e+02f), (2.4e+02f), (CourseOne));
    labels[0].resId = 0x1B12;
    labels[0].Show((3.2e+02f), (2.4e+02f), (CourseOne));
    labels[1].resId = 0x1B13;
    labels[1].Show((3.2e+02f), (232.0f), (CourseOne));
    main.SetColor(0);
    labels[0].SetColor(0xFFFFFF00);
    labels[1].SetColor(0xFFFFFF00);
}

static inline int FadeAlpha(int timer) {
    return (int)((CourseMaxAlpha) * ((float)timer / (5.0f)));
}
static inline int FadeOutAlpha(int timer) {
    return (int)((CourseMaxAlpha) * ((CourseOne) - (float)timer / (5.0f)));
}
/* With -inline deferred CW generates the functions at the end of the TU in
 * reverse source order, so they are defined here from last to first. */
extern "C" int FlowCourse_GetCup(int i) { return FlowCourseCup(i); }

/* Fakematch: leave duplicate sprite arguments to backend load elimination. */
#pragma push
#pragma opt_common_subs off
CourseFlow::CourseFlow() {
    int cup;
    int sel;
    int i;
    short (*mapIds)[2];
    SpriteSystem_EnsureInit();
    if (!PCBComm_PackAndTriggerCardSnapshot())
        DebugPrintf("Send card error!!  - %s %d\n", "flow_course.cpp", 0xA1);
    for (i = 0; i < 9; i++) {
        PreloadResource(course_data::clFlowCourse_data_8049B1E0[i].a);
        PreloadResource(course_data::clFlowCourse_data_8049B1E0[i].a + 6);
    }
    PreloadResource(0x196F); PreloadResource(0x197C);
    PreloadResource(0x1777); PreloadResource(0x178B);
    PreloadResource(0x1715); PreloadResource(0x171A);
    PreloadResource(0x171F); PreloadResource(0x1724);
    PreloadResource(0x1946); PreloadResource(0x1948);
    PreloadResource(0x1DEC); PreloadResource(0x1863);
    PreloadResource(0x18BA); PreloadResource(0x1EC5);
    PreloadResource(0x1EC9); PreloadResource(0x1B12); PreloadResource(0x1B14);
    if (g_gameMode == 1) SetSyncTarget(0x17); else SetSyncTarget(0x19);
    for (int i = 0; i < 18; i++) { slots[i].sprite = 0; slots[i].state = 0; }
    decided = 0; selection = 0; reverse = 0; nextFlow = -1;
    state = 0; advance = 0; timer = 0; scrollX = (CourseZero);
    left = new CourseSprite(0x24, 1, 0);
    right = new CourseSprite(0x27, 1, 0);
    cupName = 0; exiting = 0; pageHintA = 0; pageHintB = 0;
    selected = 0; centerSelected = 0; firstHalfOnly = 0; timeLeft = (2e+01f);
    FlowSetSpritePosition(left, (3.2e+02f), (213.0f));
    FlowSetSpritePosition(right, (9.6e+02f), (213.0f));
    map = new CourseSprite(0x17F, 1, (92.0f), (383.0f),
        (0.6f), (0.6f), (CourseZero), (CourseZero));
    mapIdA = SpriteAnim_FindParam(map, 0x1777);
    mapIdB = SpriteAnim_FindParam(map, 0x1780);
    sel = selection;
    cup = sel / 2;
    mapIds = course_data::clFlowCourse_data_8049B388;
    *mapIdA = mapIds[cup][0];
    *mapIdB = mapIds[cup][1];
    ResCtrl_Clear(&preview);
    preview.resId = GetCourseShortIdByCupAndMirror(FlowCourseCup(cup), sel % 2);
    preview.Show((CoursePreviewX), (CoursePreviewY), (CourseOne));
    preview.SetColor(0xFFFFFF00);
    leftFrame = new CourseSprite(0x16E, 1, (3.1e+02f), (215.0f),
        (CourseOne), (CourseOne), (CourseZero), (CourseZero));
    rightFrame = new CourseSprite(0x170, 1, (9.6e+02f), (215.0f),
        (CourseOne), (CourseOne), (CourseZero), (CourseOne));
    pulse = new CoursePulse;
    pulse->sprite->x = (418.0f);
    pulse->sprite->layer = 5;
    prevArrow = new CourseSprite(0x9C, 1, (CourseZero), (CourseZero),
        (0.7f), (0.7f), (CourseZero), (CourseOne));
    nextArrow = new CourseSprite(0x9C, 1, (CourseZero), (CourseZero),
        (0.7f), (0.7f), (CourseZero), (CourseOne));
    prevArrowShown = 0; nextArrowShown = 0;
    for (int i = 0; i < 4; i++) icons[i] = new CourseIcon(i);
    banner = new CourseBanner;
    if (g_ccClass == 0 && g_gameMode == 2) firstHalfOnly = 1;
    InputState *raw = g_pInputState;
    if (SINGLETON_INSTANCE(raw)) {
        /* The repeated singleton getter keeps its result in the loaded pointer. */
        if (!raw) raw = 0;
        raw->enabled = 1; raw->held = 0; raw->edge = 0;
    }
    FlowTimer_Set((CourseNegativeOne));
    FlowGuide_Open(0x1AE5); InitBGM(); SetupBgSprites(1);
    lbl_806CF12C = 0; InitRumbleController(1);
}

#pragma pop
#pragma push
#pragma opt_propagation off
CourseFlow::~CourseFlow() {
    DestroyRumbleController();
    if (SINGLETON_INSTANCE(g_pInputState)) {
        InputState *input = SINGLETON_INSTANCE(g_pInputState);
        input->enabled = 0;
        input->held = 0;
        input->edge = 0;
    }
    FlowTimer_Set((CourseNegativeOne));
    if (g_gameMode == 2) {
        lbl_806CF12C = selected;
        g_cupId = FlowCourseCup(selected / 2);
        SetReverseRoundFlag(reverse);
        int zero = 0;
        g_roundIndex = selected % 2 + (reverse ? 4 : zero);
        g_longRoundFlag = selected % 2;
    }
    for (int i = 0, offset = 0; i < 4; ++i, offset += sizeof(icons[0])) {
        delete *reinterpret_cast<CourseIcon **>(
            reinterpret_cast<unsigned char *>(this) + offset + offsetof(CourseFlow, icons));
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
    for (int i = 0, offset = 0; i < 18; ++i, offset += sizeof(slots[0])) {
        delete reinterpret_cast<CourseSlot *>(
            reinterpret_cast<unsigned char *>(this) + offset + offsetof(CourseFlow, slots))->sprite;
    }
    FlowGuide_Close();
    SpriteSystem_ReleaseResources();
}

#pragma pop
namespace course_update {
static inline CourseLayout *PeerCourse(const CourseRecvSlot *slot, int *out) {
    int selected = slot->Selection();
    *out = selected;
    return &clFlowCourse_data_8049B1E0[selected];
}

static inline float ShowPeerIcon(CourseIcon &icon, const CourseLayout &row, float x) {
    float alpha = CourseOne;
    icon.ctrl.Show(x + iconOffsets[icon.index][0], row.y + iconOffsets[icon.index][1], alpha);
    return alpha;
}
static inline void UpdateRemoteIcons(CourseFlow *self, float &pageX) {
    for (int i = 0, offset = 0; i < 4; ++i, offset += sizeof(self->icons[0])) {
        if (i != GetDisplayBufferIndex()) {
            int role = g_localPcbRole;
            if (PcbSlot_GetByIndex(i)->HasRole(role)) {
                int selected;
                CourseLayout *layout = PeerCourse(PcbSlot_GetByIndex(i), &selected);
                pageX = layout->x;
                float a;
                if (self->selection >= 8) pageX -= (CoursePageWidth);
                CourseIcon **slot = reinterpret_cast<CourseIcon **>(
                    reinterpret_cast<unsigned char *>(self) + offset + offsetof(CourseFlow, icons));
                CourseIcon *icon = *slot;
                a = ShowPeerIcon(*icon, *layout, pageX);
                if (self->state >= 3) a = (CourseZero);
                if (self->selection / 8 != selected / 8) a = (CourseZero);
                SetWhiteAlpha(&(*slot)->ctrl, a);
            }
        }
    }
}

}
#include "game/clFlowCourseBanner.h"
namespace course_update {
#pragma push
#pragma opt_propagation off
extern "C" int clFlowCourse_Update(CourseFlow *self) {
    RumbleUpdate();
    if (self->advance) { self->state++; self->advance = 0; }
    self->timer++;
    switch (self->state) {
    case 0:
        if (self->timer == 1) CourseRows_SetState(self, 0, 1);
        if (self->timer == 6) CourseRows_SetState(self, 1, 1);
        if (self->timer == 10) CourseRows_SetState(self, 2, 1);
        if (self->timer == 14) CourseRows_SetState(self, 3, 1);
        if (self->timer == 18) CourseRows_SetState(self, 4, 1);
        if (self->timer == 22) CourseRows_SetState(self, 5, 1);
        if (self->timer == 26) CourseRows_SetState(self, 6, 1);
        if (self->timer == 30) CourseRows_SetState(self, 7, 1);
        if (self->timer == 25) {
            self->cupName = new CourseSprite(0x84, 0, (3.2e+02f), (386.0f),
                (CourseOne), (CourseOne), (CourseZero), (CourseOne));
            Sprite_SetAnimParam(self->cupName, 0x1970, 0x196F);
        }
        if (self->timer >= 54) {
            float a = (float)(self->timer - 50) / (1e+01f);
            self->map->alpha = a; self->leftFrame->alpha = a; self->rightFrame->alpha = a;
            SetWhiteAlpha(&self->preview, a);
        }
        if (self->timer == 60) {
            FlowTimer_Set(self->timeLeft);
            lbl_806D184C = 1; lbl_806D184D = 0;
            UpdateArrows(self, courseArrows);
            CourseRows_SetState(self, 0, 2);
            for (int i = 1; i < 8; i++) CourseRows_SetState(self, i, 6);
            for (int i = 8; i < 16; i++) CourseRows_SetState(self, i, 5);
            self->pageHintA = new CourseSprite(0x25, 1, (585.0f), (2.8e+02f),
                (CourseOne), (CourseOne), (CourseZero), (CourseOne));
            self->pageHintB = new CourseSprite(0x28, 1, (704.0f), (2.8e+02f),
                (CourseOne), (CourseOne), (CourseZero), (CourseOne));
            self->advance = 1;
            SetRumbleOutput(0, 1); SetRumbleOutput(1, 1);
            if (self->firstHalfOnly) {
                self->pageHintA->alpha = (CourseZero);
                self->pageHintB->alpha = (CourseZero);
            }
        }
        break;
    case 1: {
        int previous = self->selection;
        if (CourseInput()) {
            InputState *in = CourseInput();
            self->selection += in->dir;
            if (self->selection > 15) self->selection = 15;
            if (self->selection < 0) self->selection = 0;
            if (self->firstHalfOnly && self->selection > 7) self->selection = 7;
        }
        if (previous != self->selection) {
            CourseRows_SetState(self, previous, 6);
            CourseRows_SetState(self, self->selection, 2);
            UpdatePreview(self, self->selection);
            UpdateArrows(self, courseArrows);
            if (previous == 7 && self->selection == 8) {
                self->state = 98; self->timer = 0;
                self->prevArrowShown = 0; self->nextArrowShown = 0;
            }
            if (previous == 8 && self->selection == 7) {
                self->state = 99; self->timer = 0;
                self->prevArrowShown = 0; self->nextArrowShown = 0;
            }
            if (self->cupName) {
                delete self->cupName;
                self->cupName = new CourseSprite(0x1BF, 0, 0);
                Sprite_SetAnimParam(self->cupName, 0x1970, animIds[self->selection / 2]);
                fn_801A0550(self->cupName);
                SetSpritePosition(self->cupName, (3.2e+02f), (386.0f));
                SpriteAnim_SetFlag(self->cupName, 1);
            }
            PlaySelectChangeSE(); lbl_806CF12C = self->selection;
        }
        if (InputMgr_GetPlayer(GetInputManager(), 0)->Test(0x400)) {
            self->reverse = 1; ShowPulse(self->pulse);
        } else { self->reverse = 0; HidePulse(self->pulse); }
        int next = self->nextFlow;
        switch (next) {
        case -1: {
            self->timeLeft -= (CourseFrameStep);
            InputMgr_GetPlayer(GetInputManager(), 0);
            if (CourseInput()->held == 1 || self->timeLeft < (CourseZero)) {
                SetRumbleMode(0, 1, 1);
                if (CourseInput()) {
                    InputState *input = CourseInput();
                    input->enabled = 0; input->held = 0; input->edge = 0;
                }
                CourseParams *params = GetCourseSelectEntry(self->selection);
                lbl_806CF12C = self->selection;
                SetCourseParams(params->cup, params->round, params->variant, self->reverse);
                int zero = 0;
                g_roundIndex = self->selection % 2 + (self->reverse ? 4 : zero);
                if (g_gameMode == 1) self->nextFlow = 0x26; else self->decided = 1;
                self->timeLeft = (CourseNegativeOne);
                PlayDecideSE(); lbl_806D184C = -1;
                self->prevArrowShown = 0; self->nextArrowShown = 0;
            }
            FlowTimer_Set(self->timeLeft);
            next = self->nextFlow;
            break;
        }
        default: break;
        }
        if (next != -1 || self->decided) {
            CourseRows_SetState(self, self->selection, 3);
            delete self->pageHintA; delete self->pageHintB;
            self->pageHintA = 0; self->pageHintB = 0; self->timer = 0;
            if (g_gameMode == 2) {
                CourseBanner *banner = self->banner;
                if (banner->state == 3) { banner->state = 0; banner->timer = 0; }
                self->advance = 1;
            } else {
                self->state = 4;
                for (int i = 0; i < 18; i++)
                    if (i != self->selection) CourseRows_SetState(self, i, 7);
            }
        }
        break;
    }
    case 2:
        SetSyncTarget(0x1A);
        if (IsSyncReached()) {
            if (g_playerData.volumeFlag) self->nextFlow = 0x21;
            else self->nextFlow = 0x22;
            CourseBanner *banner = self->banner;
            if (banner->state == 0 || banner->state == 1) {
                banner->state = 2; banner->timer = 0;
            }
        }
        if (self->nextFlow != -1) {
            self->selected = PCB_CHOICE_TRACK(*(unsigned short *)SyncSlot_GetRecv());
            self->reverse = (SyncSlot_GetRecv()[1] >> 3) & 1;
            CoursePulse *pulse = self->pulse;
            if (pulse) {
                if (self->reverse == 0) DeactivatePulse(pulse); else ActivatePulse(pulse);
            }
            UpdatePreview(self, self->selected);
            self->timer = 0; self->advance = 1;
        }
        break;
    case 3:
        if (self->timer < 5) break;
        if (self->timer == 5) {
            for (int i = 0; i < 18; i++) if (i != self->selected) CourseRows_SetState(self, i, 7);
            CourseRows_SetState(self, self->selected, 3);
        }
        if (self->timer <= 10) {
            float a = (CourseOne) - (float)(self->timer - 5) / (5.0f);
            self->leftFrame->alpha = a; self->rightFrame->alpha = a;
        }
        if (self->timer < 20) break;
        if (self->timer <= 30) {
            float t = (float)(self->timer - 20) / (1e+01f);
            float y = clFlowCourse_data_8049B1E0[self->selected].y +
                t * (218.0f - clFlowCourse_data_8049B1E0[self->selected].y);
            float x;
            if (self->selection > 8) {
                float from = clFlowCourse_data_8049B1E0[self->selected].x - (CoursePageWidth);
                x = from + t * ((3.2e+02f) - from);
            } else {
                x = clFlowCourse_data_8049B1E0[self->selected].x +
                    t * (320.0f - clFlowCourse_data_8049B1E0[self->selected].x);
            }
            SetSpritePosition(self->slots[self->selected].sprite, x, y);
        }
        if (self->timer == 30) self->centerSelected = 1;
        if (self->timer == 120) {
            CourseRows_SetState(self, self->selected, 4);
            SetupExitSprites(self);
            self->exiting = 1; self->timer = 0; self->state = 5;
        }
        break;
    case 4:
        if (self->timer <= 5 && self->leftFrame->alpha > (CourseZero)) {
            float a = (CourseOne) - (float)self->timer / (5.0f);
            self->leftFrame->alpha = a; self->rightFrame->alpha = a;
        }
        if (self->timer > 42) {
            CourseRows_SetState(self, self->selection, 4); SetupExitSprites(self);
            self->exiting = 1; self->advance = 1; self->timer = 0;
        }
        break;
    case 5:
        if (self->timer <= 5) {
            float a = (CourseOne) - (float)self->timer / (5.0f);
            self->map->alpha = a;
            SetWhiteAlpha(&self->preview, a);
            HidePulse(self->pulse);
        }
        if (self->timer >= 30) {
            SetRumbleOutput(0, 0); SetRumbleOutput(1, 0);
            return self->nextFlow;
        }
        break;
    case 98:
        self->scrollX = -((32.0f) * (float)self->timer);
        {
            CourseSprite *sprite;
            CourseLayout *row;
            int i, slotOffset, rowOffset;
            for (i = 0, slotOffset = 0, rowOffset = 0; i < 18;
                 slotOffset += sizeof(self->slots[0]), rowOffset += sizeof(CourseLayout), ++i) {
                sprite = reinterpret_cast<CourseSlot *>(
                    reinterpret_cast<unsigned char *>(self) + slotOffset + offsetof(CourseFlow, slots))->sprite;
                row = reinterpret_cast<CourseLayout *>(
                    reinterpret_cast<unsigned char *>(clFlowCourse_data_8049B1E0) + rowOffset);
                if (sprite) sprite->x = self->scrollX + row->x;
            }
        }
        if (self->leftFrame) self->leftFrame->x = (3.1e+02f) + self->scrollX;
        if (self->rightFrame) self->rightFrame->x = (9.6e+02f) + self->scrollX;
        if (self->timer >= 20) { self->state = 1; UpdateArrows(self, courseArrows); }
        break;
    case 99:
        self->scrollX = (32.0f) * (float)self->timer + (-6.4e+02f);
        {
            CourseSprite *sprite;
            CourseLayout *row;
            int i, slotOffset, rowOffset;
            for (i = 0, slotOffset = 0, rowOffset = 0; i < 18;
                 slotOffset += sizeof(self->slots[0]), rowOffset += sizeof(CourseLayout), ++i) {
                sprite = reinterpret_cast<CourseSlot *>(
                    reinterpret_cast<unsigned char *>(self) + slotOffset + offsetof(CourseFlow, slots))->sprite;
                row = reinterpret_cast<CourseLayout *>(
                    reinterpret_cast<unsigned char *>(clFlowCourse_data_8049B1E0) + rowOffset);
                if (sprite) sprite->x = self->scrollX + row->x;
            }
        }
        if (self->leftFrame) self->leftFrame->x = (3.1e+02f) + self->scrollX;
        if (self->rightFrame) self->rightFrame->x = (9.6e+02f) + self->scrollX;
        if (self->timer >= 20) { self->state = 1; UpdateArrows(self, courseArrows); }
        break;
    }
    if (self->left) {
        if (!Sprite_AdvanceAnim(self->left, (CourseAnimStep)) && !self->exiting) {
            Sprite_SetupAnim(self->left, 0x16D, 1, 0); SpriteAnim_SetFlag(self->left, 1);
        }
        SetSpritePosition(self->left, (3.2e+02f) + self->scrollX, (213.0f));
    }
    if (self->right) {
        if (!Sprite_AdvanceAnim(self->right, (CourseAnimStep)) && !self->exiting) {
            Sprite_SetupAnim(self->right, 0x16F, 1, 0); SpriteAnim_SetFlag(self->right, 1);
        }
        SetSpritePosition(self->right, (9.6e+02f) + self->scrollX, (213.0f));
    }
    if (self->cupName && !Sprite_AdvanceAnim(self->cupName, (CourseAnimStep)) && !self->exiting) {
        Sprite_SetupAnim(self->cupName, 0x1BF, 0, 0);
        Sprite_SetAnimParam(self->cupName, 0x1970, 0x196F);
        fn_801A0550(self->cupName); SpriteAnim_SetFlag(self->cupName, 1);
    }
    if (self->pageHintA) {
        Sprite_AdvanceAnim(self->pageHintA, (CourseAnimStep));
        self->pageHintA->x = (585.0f) + self->scrollX;
    }
    if (self->pageHintB) {
        Sprite_AdvanceAnim(self->pageHintB, (CourseAnimStep));
        self->pageHintB->x = (704.0f) + self->scrollX;
    }
    if (self->leftFrame) Sprite_AdvanceAnim(self->leftFrame, (CourseAnimStep));
    if (self->rightFrame) Sprite_AdvanceAnim(self->rightFrame, (CourseAnimStep));
    if (self->map) Sprite_AdvanceAnim(self->map, (CourseAnimStep));
    CoursePulse *p = self->pulse;
    if (p && p->active) {
        if (p->timer <= 8) {
            p->sprite->alpha = PulseAlpha(p);
            if (p->timer++ == 8 && p->flag) { p->active = 0; p->flag = 0; }
        }
        Sprite_AdvanceAnim(p->sprite, (CourseAnimStep));
    }
    if (self->prevArrow) Sprite_AdvanceAnim(self->prevArrow, (CourseAnimStep));
    if (self->nextArrow) Sprite_AdvanceAnim(self->nextArrow, (CourseAnimStep));
    for (int i = 0; i < 18; i++) CourseRows_Advance(self, i);
    if (self->centerSelected == 1 && self->slots[self->selected].sprite) {
        SetSpritePosition(self->slots[self->selected].sprite, (3.2e+02f), (218.0f));
    }
    if (g_gameMode == 2) {
        float pageX;
        UpdateRemoteIcons(self, pageX);
        if (self->banner) fn_801D1684(self->banner);
    }
    return -1;
}
#pragma pop

}
namespace course_draw {
extern "C" {
void Draw__12clFlowCourseFv(ItemSelectView *self)
{
    LinkBanner *b;
    int i;
    int j;

    if (self->bg != 0) {
        SpriteAnim_Draw(self->bg);
    }
    if (self->frame != 0) {
        SpriteAnim_Draw(self->frame);
    }
    if (self->arrowL != 0) {
        SpriteAnim_Draw(self->arrowL);
    }
    if (self->title != 0) {
        SpriteAnim_Draw(self->title);
    }
    if (self->cursor != 0) {
        SpriteAnim_Draw(self->cursor);
    }
    if (self->arrowR != 0) {
        SpriteAnim_Draw(self->arrowR);
    }
    if (self->help != 0) {
        SpriteAnim_Draw(self->help);
    }
    if (self->timer != 0) {
        SpriteAnim_Draw(self->timer);
    }
    SpriteHandle_DrawOnce(self->fade, 5);
    if (self->badge != 0 && self->badge->visible) {
        SpriteAnim_Draw(self->badge->sprite);
    }
    for (i = 0; i < 18; i++) {
        if (i != self->selected && self->items[i].sprite != 0) {
            SpriteAnim_Draw(self->items[i].sprite);
        }
    }
    if (self->items[self->selected].sprite != 0) {
        SpriteAnim_Draw(self->items[self->selected].sprite);
    }
    if (self->extra0 != 0 && self->showExtra0) {
        SpriteAnim_Draw(self->extra0);
    }
    if (self->extra1 != 0 && self->showExtra1) {
        SpriteAnim_Draw(self->extra1);
    }
    if (g_gameMode == 2) {
        for (j = 0; j < 4; j++) {
            SpriteHandle_DrawOnce(self->players[j], self->players[j]->layer);
        }
        b = self->banner;
        if (b != 0 && b->state != 3) {
            SpriteHandle_DrawOnce(b->ctrl0, 6);
            SpriteHandle_DrawOnce(b->ctrl1, 6);
            SpriteHandle_DrawOnce(b->ctrl2, 6);
        }
    }
}

}
}
namespace course_rows {
extern "C" int CourseRows_SetState(CourseRows *self, int index, int state) {
    CourseRow *row = &self->rows[index];
    if (state != 5) {
        if (state == 1) { if (row->state != 0) return 0; }
        else { if (row->state == 0) return 0; }
    }
    row->state = state;
    switch(state) {
    case 1: {
        RowAnimation *animations = clFlowCourse_data_8049B348;
        RowLayout *layout = &clFlowCourse_data_8049B1E0[index];
        if (!row->sprite) row->sprite = new AnimSprite(animations[1].resource,0,0);
        else Sprite_SetupAnim(row->sprite, animations[1].resource,0,0);
        Sprite_SetAnimParam(row->sprite,0x19AC,layout->a);
        Sprite_SetAnimParam(row->sprite,0x19B0,layout->b);
        Sprite_SetAnimParam(row->sprite,0x19AE,layout->c);
        fn_801A0550(row->sprite);
        SetRowScale(row->sprite,animations[1].scale);
        row->sprite->SetPos(layout->x + self->x,layout->y);
        break;
    }
    case 2: {
        RowAnimation *animations = clFlowCourse_data_8049B348;
        RowLayout *layout = &clFlowCourse_data_8049B1E0[index];
        if (!row->sprite) row->sprite = new AnimSprite(animations[2].resource,0,0);
        else Sprite_SetupAnim(row->sprite, animations[2].resource,0,0);
        Sprite_SetAnimParam(row->sprite,0x19AC,layout->a);
        Sprite_SetAnimParam(row->sprite,0x19B0,layout->b);
        Sprite_SetAnimParam(row->sprite,0x19AE,layout->c);
        fn_801A0550(row->sprite);
        SetRowScale(row->sprite,animations[2].scale);
        row->sprite->SetPos(layout->x + self->x,layout->alternateY);
        SpriteAnim_SetFlag(row->sprite,1);
        break;
    }
    case 3: {
        RowAnimation *animations = clFlowCourse_data_8049B348;
        RowLayout *layout = &clFlowCourse_data_8049B1E0[index];
        if (!row->sprite) row->sprite = new AnimSprite(animations[3].resource,0,0);
        else Sprite_SetupAnim(row->sprite, animations[3].resource,0,0);
        Sprite_SetAnimParam(row->sprite,0x19AC,layout->a);
        Sprite_SetAnimParam(row->sprite,0x19B0,layout->b);
        Sprite_SetAnimParam(row->sprite,0x19AE,layout->c);
        fn_801A0550(row->sprite);
        SetRowScale(row->sprite,animations[3].scale);
        row->sprite->SetPos(layout->x + self->x,layout->alternateY);
        break;
    }
    case 4: {
        RowAnimation *animations = clFlowCourse_data_8049B348;
        RowLayout *layout = &clFlowCourse_data_8049B1E0[index];
        if (!row->sprite) row->sprite = new AnimSprite(animations[4].resource,0,0);
        else Sprite_SetupAnim(row->sprite, animations[4].resource,0,0);
        Sprite_SetAnimParam(row->sprite,0x19AC,layout->a);
        Sprite_SetAnimParam(row->sprite,0x19B0,layout->b);
        Sprite_SetAnimParam(row->sprite,0x19AE,layout->c);
        fn_801A0550(row->sprite);
        SetRowScale(row->sprite,animations[4].scale);
        row->sprite->SetPos(layout->x + self->x,layout->alternateY);
        break;
    }
    case 5: {
        RowAnimation *animations = clFlowCourse_data_8049B348;
        RowLayout *layout = &clFlowCourse_data_8049B1E0[index];
        if (!row->sprite) row->sprite = new AnimSprite(animations[5].resource,0,0);
        else Sprite_SetupAnim(row->sprite, animations[5].resource,0,0);
        Sprite_SetAnimParam(row->sprite,0x19AC,layout->a);
        Sprite_SetAnimParam(row->sprite,0x19B0,layout->b);
        Sprite_SetAnimParam(row->sprite,0x19AE,layout->c);
        fn_801A0550(row->sprite);
        SetRowScale(row->sprite,animations[5].scale);
        row->sprite->SetPos(layout->x + self->x,layout->y);
        SpriteAnim_SetFlag(row->sprite,1);
        break;
    }
    case 6: {
        RowAnimation *animations = clFlowCourse_data_8049B348;
        RowLayout *layout = &clFlowCourse_data_8049B1E0[index];
        if (!row->sprite) row->sprite = new AnimSprite(animations[6].resource,0,0);
        else Sprite_SetupAnim(row->sprite, animations[6].resource,0,0);
        Sprite_SetAnimParam(row->sprite,0x19AC,layout->a);
        Sprite_SetAnimParam(row->sprite,0x19B0,layout->b);
        Sprite_SetAnimParam(row->sprite,0x19AE,layout->c);
        fn_801A0550(row->sprite);
        SetRowScale(row->sprite,animations[6].scale);
        row->sprite->SetPos(layout->x + self->x,layout->y);
        SpriteAnim_SetFlag(row->sprite,1);
        break;
    }
    case 7: {
        RowAnimation *animations = clFlowCourse_data_8049B348;
        RowLayout *layout = &clFlowCourse_data_8049B1E0[index];
        if (!row->sprite) row->sprite = new AnimSprite(animations[7].resource,0,0);
        else Sprite_SetupAnim(row->sprite, animations[7].resource,0,0);
        Sprite_SetAnimParam(row->sprite,0x19AC,layout->a);
        Sprite_SetAnimParam(row->sprite,0x19B0,layout->b);
        Sprite_SetAnimParam(row->sprite,0x19AE,layout->c);
        fn_801A0550(row->sprite);
        SetRowScale(row->sprite,animations[7].scale);
        row->sprite->SetPos(layout->x + self->x,layout->y);
        break;
    }
    }
    return 1;
}

extern "C" int CourseRows_Advance(CourseRows *self, int index) {
    CourseRow *row = &self->rows[index];
    if (!row->sprite) return 0;
    if (Sprite_AdvanceAnim(row->sprite,(CourseAnimStep)) == 1) return 1;
    switch(row->state) {
    case 1: {
        RowAnimation *animations = clFlowCourse_data_8049B348;
        RowLayout *layout = &clFlowCourse_data_8049B1E0[index];
        if (!row->sprite) row->sprite = new AnimSprite(animations[5].resource,0,0);
        else Sprite_SetupAnim(row->sprite, animations[5].resource,0,0);
        Sprite_SetAnimParam(row->sprite,0x19AC,layout->a);
        Sprite_SetAnimParam(row->sprite,0x19B0,layout->b);
        Sprite_SetAnimParam(row->sprite,0x19AE,layout->c);
        fn_801A0550(row->sprite);
        SetRowScale(row->sprite,animations[5].scale);
        row->sprite->SetPos(layout->x + self->x,layout->y);
        SpriteAnim_SetFlag(row->sprite,1);
        break;
    }
    case 2: break;
    case 3: {
        RowAnimation *animations = clFlowCourse_data_8049B348;
        RowLayout *layout = &clFlowCourse_data_8049B1E0[index];
        if (!row->sprite) row->sprite = new AnimSprite(animations[2].resource,0,0);
        else Sprite_SetupAnim(row->sprite, animations[2].resource,0,0);
        Sprite_SetAnimParam(row->sprite,0x19AC,layout->a);
        Sprite_SetAnimParam(row->sprite,0x19B0,layout->b);
        Sprite_SetAnimParam(row->sprite,0x19AE,layout->c);
        fn_801A0550(row->sprite);
        SetRowScale(row->sprite,animations[2].scale);
        row->sprite->SetPos(layout->x + self->x,layout->alternateY);
        SpriteAnim_SetFlag(row->sprite,1);
        break;
    }
    case 4:
    case 7:
        delete row->sprite;
        row->state = 0;
        row->sprite = 0;
        return 0;
    }
    return 1;
}

}
namespace course_sel {
extern "C" {
void CourseSel_SetCourse(CourseSel *sel, int index) {
    int cup = index / 2;
    int cupId;

    *sel->nameA = clFlowCourse_data_8049B388[cup].first;
    *sel->nameB = clFlowCourse_data_8049B388[cup].second;
    ResCtrl_Clear(&sel->course);
    switch (cup) {
    case 0:
        cupId = 7;
        break;
    case 1:
        cupId = 1;
        break;
    case 2:
        cupId = 8;
        break;
    case 3:
        cupId = 2;
        break;
    case 4:
        cupId = 3;
        break;
    case 5:
        cupId = 4;
        break;
    case 6:
        cupId = 5;
        break;
    case 7:
        cupId = 6;
        break;
    default:
        cupId = 1;
        break;
    }
    sel->course = GetCourseShortIdByCupAndMirror(cupId, index % 2);
    sel->dirty = 1;
    sel->fadeE8 = (CoursePreviewX);
    sel->fadeEC = (CoursePreviewY);
    sel->fadeF0 = (CourseOne);
}

}
}
extern "C" {
extern const float CoursePageWidth = 640.0f;
extern const float CourseOne = 1.0f;
extern const float CourseZero = 0.0f;
extern const float CourseMaxAlpha = 255.0f;
extern const float CoursePreviewX = 265.0f;
extern const float CoursePreviewY = 388.0f;
extern const float CourseAnimStep = 0.0165f;
extern const float CourseFrameStep = 0.0166666675f;
extern const float CourseNegativeOne = -1.0f;
}
