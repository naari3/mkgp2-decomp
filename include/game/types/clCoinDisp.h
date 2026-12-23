#ifndef GAME_TYPES_CLCOINDISP_H
#define GAME_TYPES_CLCOINDISP_H

/* clCoinDisp: the coin counter of the race HUD (game/clCoinDisp.cpp). */
extern "C++" { /* includers may wrap this header in extern "C" */
#include <memory>
}
#include "game/types/clCDispInterface.h"
class clFloatCounter;
class clCoinDisp : public clCDispInterface {
public:
    int layer;
    int sprites[6];
    int state;
    int value;
    std::auto_ptr<clFloatCounter> slide;
    std::auto_ptr<clFloatCounter> zoom;
    clCoinDisp(int layer_);
    virtual ~clCoinDisp();
    virtual void Update();
    virtual void Draw();
    virtual void Start(int delay);
    void SetValue(int v);
};

#endif /* GAME_TYPES_CLCOINDISP_H */
