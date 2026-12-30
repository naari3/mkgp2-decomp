#ifndef GAME_TYPES_CLCSRESULTTA_H
#define GAME_TYPES_CLCSRESULTTA_H

#include "game/types/clYTaskInterface.h"

struct clCSPartsResultTimeNum;
struct clCSPartsResultStage;
struct clCSPartsAppearGhost;
struct SpritePairOwner;

/* The time attack result board: the race time over the cup banner
 * (clCSResultTA.cpp). The rank the time took in the records is read but
 * used only in steps never reached. */
class clCSResultTA : public clCTaskInterface {
public:
    /* Update's steps: the time board, its fade out, the ghost notice, the
     * record banner (in, then out), the wait for a button, done. Only the
     * first is ever set before WAIT and DONE: the time board goes straight
     * to WAIT, so the fade out, the ghost notice and the record banner
     * (and the record store in RECORD_IN) are never reached. */
    enum State {
        STATE_TIME = 0,
        STATE_TIME_FADE_OUT = 1,
        STATE_GHOST = 2,
        STATE_RECORD_IN = 3,   /* stores the record entry and its title */
        STATE_RECORD_OUT = 4,
        STATE_WAIT = 5,
        STATE_DONE = 6
    };
    int layer;
    float timer;
    float slideT;
    float blinkT;
    int state;  /* enum State */
    int rank;
    unsigned char cardInReader;   /* Card_IsCardInReader: with a card the name entry is skipped */
    unsigned char ghostAppeared;
    float time;
    float unused30;  /* written, never read */
    clCTaskInterface *goal;  /* the goal logo, clCSPartsGoal */
    clCSPartsResultStage *banner;  /* the cup banner */
    clCSPartsResultTimeNum *digits[9];
    clCSPartsAppearGhost *ghostMsg;
    int unused64;    /* written, never read */
    SpritePairOwner *box;
    int unused6C;    /* written, never read */
    short name[6];
    clCSResultTA(int layer, int id);
    virtual void Draw();
    virtual ~clCSResultTA();
    virtual void Finish() { delete this; }
    virtual void run();
    void DrawTimeBoard(float alpha);
};

#endif
