#ifndef GAME_CLFLOWITEM_H
#define GAME_CLFLOWITEM_H

/* Data of this unit that other units use (tools/data_header.py, from the
 * users' own declarations). */
extern "C" {
struct clTimerDisp;
extern struct clTimerDisp *g_timerDisp;
}

#include "game/types/clFlowProcess.h"

struct ItemGridState
;struct ItemSelectState;

/* clFlowItem::subState. */
enum ItemFlowStep {
    ITEMFLOW_BEGIN = 0,   /* opens the item selection */
    ITEMFLOW_INTRO = 1,   /* the HUD fades in; once the selection is shown,
                           * ITEMFLOW_GRID if every item of the selection is
                           * owned, else ITEMFLOW_SELECT */
    ITEMFLOW_GRID = 2,    /* the item grid (10 seconds) */
    ITEMFLOW_SELECT = 3,  /* the slot selection (30 seconds) */
    ITEMFLOW_DONE = 4     /* the choice is shown (40 frames), then the next flow step */
};

class clFlowItem : public clFlowProcess {
public:
    int frameCounter;                /* 0x04 */
    int subState;                    /* 0x08 */
    float timeLeft;                  /* 0x0C seconds left to choose (TimerDisp); -1 when off */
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

#endif /* GAME_CLFLOWITEM_H */
