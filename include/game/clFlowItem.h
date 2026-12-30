#ifndef GAME_CLFLOWITEM_H
#define GAME_CLFLOWITEM_H
#include "game/types/clFlowProcess.h"

extern "C" {
struct clTimerDisp;
extern struct clTimerDisp *g_timerDisp;
}

struct LastItemsPrompt;
struct ItemSelectState;

/* clFlowItem::subState. */
enum ItemFlowStep {
    ITEMFLOW_BEGIN = 0,   /* opens the item selection */
    ITEMFLOW_INTRO = 1,   /* the captions fade in; once the item table is shown, ITEMFLOW_ASK_LAST if the first of the last items is owned, else ITEMFLOW_SELECT */
    ITEMFLOW_ASK_LAST = 2,    /* "use the last items again?" (10 seconds) */
    ITEMFLOW_SELECT = 3,  /* three items are picked from the table (30 seconds) */
    ITEMFLOW_DONE = 4     /* fades to black (40 frames), then the next flow step */
};

class clFlowItem : public clFlowProcess {
public:
    int frameCounter;                /* 0x04 */
    int subState;                    /* 0x08 */
    float timeLeft;                  /* 0x0C seconds left to choose (TimerDisp); -1 when off */
    int nextSceneId;                 /* 0x10 */
    LastItemsPrompt *lastItems;         /* 0x14 */
    ItemSelectState *itemSelection;  /* 0x18 */
    enum Control { CONTROL_PEDAL, CONTROL_HANDLE, CONTROL_SPRITES };
    struct SpriteAnimHandle *controlSpr[CONTROL_SPRITES]; /* 0x1C */
    /* hudSpr[]: the two captions beside the control icons, a black sheet that
     * never shows, and the black sheet that fades the screen out. */
    enum Hud { HUD_OK, HUD_SELECT, HUD_BLACK, HUD_FADE, HUD_SPRITES };
    unsigned int hudSpr[HUD_SPRITES]; /* 0x24 */

    clFlowItem();
    virtual ~clFlowItem();
    virtual int Update();
    void TickTimer();
    void TickDone();
    virtual void Draw();
}; /* size 0x34 */

#endif /* GAME_CLFLOWITEM_H */
