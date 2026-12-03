#include "game/types/SpriteAnimData.h"

#include "game/types/SpriteAnim.h"

extern int g_spriteSystemInited;
extern short g_spritePreloadIds[];
extern void PreloadResource(short id);

int SpriteAnimData_Preload(SpriteAnimData *d) {
    int i;
    if (d == 0) {
        return 0;
    }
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
    return 1;
}
