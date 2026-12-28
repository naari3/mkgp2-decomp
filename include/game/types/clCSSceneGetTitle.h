#ifndef GAME_TYPES_CLCSSCENEGETTITLE_H
#define GAME_TYPES_CLCSSCENEGETTITLE_H

/*
 * clCSSceneGetTitle (RTTI): the result scene that shows a newly earned
 * title; it runs one clCSPartsGetTitle (game/resultscene/resultscene_nm1.cpp).
 * The accolade scenes reach it with dynamic_cast from clCSSceneGetTitle_Create.
 */
#include "game/types/clSceneInterface.h"

struct clCSPartsGetTitle;

struct clCSSceneGetTitle : clSceneInterface {
    clCSSceneGetTitle(); /* inline, in game/resultscene_shared.h (it needs the complete clCSPartsGetTitle) */
    virtual ~clCSSceneGetTitle();
    virtual void Destroy();
    virtual void Update();
    virtual void Draw();
    unsigned char started;
    clCSPartsGetTitle *sub;  /* the title page */
};

#endif /* GAME_TYPES_CLCSSCENEGETTITLE_H */
