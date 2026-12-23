#ifndef GAME_TYPES_CLCSPARTSCONQUER_H
#define GAME_TYPES_CLCSPARTSCONQUER_H

/*
 * clCSPartsConquer (RTTI): the cup-conquer panel of the accolade screen, the
 * row of cup slots that light up as the cups are won, with the cup name
 * underneath. 0x284 bytes. Code in game/ResultFxScene.cpp; the accolade
 * scene (game/clCSSceneAccolade.cpp) owns one as its title panel.
 */
#include "game/types/clCSPartsInerface.h"
#include "game/types/clCSModel.h"
#define TEXTMANAGER_EXTERN_CTOR
#include "game/types/TextManager.h"
#include "game/types/SpriteRef.h"

class clCSPartsConquer : public clCSPartsInerface {
public:
    int state;
    float t;
    int cupTextId;          /* cup + 0x9A4, never read */
    int slot;               /* the cup's place in s_cupOrder, -1 if none */
    unsigned char bgmStarted;
    clCSModel *trophy;      /* the cup's trophy model */
    unsigned char cleared[8]; /* per slot: cup already cleared (shown won); this cup is 0 */
    int frameOn;            /* s_cupParam column of a won cup: 1, or 2 when all cups were cleared */
    int frameOff;           /* s_cupParam column of an empty slot (0) */
    TextManager tm;
    SpriteRef *anims[5];   /* sprite groups: top, bottom, marker, top fx, bottom fx */

    void Stop();
    virtual void Draw();
    virtual void Update();
    unsigned char IsDone();
    virtual ~clCSPartsConquer();
    clCSPartsConquer();
};

#endif /* GAME_TYPES_CLCSPARTSCONQUER_H */
