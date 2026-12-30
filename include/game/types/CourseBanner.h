#ifndef GAME_TYPES_COURSEBANNER_H
#define GAME_TYPES_COURSEBANNER_H

/*
 * The link-play banner over the course select (clFlowCourse) and the battle
 * continue screen: a dark full-screen quad and two labels (0x1B12, 0x1B13)
 * that fade in (state 0), hold (1), fade out (2) and stay hidden (3).
 * CourseBanner::Update (include/game/clFlowCourseBanner.h) steps it.
 * Each unit defines the inline constructor with its own .sdata2 constants.
 */
#include "game/types/ResCtrl.h"

struct CourseBanner {
    enum State {
        STATE_FADE_IN = 0,
        STATE_SHOWN = 1,
        STATE_FADE_OUT = 2,
        STATE_HIDDEN = 3
    };
    int state;
    int timer;
    ResCtrl main;
    ResCtrl labels[2];
    CourseBanner();
    void Update();
    void Draw();
    void FadeIn();
    void FadeOut();
};

#endif /* GAME_TYPES_COURSEBANNER_H */
