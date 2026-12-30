#ifndef GAME_TYPES_CLFLOWROULETTE_H
#define GAME_TYPES_CLFLOWROULETTE_H

#include "game/types/clFlowProcess.h"
#include "game/types/ResCtrl.h"

#include <memory>

struct SpritePairOwner;
struct SpriteAnimHandle;
struct TextManager;
struct RouletteReel;

/* The item roulette step of the game flow (clFlowRoulette.cpp). */
class clFlowRoulette : public clFlowProcess {
public:
    /* stage counts the button presses (or the time-out) in Decide. The first
     * press stops the first reel at once; the other two reels stop on the
     * countdown, and further presses only shorten it. */
    enum Stage {
        STAGE_SPIN = 0,
        STAGE_PRESSED = 1, /* passed through within the same Decide */
        STAGE_STOP1 = 2,   /* first reel stopped, countdown running */
        STAGE_HURRY2 = 3,  /* second press: the second reel stops sooner */
        STAGE_HURRY3 = 4   /* third press: the third reel stops sooner */
    };
    int selected[3];             /* 0x04 */
    int intro;                   /* 0x10 */
    int countdown;               /* 0x14 */
    int ticks;                   /* 0x18 */
    int stage;                   /* 0x1C Stage */
    float timeLeft;            /* 0x20 */
    ResCtrl resource;            /* 0x24 */
    int result;                  /* 0x7C */
    SpriteAnimHandle *groups[5]; /* 0x80: three reels, frame, prompt */
    enum { SPRITE_COUNT = 1 };
    int sprite[SPRITE_COUNT];    /* 0x94: sprite handles, destroyed in a loop over the array */
    TextManager *textures[3][4];      /* 0x98 */
    int unlocked[5];             /* 0xC8 */
    RouletteReel *reels[3];      /* 0xDC */
    std::auto_ptr<SpritePairOwner> child; /* 0xE8 the "press the button" prompt */

    clFlowRoulette();
    virtual ~clFlowRoulette();
    void StopSlot(int slot);
    void ShowRow(int row);
    void FadeOutRow(int row, int start);
    virtual int Update();
    virtual void Draw();
    int Decide();
    void CommitSlotAnim(int slot, int item);
};

#endif
