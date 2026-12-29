#ifndef GAME_CLCSRESULTCHALLENGE_H
#define GAME_CLCSRESULTCHALLENGE_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

extern "C" {

void clCSResultChallenge_Load(void);

}

#include "game/types/clYTaskInterface.h"
#include "game/types/clCSModel.h"
#include "game/types/Spark.h"

/* The challenge result board (game/clCSResultChallenge.cpp): the coin and
 * spark models, confetti, the card prompt (clCpop) and the record panel. */
extern "C++" {
#include <memory>
}
#include <memory>

struct ConfettiField;
struct HudResSet;
struct clCSModel;

class clCSResultChallenge : public clCTaskInterface {
public:
    /* Update's steps: the result counter, the record coin rising, the HUD
     * set (step), the wait before the record (Bowser challenge win), the
     * wait before the end, done. */
    enum State {
        STATE_COUNT = 0,
        STATE_RECORD = 1,
        STATE_HUD = 2,
        STATE_INTRO_WAIT = 3,
        STATE_EXIT_WAIT = 4,
        STATE_DONE = 5
    };
    unsigned char active;
    int layer;
    int state;  /* enum State */
    float t;
    int score;  /* the challenge result shown as the record (time left, Koopas beaten, ...) */
    std::auto_ptr<clCSModel> coinModel;
    std::auto_ptr<clCSModel> sparkModel;
    float cx;
    float cy;
    char pad34[4];
    float rot;
    float rotSpeed;
    Spark sparks[5];
    ConfettiField *confetti;
    clCTaskInterface *counter;
    /* std::auto_ptr here colours Draw differently (docs/thread_tips.md). */
    std::auto_ptr<HudResSet> step;
    unsigned char glow;
    clCSResultChallenge(int layer, unsigned char active, int score, int id);
    virtual ~clCSResultChallenge();
    virtual void Finish() { delete this; }
    virtual void Update();
    virtual void Draw();
    void TickHud();

    void RiseRecord();

    void WaitRecordIntro();

    void WaitRecordExit();

    void SpawnRecordSpark();
};

#endif /* GAME_CLCSRESULTCHALLENGE_H */
