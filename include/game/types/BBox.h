#ifndef GAME_TYPES_BBOX_H
#define GAME_TYPES_BBOX_H
#include "game/types/Vec3.h"

typedef struct FlagObject { unsigned char pad[0x14]; unsigned int flags; } FlagObject;

/* One shadow caster stored in an octree node. */
typedef struct ShadowEntry {
    struct ShadowEntry *next;
    FlagObject *dobj;
    Vec3 pos;
    float radius;
    FlagObject *jobj;
} ShadowEntry;

/* Octree node of the shadow set. */
typedef struct BBox {
    Vec3 min, max, center;
    float radius;
    int oct;
    struct BBox *parent;
    struct BBox *next, *child;
    ShadowEntry *head;
    int cursor;
#ifdef __cplusplus
    BBox();     /* the root of a shadow set (Caster) */
    BBox(Vec3 *min, Vec3 *max, BBox *parent, int oct); /* an octant child (EnsureChild) */
    ~BBox();
    void EnsureChild(int oct);
    void FreeEntries();
    void Insert(FlagObject *jobj, FlagObject *dobj, Vec3 *pos, float radius);
    void Clear();
    void SetBounds(Vec3 *min, Vec3 *max);
    void Visible();  /* game/nokonoko/BBox_HideAll.cpp */
    void Hide();
    void HideList();
#endif
} BBox;
#endif
