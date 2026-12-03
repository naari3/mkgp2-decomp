#ifndef GAME_CSPARTS_H
#define GAME_CSPARTS_H
#include "game/types/size_t.h"

/*
 * Result-screen model parts (clCSParts family), built on clCSPartsInerface
 * (types/clCSPartsInerface.h). clCSParts owns a chain of clCSModel instances and forwards its virtuals to
 * the head model. Built with RTTI on: every TU carries its own type-info
 * names in .rodata and records in .sdata.
 */

void *operator new(size_t);
void operator delete(void *);

struct clCSModel {
    char pad[0x70];
    clCSModel(int res, int a, int b, const void *params, int c);
    ~clCSModel();
};

extern "C" {
extern int g_cupId;
extern int g_gameMode;
extern void PreloadResource(int id);
extern void CSAnim_Append(clCSModel *head, clCSModel *next);
}

#include "game/types/clCSPartsInerface.h"

/*
 * CSPartsResultRank.c (CSPARTS_MEMBERS) has every member in the class body:
 * its exception table has the four forwarders first and the dtor after the
 * badge constructor, as inline members give under -inline deferred, and
 * -sym on puts them in this header's .text after the unit's own. Users
 * before it in link order (PodiumPose, ResultFx) must not see them, and the
 * others define CSPARTS_INLINE_DTOR and see only the dtor inline.
 */
#ifdef CSPARTS_MEMBERS
extern "C" {
extern void CSAnim_PlayTrack(clCSModel *m, int n);
extern void CSAnim_ResetTrack(clCSModel *m, int n);
extern void clCSAnim_update(clCSModel *m, float x, float y, float a);
extern void CSAnim_DrawTrack(clCSModel *m, int obj, int n);
}
#endif
struct clCSParts : clCSPartsInerface {
    clCSModel *model;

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
    virtual void Start() { CSAnim_PlayTrack(model, -1); }
    virtual void Close() { CSAnim_ResetTrack(model, -1); }
    virtual void Update() { clCSAnim_update(model, x, y, alpha); }
    virtual void Draw() { CSAnim_DrawTrack(model, obj, -1); }
#else
    virtual void Start();
    virtual void Close();
    virtual void Update();
    virtual void Draw();
#endif
    void Add(clCSModel *m) {
        if (model) {
            CSAnim_Append(model, m);
        } else {
            model = m;
        }
    }
};

#endif
