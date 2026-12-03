#include "game/types/SpriteAnimData.h"

extern int lbl_806D16EC;
extern int lbl_806D16E8;
extern int lbl_80678A0C[200];
extern int g_spriteSystemInited;
extern short g_spritePreloadIds[];
extern SpriteAnimData *DVDFile_LoadSync(const char *name);
extern int SprFile_Relocate(SpriteAnimData *d, unsigned int params);
extern void PreloadResource(short id);

static inline void PreloadParams(SpriteAnimData *d) {
    int i;
    if (d == 0) return;
    for (i = 0; d->params[i] != -1; i++) {
        int n = g_spriteSystemInited;
        unsigned char isNew = 1;
        if (n != -1) {
            int j;
            for (j = 0; j < n; j++) {
                if (g_spritePreloadIds[j] == d->params[i]) {
                    isNew = 0;
                    break;
                }
            }
        }
        if (isNew) {
            if (n != -1) {
                g_spritePreloadIds[n] = d->params[i];
                g_spriteSystemInited++;
            }
            PreloadResource(d->params[i]);
        }
    }
}

SpriteAnimData *SpriteAnimData_Load(const char *name, unsigned char preload, unsigned int params) {
    SpriteAnimData *d;
    if (lbl_806D16EC == 0) {
        int i;
        for (i = 0; i < 200; i++) lbl_80678A0C[i] = -1;
        lbl_806D16E8 = 0;
    }
    lbl_806D16EC++;
    if (name == 0) return 0;
    d = DVDFile_LoadSync(name);
    SprFile_Relocate(d, params);
    if (preload) PreloadParams(d);
    return d;
}
