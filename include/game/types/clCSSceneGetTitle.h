#ifndef GAME_TYPES_CLCSSCENEGETTITLE_H
#define GAME_TYPES_CLCSSCENEGETTITLE_H

/*
 * clCSSceneGetTitle (RTTI): the result scene that shows a newly earned
 * title; it runs one clCSPartsGetTitle (game/resultscene/resultscene_nm1.cpp).
 * The accolade scenes reach it with dynamic_cast from clCSSceneGetTitle_Create.
 *
 * CLCSSCENEGETTITLE_INLINE_CTOR: the inline constructor, for the units that
 * see the complete clCSPartsGetTitle (resultscene_shared.h).
 */
#include "game/types/clSceneInterface.h"

struct clCSPartsGetTitle;

struct clCSSceneGetTitle : clSceneInterface {
#ifdef CLCSSCENEGETTITLE_INLINE_CTOR
    clCSSceneGetTitle() {
        started = 0;
        sub = new clCSPartsGetTitle(0, 0);
    }
#endif
    virtual ~clCSSceneGetTitle();
    virtual void Destroy();
    virtual void Update();
    virtual void Draw();
    unsigned char started;
    clCSPartsGetTitle *sub;  /* the title page */
};

#endif /* GAME_TYPES_CLCSSCENEGETTITLE_H */
