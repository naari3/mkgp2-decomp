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

/*
 * CSPartsResultRank.cpp (CSPARTS_MEMBERS) has every member in the class body:
 * its exception table has the four forwarders first and the dtor after the
 * badge constructor, as inline members give under -inline deferred, and
 * -sym on puts them in this header's .text after the unit's own. Users
 * before it in link order (clCSPartsPlatform, clCSPartsChallenge) must not see them, and the
 * others define CSPARTS_INLINE_DTOR and see only the dtor inline.
 */
#ifdef CSPARTS_MEMBERS
extern "C" {

}
#endif
struct clCSParts : clCSPartsInerface {
    clCSAnim *model;

    clCSParts() { model = 0; }
#if defined(CSPARTS_INLINE_DTOR) || defined(CSPARTS_MEMBERS)
    virtual ~clCSParts() {
        if (model) {
            delete model;
        }
    }
#else
    virtual ~clCSParts();
#endif
#ifdef CSPARTS_MEMBERS
    virtual void Start() { model->PlayTrack(-1); }
    virtual void Close() { model->ResetTrack(-1); }
    virtual void Update() { model->update(x, y, alpha); }
    virtual void Draw() { model->DrawTrack(obj, -1); }
#else
    virtual void Start();
    virtual void Close();
    virtual void Update();
    virtual void Draw();
#endif
    void Add(clCSAnim *m) {
        if (model) {
            model->Append(m);
        } else {
            model = m;
        }
    }
};

#endif
