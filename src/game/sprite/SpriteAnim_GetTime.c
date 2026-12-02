#include "game/types/SpriteAnimData.h"

#include "game/types/SpriteAnim.h"

extern const float lbl_806D97D8;

float SpriteAnim_GetTime(SpriteAnim *s) {
    if (s->data == 0) {
        return lbl_806D97D8;
    }
    return s->time;
}
