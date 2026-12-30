#ifndef GAME_TYPES_CLSTARTNUM_H
#define GAME_TYPES_CLSTARTNUM_H

#include "game/types/clYTaskInterface.h"
#include "game/types/clCounters.h"
#include <memory>
#include "game/SpriteHandle.h"

/* The countdown sprites: number n (1..3) is RES_START_NUMBER_0 + n. */
enum StartNumResource {
    RES_START_NUMBER_0 = 0x13A2,
    RES_START_GO = 0x13A6,
    RES_START_GO_GLOW = 0x13AF   /* "GO!" in white (tpl2_goal_a.tpl): clStartGo releases it but never loads it */
};

struct clStartGo : clCTaskInterface {
    /* state: the "GO" popup's steps */
    enum State {
        STATE_ZOOM_IN = 0,
        STATE_FLASH = 1,
        STATE_ZOOM_OUT = 2,
        STATE_DONE = 3
    };
    int layer;
    int state;
    int sprites[2];
    std::auto_ptr<clIntCounter> scale;  /* in STATE_FLASH the flash's alpha */
    std::auto_ptr<clIntCounter> unusedFade; /* set once, never read */
    std::auto_ptr<clIntCounter> alpha;
    clStartGo(int layer_, int id_);
    ~clStartGo();
    void SetVisible(int i, int on) { SpriteHandle_SetVisible(sprites[i], on); }
    void Finish() { delete this; }
    void run();
    void Draw();
};

struct clStartNum : clCTaskInterface {
    /* state: a countdown number's steps: two halves slide together, flash,
     * then grow and fade */
    enum State {
        STATE_SLIDE_IN = 0,
        STATE_JOIN = 1,
        STATE_FLASH = 2,
        STATE_ZOOM_OUT = 3,
        STATE_DONE = 4
    };
    int layer;
    int state;
    int sprites[3];
    int number;
    std::auto_ptr<clIntCounter> fade;   /* in STATE_SLIDE_IN the halves' distance, then the alpha */
    std::auto_ptr<clIntCounter> scale;
    clStartNum(int number_, int layer_, int id_)
        : clCTaskInterface(id_), layer(layer_), state(0), number(number_), fade(new clIntCounter),
          scale(new clIntCounter) {
        if (number > 3 && number < 1) { /* never true; the target tests it so */
            number = 3;
        }
        fade->Set(0x190, 0, 10);
        ResCtrl rc;
        rc.resId = number + RES_START_NUMBER_0;
        sprites[0] = rc.CreateHandle(layer);
        sprites[1] = rc.CreateHandle(layer);
        rc.mode = RESCTRL_TEV_TINT;
        sprites[2] = rc.CreateHandle(layer);
        SpriteHandle_SetVisible(sprites[2], 0);
    }
    ~clStartNum();
    void Finish() { delete this; }
    void run();
    void Draw();
};

#endif
