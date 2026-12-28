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
    int cur;                /* 0: yes, 1: no (steering right moves to no) */
    XfSlot slots[2];
    int timer;
    clMnTimeSprTask *cd;    /* the countdown timer */
    MnPromptPair *prompts;  /* pedal and wheel prompts */
    clCSPartsWindowArrow *arrow;
    clCSPartsYNWindow(int cursor);
    virtual ~clCSPartsYNWindow();
    virtual void Update();
    virtual void Draw();
    virtual void Render();
    /* Polled while selecting; true ends the choice. Here: once the
     * countdown has run out, the steering moving the cursor until then. */
    virtual bool IsReady();
    virtual void DrawExtra();
    /* Text or a sprite in window slot 0 or 1: the position and scale go
     * through the slot's offset and scale, the colour is multiplied by the
     * slot's. */
    void DrawText(int slot, const char *fmt, float x, float y, float sx, float sy,
                  float red, float green, float blue, float alpha, ...);
    void DrawSprite(int slot, int id, int flags, float x, float y, float sx, float sy,
                    float red, float green, float blue, float alpha);
    int GetCursor();
    int SetCursor(int idx); /* 1 when the window takes the move (selecting) */
    void StartSlotAnim(int idx);
    unsigned char TickTimer(); /* the caller tests the low byte */
    void SetTimer(int frames);
};

#endif /* GAME_TYPES_CLCSPARTSYNWINDOW_H */
