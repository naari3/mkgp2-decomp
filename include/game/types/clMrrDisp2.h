#ifndef GAME_TYPES_CLMRRDISP2_H
#define GAME_TYPES_CLMRRDISP2_H

/* clMrrDisp2: the rival faces above the course bar of the race HUD ("clMrrDisp2::calcCenter error."; game/clMrrDisp2.cpp). */
#include "game/FlowScene.h"
#include "game/types/clCDispInterface.h"
struct KartDriver;
struct PathManager;
struct clMrrFace;
struct RivalPosition;
class clMrrDisp2 : public clCDispInterface {
public:
    /* state: WAIT for the countdown, fade the faces in, show them until
     * Start or the timer in id fades them out, then release the resources. */
    enum State {
        STATE_WAIT = -1,
        STATE_FADE_IN = 0,
        STATE_SHOWN = 1,
        STATE_FADE_OUT = 2,
        STATE_RELEASE = 3
    };
    int layer;
    int state;
    unsigned char active;
    std::auto_ptr<clFloatCounter> fade;
    PathManager *path;
    int order[8];
    KartDriver *karts[8];
    clMrrFace *markers[8];
    clMrrDisp2(int layer_) : layer(layer_), state(STATE_WAIT), active(1),
        fade(new clFloatCounter(0.0f)), path(0) {
        for (int i=0; i<8; ++i) {
            order[i]=i; karts[i]=0; markers[i]=0;
        }
        fade->Set(220.0f, 220.0f, 1);
    }
    virtual ~clMrrDisp2();
    virtual void Update();
    virtual void Draw();
    virtual void Start(int delay);
#ifdef __cplusplus
public:
    float CalcCenter(int index, const RivalPosition *position);
    void UpdateFaces();
    void SetPath(PathManager *path);
#endif
};

#endif /* GAME_TYPES_CLMRRDISP2_H */
