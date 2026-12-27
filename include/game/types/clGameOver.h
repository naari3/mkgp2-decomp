#ifndef GAME_TYPES_CLGAMEOVER_H
#define GAME_TYPES_CLGAMEOVER_H
#include "game/types/clSceneInterface.h"
struct Sprite;
struct clGameOver : clSceneInterface {
    /* state: the GAME OVER sprite plays, waits up to 40 frames (a press
     * skips ahead), fades over 30 frames, then sets done */
    enum State {
        STATE_DONE = -1,
        STATE_PLAY = 0,
        STATE_WAIT = 1,
        STATE_FADE = 2,
        STATE_FINISH = 3
    };
    virtual ~clGameOver();
    virtual void Destroy() { delete this; }
    virtual void Update();
    virtual void Draw();
    int state;
    Sprite *sprite;
    int fade, timer; /* fade: SpriteHandle of the black cover */
    clGameOver();
};
#endif
