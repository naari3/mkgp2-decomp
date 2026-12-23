#ifndef GAME_TYPES_CLTIMEUPDISP_H
#define GAME_TYPES_CLTIMEUPDISP_H

/* clTimeupDisp (RTTI): the "time up" logo task (game/clTimeupDisp.cpp).
 * It runs its clTimeupTime in a clCTaskManager of its own; Preload and
 * Unload load and release the logo resource for the HUD. The inline
 * constructor is defined in game/clTimeupDisp.cpp, the one unit that
 * builds it (clTimeupDisp::Create). */
#include "game/types/clYTaskInterface.h"
extern "C++" { /* includers may wrap this header in extern "C" */
#include <memory>
}

class clCTaskManager;

class clTimeupDisp : public clCTaskInterface {
public:
    inline clTimeupDisp(int layer_, int id_);
    virtual ~clTimeupDisp();
    virtual void Finish();
    virtual void Update();
    virtual void Draw();
    static clTimeupDisp *Create(int layer, int id);
    static void Unload();
    static void Preload();

    int layer;
    std::auto_ptr<clCTaskManager> list;
};

#endif /* GAME_TYPES_CLTIMEUPDISP_H */
