#ifndef GAME_CLCPOP_H
#define GAME_CLCPOP_H
#include "game/types/clYTaskInterface.h"
#include <memory>

void clCpopFail_Preload(void);
void clCpopSuccess_Preload(void);

/* The large word shown on the challenge result (game/clCpop.cpp):
 * clCpopSuccess when the challenge was cleared, else clCpopFail. */
extern "C++" { /* includers may wrap this header in extern "C" */
}

class clCTaskManager;
class clIntCounter;
class clFloatCounter;

/* clCpopSuccess::state */
enum CpopState {
    CPOP_INTRO, /* bounces in and stays for about 80 frames */
    CPOP_LEAVE  /* squashes and flies apart */
};

/* The word for a cleared challenge: zooms in, stays, then flies apart (vtable
 * __vt__13clCpopSuccess). */
struct clCpopSuccess : clCTaskInterface {
    int layer;
    int state;
    clIntCounter *alpha;   /* [4]: the word, its white tint, the glowing copies; [3] unused */
    clFloatCounter *scale; /* [5]: the word's x and y, the copies' x and y, how far apart they are */
    clCpopSuccess(int layer_, int id_);
    ~clCpopSuccess();
    void Finish() { delete this; }
    void run();
    void Draw();
    void Intro();
    void StepWord();
    void Leave();
};

/* Task list host that runs one clCpopFail1 (vtable __vt__10clCpopFail). */
struct clCpopFail : clCTaskInterface {
    std::auto_ptr<clCTaskManager> list;
    clCpopFail(int layer_, int id_);
    ~clCpopFail();
    void Finish() { delete this; }
    void run();
    void Draw();
};

#endif /* GAME_CLCPOP_H */
