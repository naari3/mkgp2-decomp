#ifndef GAME_TYPES_ZPROBE_H
#define GAME_TYPES_ZPROBE_H

/* A screen point whose depth is read back every frame (zprobe/ZProbe.cpp).
 * Each probe links itself into g_zProbeList when it is built and unlinks
 * itself when it is destroyed; ZProbe_SampleAll reads z for the active
 * ones after the frame is drawn. clLensFlare holds one to tell whether its
 * light is hidden. */

#ifdef __cplusplus
extern "C" void MemoryManager_TimedFree(void *p);
#endif

typedef struct ZProbe {
    unsigned char active;
    unsigned short x;
    unsigned short y;
    unsigned int z;
    struct ZProbe *next;
#ifdef __cplusplus
    ZProbe();
    ~ZProbe();
    static void operator delete(void *p) { MemoryManager_TimedFree(p); }
#endif
} ZProbe;

#ifdef __cplusplus
extern "C" {
#endif
extern ZProbe *g_zProbeList;
void ZProbe_SampleAll(void);
#ifdef __cplusplus
}
#endif

#endif /* GAME_TYPES_ZPROBE_H */
