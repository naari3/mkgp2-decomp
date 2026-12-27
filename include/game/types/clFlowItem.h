#ifndef GAME_TYPES_CLFLOWITEM_H
#define GAME_TYPES_CLFLOWITEM_H

#include "game/types/clFlowProcess.h"

struct ItemGridState
;struct ItemSelectState;

class clFlowItem : public clFlowProcess {
public:
    int frameCounter;                /* 0x04 */
    int subState;                    /* 0x08 */
    float fadeAlpha;                 /* 0x0C */
    int nextSceneId;                 /* 0x10 */
    ItemGridState *itemGrid;         /* 0x14 */
    ItemSelectState *itemSelection;  /* 0x18 */
    struct SpriteAnimHandle *bgSpr[2]; /* 0x1C */
    unsigned int hudSpr[4];          /* 0x24 */

    clFlowItem();
    virtual ~clFlowItem();
    virtual int Update();
    virtual void Draw();
}; /* size 0x34 */

#endif
