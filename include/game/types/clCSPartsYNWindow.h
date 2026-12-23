#ifndef GAME_TYPES_CLCSPARTSYNWINDOW_H
#define GAME_TYPES_CLCSPARTSYNWINDOW_H

#include "game/types/clCSPartsInerface.h"

class clMnTimeSprTask;
struct MnPromptPair;
class clCSPartsWindowArrow;

/* One button slot's offset, scale and colour multipliers. */
struct XfSlot {
    float ox, oy, scx, scy;   /* offset and scale of everything drawn in the slot */
    float red, green, blue, alpha; /* colour multipliers */
    float sel;
    float t;
    void Reset() {
        ox = 0.0f;
        oy = 0.0f;
        scx = 1.0f;
        scy = 1.0f;
        red = 1.0f;
        green = 1.0f;
        blue = 1.0f;
        alpha = 1.0f;
    }
};

/* The yes/no (continue) window (game/clCSPartsYNWindow.cpp, 0x84 bytes).
 * IsReady polls the input and says when the window is done; DrawExtra
 * draws the labels (the next-race credit panel overrides both). */
class clCSPartsYNWindow : public clCSPartsInerface {
public:
    int mode;
    float modeTimer;
    int cur;
    XfSlot slots[2];
    int timer;
    clMnTimeSprTask *cd;    /* the countdown timer */
    MnPromptPair *prompts;  /* pedal and wheel prompts */
    clCSPartsWindowArrow *arrow;
    clCSPartsYNWindow(int n);
    virtual ~clCSPartsYNWindow();
    virtual void Update();
    virtual void Draw();
    virtual void Render();
    virtual bool IsReady();
    virtual void DrawExtra();
};

#endif /* GAME_TYPES_CLCSPARTSYNWINDOW_H */
