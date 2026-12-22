#ifndef GAME_TYPES_CLMAPANIMMANAGER_H
#define GAME_TYPES_CLMAPANIMMANAGER_H

struct clNormal3D;

/* The map animation manager of imamura/MapAnim.cpp ("[ clMapAnimManager ]"):
 * 32 buckets of map animations, each a std::vector<clMapAnimBase *>
 * (0x180 bytes). MapAnim.cpp defines CLMAPANIMMANAGER_BUCKETS as that
 * vector; the other units only hold the object. The constructor,
 * destructor and Load are clMapAnimManager_Ctor/_Dtor and
 * MapAnim_LoadGroup. */
struct clMapAnimManager {
#ifdef CLMAPANIMMANAGER_BUCKETS
    CLMAPANIMMANAGER_BUCKETS buckets[32];
#else
    char _opaque[0x180];
#endif
    clMapAnimManager();
    ~clMapAnimManager();
    void Load(const char *name, int flags, clNormal3D *model, const void *desc);
    void Update();
};

#endif /* GAME_TYPES_CLMAPANIMMANAGER_H */
