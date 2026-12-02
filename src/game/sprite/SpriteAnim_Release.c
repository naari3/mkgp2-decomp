#include "game/types/SpriteAnimData.h"

#include "game/types/SpriteAnim.h"

extern void SpriteAnimData_Free(SpriteAnimData *d);

int SpriteAnim_Release(SpriteAnim *s) {
    if (s->data == 0) {
        return 0;
    }
    SpriteAnimData_Free(s->data);
    s->data = 0;
    s->name = 0;
    return 1;
}
