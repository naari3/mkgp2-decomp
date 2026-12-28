#ifndef GAME_TYPES_CLCSANIM_H
#define GAME_TYPES_CLCSANIM_H
/* One node of a result-screen sprite animation (game/csAnim.cpp,
 * 0x70 bytes): a keyframe track and the sprite it moves; the nodes of a
 * part are chained through next (clCSAnim::Append). C++ only. */
#include "game/types/ResCtrl.h"

struct CSAnimKey;

struct clCSAnim {
    int id;
    clCSAnim *next;
    int flags;
    int frame;
    int index;
    CSAnimKey *keys;
    ResCtrl res; /* 0x18: the sprite this node animates */
    clCSAnim(int res, int a, int b, const void *params, int c);
    ~clCSAnim();
    void DrawTrack(int layer, int id);
    void update(float x, float y, float alpha);
    void Reset();
    void ResetTrack(int id);
    void PlayTrack(int id);
    void Append(clCSAnim *add);
    void StepFrame();
    struct CSAnimKey *NextKey();
};

#endif /* GAME_TYPES_CLCSANIM_H */
