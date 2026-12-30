/*
 * The title caption of the menu screens (game/TitleDisplay.cpp), one at a
 * time: it flies in, stays, and flies out.
 */

#ifndef GAME_TITLEDISPLAY_H
#define GAME_TITLEDISPLAY_H

typedef struct Sprite Sprite;

struct TitleDisplay {
    /* +0x00 */ Sprite *sprite;
    /* +0x04 */ int state;        /* State */
    /* +0x08 */ int layer;
    /* +0x0C */ int title;        /* the RES_TITLE_* picture shown */
    /* +0x10 */ int pendingTitle; /* the next one, or -1 */
    /* state: Start plays the opening animation, then the title stays until
     * Hide (or a pending Start) plays the closing one */
    enum State {
        STATE_IDLE = 0,
        STATE_OPEN = 1,
        STATE_SHOWN = 2,
        STATE_CLOSE = 3
    };
    inline TitleDisplay();
    inline ~TitleDisplay();
    void SetLayer(int layer) { this->layer = layer; }
    void Stop();
    void Hide();
    void Start(int title);
    void Draw();
    void Update();
};

TitleDisplay *TitleDisplay_GetOrCreate(void);
void TitleDisplay_Destroy(void);

#endif /* GAME_TITLEDISPLAY_H */
