#ifndef GAME_TYPES_FINALLAPBANNER_H
#define GAME_TYPES_FINALLAPBANNER_H

struct clNormal3D;
struct KartDriver;

/* The final-lap banner over the player's kart (0x10 bytes). The
 * constructor and the LapBannerScene_* frame, render and destructor
 * functions are in LapBanner.c. */
typedef struct FinalLapBanner {
    struct clNormal3D *obj; /* 0x0 the banner model */
    struct KartDriver *driver; /* 0x4 the kart it follows */
    unsigned char active;   /* 0x8 */
    float timer;            /* 0xC */
#ifdef __cplusplus
    FinalLapBanner(void *renderObj);
    ~FinalLapBanner(); /* LapBannerScene_Dtor */
#endif
} FinalLapBanner;

#endif /* GAME_TYPES_FINALLAPBANNER_H */
