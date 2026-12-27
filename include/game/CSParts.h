#ifndef GAME_CSPARTS_H
#define GAME_CSPARTS_H
#include "game/types/size_t.h"

/*
 * Result-screen model parts (clCSParts family), built on clCSPartsInerface
 * (types/clCSPartsInerface.h). clCSParts owns a chain of clCSAnim instances and forwards its virtuals to
 * the head model. Built with RTTI on: every TU carries its own type-info
 * names in .rodata and records in .sdata.
 */

extern "C++" {
void *operator new(size_t);
void operator delete(void *);
}

#include "game/types/clCSAnim.h"

extern "C" {
extern int g_cupId;
extern int g_gameMode;
#include "game/SpriteHandle.h"

}

#include "game/types/clCSPartsInerface.h"

/* Every member is in the class body, so each user writes weak copies. The
 * linker keeps CSPartsResultRank.cpp's, the first in link order; -sym on puts
 * them in this header's .text after that unit's own. A user that deletes a
 * derived part must hold it by its own type: `delete` through a clCSParts *
 * writes ~clCSParts and the base's class name into the user's unit. */
struct clCSParts : clCSPartsInerface {
    clCSAnim *model;

    clCSParts() { model = 0; }
    virtual ~clCSParts() {
        if (model) {
            delete model;
        }
    }
    virtual void Start() { model->PlayTrack(-1); }
    virtual void Close() { model->ResetTrack(-1); }
    virtual void Update() { model->update(x, y, alpha); }
    virtual void Draw() { model->DrawTrack(obj, -1); }
    void Add(clCSAnim *m) {
        if (model) {
            model->Append(m);
        } else {
            model = m;
        }
    }
};

#endif
