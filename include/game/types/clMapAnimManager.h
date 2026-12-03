#ifndef GAME_TYPES_CLMAPANIMMANAGER_H
#define GAME_TYPES_CLMAPANIMMANAGER_H

struct clNormal3D;

/* The map animation manager of imamura/MapAnim.cpp ("[ clMapAnimManager ]"):
 * 32 task buckets of map animations (TaskBucket[32], 0x180 bytes). The
 * constructor, destructor and Load are clMapAnimManager_Ctor/_Dtor and
 * MapAnim_LoadGroup (JointTracks.cpp), Update is in TaskBuckets.cpp. */
struct clMapAnimManager {
    char _opaque[0x180];
    clMapAnimManager();
    ~clMapAnimManager();
    void Load(const char *name, int flags, clNormal3D *model, const void *desc);
    void Update();
};

#endif /* GAME_TYPES_CLMAPANIMMANAGER_H */
