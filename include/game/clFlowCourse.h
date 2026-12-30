#ifndef GAME_CLFLOWCOURSE_H
#define GAME_CLFLOWCOURSE_H

#include "game/FlowScene.h"
#include "game/sprite/Sprite.h"
#include "game/types/clFlowProcess.h"
#include "game/types/CourseBanner.h"

/* The reverse mark that fades in while CANCEL is held (8 frames). */
struct CoursePulse {
    Sprite *sprite;
    unsigned char active, fadingOut;
    int timer;
    CoursePulse();
    ~CoursePulse() { delete sprite; }
    /* flow_course.cpp */
    inline void FadeIn();
    inline void FadeOut();
    inline void Update();
    inline float GetAlpha();
};

struct CourseIcon {
    ResCtrl ctrl;
    int layer;
    int index;
    CourseIcon(int);
};

struct CourseSlot { Sprite *sprite; int state; };
/* The course select flow scene (game/flow_course.cpp). */
struct clFlowCourse : clFlowProcess {
    /* state. advance steps to the next number, so the order matters. Versus
     * goes SELECT, VS_SYNC (wait for the other cabinets), VS_SHOW_PICK (the
     * synced track moves to the centre), EXIT; the other modes go SELECT,
     * DECIDED (state set directly), EXIT. */
    enum State {
        STATE_INTRO = 0,
        STATE_SELECT = 1,
        STATE_VS_SYNC = 2,
        STATE_VS_SHOW_PICK = 3,
        STATE_DECIDED = 4,
        STATE_EXIT = 5,
        STATE_SCROLL_NEXT = 98, /* to the second page */
        STATE_SCROLL_PREV = 99
    };
    /* CourseSlot::state (SetRowState, AdvanceRow). Each state plays the
     * row animation of the same number; when an animation ends, APPEAR
     * moves on to IDLE and CHOSEN to SELECTED, while LEAVE and DISMISS
     * free the sprite. IDLE can be set on an empty row; APPEAR only on an
     * empty one, every other state only on a shown one. */
    enum RowState {
        ROW_NONE = 0,
        ROW_APPEAR = 1,
        ROW_SELECTED = 2,   /* under the cursor */
        ROW_CHOSEN = 3,
        ROW_LEAVE = 4,      /* the chosen row leaves with the screen */
        ROW_IDLE = 5,
        ROW_UNSELECTED = 6, /* the cursor left it */
        ROW_DISMISS = 7     /* another row was chosen: goes away */
    };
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
    void MoveSelection();
    void ShowCupName();
    void TickVsSync();
    virtual void Draw();
    int SetRowState(int index, int state);  /* a course slot's sprite and state */
    int AdvanceRow(int index);
    void SetCourse(int index);
private:
    void TickDecision();  /* the selecting state's countdown, inlined into Update */
    void UpdateRemoteIcons(float &pageX);
    inline void UpdatePreview(int track);
    inline void UpdateArrows(const struct ArrowLayout *arrows);
    inline void SetupExitSprites();
    void FadeFrames(float alpha);
    void BeginScroll(State scroll);
    void ScrollFrames();
};

int FlowCourse_GetCup(int);

typedef char CourseSpriteSizeCheck[sizeof(void *) != 4 || sizeof(Sprite) == 0x30 ? 1 : -1];
typedef char CourseIconSizeCheck[sizeof(CourseIcon) == 0x60 ? 1 : -1];
typedef char CourseBannerSizeCheck[sizeof(CourseBanner) == 0x110 ? 1 : -1];
typedef char clFlowCourseSizeCheck[sizeof(void *) != 4 || sizeof(clFlowCourse) == 0x160 ? 1 : -1];
#endif
