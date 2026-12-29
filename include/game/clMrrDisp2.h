#ifndef GAME_CLMRRDISP2_H
#define GAME_CLMRRDISP2_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

class clMrrDisp2;

extern "C" {

clMrrDisp2 *clMrrDisp2_Create(int layer);
void clMrrDisp2_Load(void);

}

/* clMrrDisp2: the rival faces above the course bar of the race HUD ("clMrrDisp2::calcCenter error."; game/clMrrDisp2.cpp). */
#include "game/FlowScene.h"
#include "game/types/clCDispInterface.h"
struct KartDriver;
struct PathManager;
struct clMrrFace;
struct RivalPosition;
class clMrrDisp2 : public clCDispInterface {
public:
    /* state: WAIT for the countdown, slide the faces in, show them until
     * Start or the timer in id slides them out, then release the resources. */
    enum State {
        STATE_WAIT = -1,
        STATE_SLIDE_IN = 0,
        STATE_SHOWN = 1,
        STATE_SLIDE_OUT = 2,
        STATE_RELEASE = 3
    };
    int layer;
    int state;
    unsigned char active;
    std::auto_ptr<clFloatCounter> slide;
    PathManager *path;
    int order[8];
    KartDriver *karts[8];
    clMrrFace *markers[8];
    clMrrDisp2(int layer_) : layer(layer_), state(STATE_WAIT), active(1),
        slide(new clFloatCounter), path(0) {
        for (int i=0; i<8; ++i) {
            order[i]=i; karts[i]=0; markers[i]=0;
        }
        slide->Set(220.0f, 220.0f, 1);
    }
    virtual ~clMrrDisp2();
    virtual void Update();
    virtual void Draw();
    virtual void Start(int delay);
public:
    float CalcCenter(int index, const RivalPosition *position);
    void UpdateFaces();
    void SetPath(PathManager *path);
    PathManager *GetPath() const { return path; }
};

#endif /* GAME_CLMRRDISP2_H */
