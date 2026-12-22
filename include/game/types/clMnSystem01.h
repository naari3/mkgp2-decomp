#ifndef GAME_TYPES_CLMNSYSTEM01_H
#define GAME_TYPES_CLMNSYSTEM01_H

/* clMnSystem01: the menu-system scene; its base clEzTopInterface is the
 * one in game/clEzTopInterface.h. */
#include "game/clEzTopInterface.h"
struct clMnSystem01 : clEzTopInterface {
    virtual ~clMnSystem01();
    virtual void Destroy();
    virtual void Update();
    virtual void Draw();
    clSceneInterface *task;
    clMnSystem01();
};
#endif

