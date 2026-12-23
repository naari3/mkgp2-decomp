#ifndef GAME_TYPES_CLFLOWROULETTE_H
#define GAME_TYPES_CLFLOWROULETTE_H

#include "game/types/clFlowProcess.h"
#include "game/types/ResCtrl.h"

struct SpritePairOwner;
struct SpriteAnimHandle;
struct TextManager;
struct RandomState;

/* Owns the "press the button" prompt of the roulette. */
struct FlowChildOwner {
    SpritePairOwner *payload;
    FlowChildOwner();
    ~FlowChildOwner() throw();
};

class clFlowRoulette : public clFlowProcess {
public:
    int selected[3];             /* 0x04 */
    int intro;                   /* 0x10 */
    int countdown;               /* 0x14 */
    int ticks;                   /* 0x18 */
    int stage;                   /* 0x1C */
    float timeLeft;            /* 0x20 */
    ResCtrl resource;            /* 0x24 */
    int result;                  /* 0x7C */
    SpriteAnimHandle *groups[5]; /* 0x80: three reels, frame, prompt */
    enum { SPRITE_COUNT = 1 };
    int sprite[SPRITE_COUNT];    /* 0x94: sprite handles, destroyed in a loop over the array */
    TextManager *textures[3][4];      /* 0x98 */
    int unlocked[5];             /* 0xC8 */
    RandomState *random[3];      /* 0xDC */
    FlowChildOwner child;        /* 0xE8 */

    clFlowRoulette();
    virtual ~clFlowRoulette();
    virtual int Update();
    virtual void Draw();
    int Decide();
    void CommitSlotAnim(int slot, int item);
};

#endif
