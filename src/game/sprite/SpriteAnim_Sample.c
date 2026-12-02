#include "game/SpriteAnimTraversal_private.h"

unsigned char SpriteAnim_Sample(SpriteAnim *s, int wanted, SpriteAnimSample *out) {
    if (s->data == 0) {
        return 0;
    }
    if (out == 0) {
        return 0;
    }
    return fn_8019F5BC(s, s->data->frames, 0, 0, 0, 0, wanted, out,
                       s->x, s->y, s->scaleX, s->scaleY, s->rotation, s->alpha);
}
