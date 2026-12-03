#include "game/types/SpriteAnimData.h"

#include "game/types/SpriteAnim.h"

extern int SpriteAnimData_Preload(SpriteAnimData *d);

int SpriteAnim_Preload(SpriteAnim *s) {
    SpriteAnimData *d = s->data;
    if (d != 0) {
        return 0;
    }
    return SpriteAnimData_Preload(d);
}
