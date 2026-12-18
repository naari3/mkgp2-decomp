#ifndef GAME_CLFLOWCOURSE_H
#define GAME_CLFLOWCOURSE_H
#include "game/FlowScene.h"

#include "game/types/Sprite.h"
#include "game/types/clFlowProcess.h"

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

struct CourseSlot { Sprite *sprite; int state; };  /* same layout as CourseRow */
/* The course select flow scene (game/clFlowCourse.cpp). */
struct clFlowCourse : clFlowProcess {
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
    clFlowCourse();
    virtual ~clFlowCourse();
    virtual int Update();
    virtual void Draw();
};

extern "C" int FlowCourse_GetCup(int);
extern "C" void CourseBanner_Update(CourseBanner *);

typedef char CourseSpriteSizeCheck[sizeof(void *) != 4 || sizeof(Sprite) == 0x30 ? 1 : -1];
typedef char CourseIconSizeCheck[sizeof(CourseIcon) == 0x60 ? 1 : -1];
typedef char CourseBannerSizeCheck[sizeof(CourseBanner) == 0x110 ? 1 : -1];
typedef char clFlowCourseSizeCheck[sizeof(void *) != 4 || sizeof(clFlowCourse) == 0x160 ? 1 : -1];
#endif
