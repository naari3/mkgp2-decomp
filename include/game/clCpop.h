#ifndef GAME_CLCPOP_H
#define GAME_CLCPOP_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

extern "C" {

void clCpopFail_Preload(void);
void clCpopSuccess_Preload(void);

}

/* The card prompt shown on the challenge result (game/clCpop.cpp):
 * clCpopSuccess when the challenge was cleared, else clCpopFail. */
#include "game/types/clYTaskInterface.h"
extern "C++" { /* includers may wrap this header in extern "C" */
#include <memory>
}

class clCTaskManager;
class clIntCounter;
class clFloatCounter;

/* clCpopSuccess::state */
enum CpopState { CPOP_INTRO, CPOP_HOLD };

/* Card logo that zooms in, pulses and then glows (vtable __vt__13clCpopSuccess). */
struct clCpopSuccess : clCTaskInterface {
    int layer;
    int state;
    clIntCounter *alpha;
    clFloatCounter *scale;
    clCpopSuccess(int layer_, int id_);
    ~clCpopSuccess();
    void Finish() { delete this; }
    void Update();
    void Draw();
    void Intro();
    void StepWord();
    void Hold();
};

/* Task list host that runs one clCpopFail1 (vtable __vt__10clCpopFail). */
struct clCpopFail : clCTaskInterface {
    std::auto_ptr<clCTaskManager> list;
    clCpopFail(int layer_, int id_);
    ~clCpopFail();
    void Finish() { delete this; }
    void Update();
    void Draw();
};

#endif /* GAME_CLCPOP_H */
