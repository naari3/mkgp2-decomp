#include "game/types/SpriteAnimData.h"

#include "game/types/SpriteAnim.h"

unsigned char SpriteAnim_IsLooping(SpriteAnim *s) {
    if (s->data == 0) {
        return 0;
    }
    return s->flag;
}
