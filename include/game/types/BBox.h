#ifndef GAME_TYPES_BBOX_H
#define GAME_TYPES_BBOX_H
#include "game/types/Vec.h"

typedef struct FlagObject { unsigned char pad[0x14]; unsigned int flags; } FlagObject;

/* One shadow caster stored in an octree node. */
typedef struct ShadowEntry {
    struct ShadowEntry *next;
    FlagObject *dobj;
    Vec pos;
    float radius;
    FlagObject *jobj;
} ShadowEntry;

/* Octree node of the shadow set. */
typedef struct BBox {
    Vec min, max, center;
    float radius;
    int oct;
    struct BBox *parent;
    struct BBox *next, *child;
    ShadowEntry *head;
    int cursor;
    BBox();     /* the root of a shadow set (Caster) */
    BBox(Vec *min, Vec *max, BBox *parent, int oct); /* an octant child (EnsureChild) */
    ~BBox();
    void EnsureChild(int oct);
    void FreeEntries();
    void Insert(FlagObject *jobj, FlagObject *dobj, Vec *pos, float radius);
    void Clear();
    void SetBounds(Vec *min, Vec *max);
    void Visible();
    void Hide();
    void HideList();
    int FindOctant(Vec *pos, float radius);
} BBox;
#endif
