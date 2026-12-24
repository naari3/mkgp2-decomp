#ifndef GAME_TYPES_CLMAPANIMMANAGER_H
#define GAME_TYPES_CLMAPANIMMANAGER_H

struct clNormal3D;
struct TrackGroup;
struct ChildBinding;

/* The map animation manager of imamura/MapAnim.cpp ("[ clMapAnimManager ]"):
 * 32 buckets of map animations, each a std::vector<clMapAnimBase *>
 * (0x180 bytes). MapAnim.cpp defines CLMAPANIMMANAGER_BUCKETS as that
 * vector; the other units only hold the object. The functions keep
 * their C names (clMapAnimManager_Ctor/_Dtor, MapAnim_*, TaskBucket_*). */
struct clMapAnimManager {
#ifdef CLMAPANIMMANAGER_BUCKETS
    CLMAPANIMMANAGER_BUCKETS buckets[32];
#else
    char _opaque[0x180];
#endif
    clMapAnimManager();
    ~clMapAnimManager();
    int LoadCupGroup(const char *name, int group, clNormal3D *model);
    int LoadGroup(const char *name, int group, clNormal3D *model, const TrackGroup *groups);
    void AddInstances(const ChildBinding *binding, int group, clNormal3D *model);
    void Update();
    unsigned char UpdateGroup(int group);
    void DrawGroup(int group);
    void SeekMapAnims(int group, int value);
};

#endif /* GAME_TYPES_CLMAPANIMMANAGER_H */
