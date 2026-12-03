#ifndef GAME_CLFLOWCOURSE_H
#define GAME_CLFLOWCOURSE_H
#include "game/FlowScene.h"

#include "game/types/Sprite.h"

struct CoursePulse {
    Sprite *sprite;
    unsigned char active, flag;
    char pad06[2];
    int timer;
    CoursePulse();
    ~CoursePulse() { delete sprite; }
};

struct CourseIcon {
    ResCtrl ctrl;
    int layer;
    int index;
    CourseIcon(int);
};

#include "game/types/CourseBanner.h"

struct CourseBase {
#ifdef CLFLOWCOURSE_REAL_VTABLE
    /* The merged course TU (clFlowCourse.cpp) emits the real vtable and RTTI;
     * it renames CourseBase/CourseFlow to clFlowProcess/clFlowCourse. */
    CourseBase();
    virtual ~CourseBase();
#else
    virtual void _keyBase();
    CourseBase();
    ~CourseBase();
#endif
};

struct CourseSlot { Sprite *sprite; int state; };  /* same layout as CourseRow */
struct CourseFlow : CourseBase {
    unsigned char decided, advance, exiting, pad07;  /* decided: leave to the default next flow */
    int selection, state, timer;
    float scrollX, timeLeft;
    int reverse, nextFlow;
    CourseSlot slots[18];
    Sprite *left, *right;
    Sprite *pageHintA, *pageHintB;  /* hidden when only the first page (0..7) is selectable */
    Sprite *cupName;                /* anim param = cup of the selection (selection / 2) */
    Sprite *map;
    short *mapIdA, *mapIdB;
    ResCtrl preview;
    Sprite *leftFrame, *rightFrame;
    CoursePulse *pulse;
    Sprite *prevArrow, *nextArrow;
    unsigned char prevArrowShown, nextArrowShown, pad142[2];
    CourseIcon *icons[4];
    CourseBanner *banner;
    int selected;
    unsigned char centerSelected, firstHalfOnly;  /* centerSelected: pin the chosen slot to the centre */  /* 50cc in game mode 2: only selections 0..7 */
#ifdef CLFLOWCOURSE_REAL_VTABLE
    CourseFlow();
    virtual ~CourseFlow();
    virtual int Update();
    virtual void Draw();
#else
    virtual void _keyCourse();
    CourseFlow();
    ~CourseFlow();
#endif
};

extern "C" int FlowCourse_GetCup(int);
extern "C" void CourseBanner_Update(CourseBanner *);

typedef char CourseSpriteSizeCheck[sizeof(void *) != 4 || sizeof(Sprite) == 0x30 ? 1 : -1];
typedef char CourseIconSizeCheck[sizeof(CourseIcon) == 0x60 ? 1 : -1];
typedef char CourseBannerSizeCheck[sizeof(CourseBanner) == 0x110 ? 1 : -1];
typedef char CourseFlowSizeCheck[sizeof(void *) != 4 || sizeof(CourseFlow) == 0x160 ? 1 : -1];
#endif
