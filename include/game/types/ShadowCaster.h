#ifndef GAME_TYPES_SHADOWCASTER_H
#define GAME_TYPES_SHADOWCASTER_H

#include "game/types/BBox.h"

struct HSD_JObj;
struct Proxy;

/* A shadow caster bound to a model's joint tree (ShadowCaster.cpp): the
 * tree's display objects sorted into a BBox octree, with proxy copies of
 * the flagged joints. CourseEnvironment keeps one per course model. */
struct Caster {
    HSD_JObj *root;
    BBox sub;
    Proxy *proxies;

    Caster(HSD_JObj *root, unsigned char proxy);
    ~Caster();
    int Setup(HSD_JObj *root, unsigned char proxy);
    void Clear();
    void CollectProxies();
    void FreeProxies();
    void InsertDObjs();
    void Cull();
};

#endif /* GAME_TYPES_SHADOWCASTER_H */
