#ifndef GAME_TYPES_CLFRNKDISP_H
#define GAME_TYPES_CLFRNKDISP_H
#include "game/FlowScene.h"
#include "game/types/clFaceEffect.h"
#include "game/types/clCDispInterface.h"

class clFaceRank;

/* Face-rank display: the player's face icon with the crown for
 * first place and the mark of the item that hit it. */
struct clFRnkDisp : clCDispInterface {
    /* phase: the race HUD panel's steps, as in clCrsDisp */
    enum Phase {
        PHASE_WAIT = -1,       /* until the countdown reaches 3 */
        PHASE_SLIDE_IN = 0,
        PHASE_READY = 1,       /* until the countdown reaches 2 */
        PHASE_POP = 2,
        PHASE_SHOWN = 3,
        PHASE_SLIDE_OUT = 4,
        PHASE_HIDDEN = 5
    };
    /* state: UpdateReaction moves the face to the centre
     * while the hit icon (faceEffect) plays, then back */
    enum State {
        STATE_IDLE = 0,
        STATE_MOVE_IN = 1,
        STATE_SHOW = 2,
        STATE_MOVE_BACK = 3,
        STATE_RESET = 4
    };
    virtual ~clFRnkDisp();
    virtual void Update();
    virtual void Draw();
    virtual void Start(int delay);
    int layer, phase;
    int hudRow;         /* g_faceRankHudPos row: 0 with a card in the reader, else 1 */
    clFaceRank *faceRank;
    clFaceEffect *faceEffect;
    std::auto_ptr<clFloatCounter> slide, scale;
    KartDriver *kart;
    int state;
    int selected;       /* the reaction faceEffect shows (UpdateReaction) */
    float x, y, vx, vy;
    clFRnkDisp(int);
    void UpdateReaction();
};
#endif
