#include "game/SpritePairOwner.h"

#include "game/types/SpriteResourceId.h"

static inline void SetPosition(Sprite *self, float x, float y) {
    self->x = x;
    self->y = y;
}

extern "C" void Sprite_CreateOnce(Sprite **self, const SpriteResourceId *resource,
                            int enabled, float x, float y) {
    if (!*self) {
        *self = new Sprite(resource->id, 1, 0);
        SetPosition(*self, x, y);
        SpriteAnim_SetFlag(*self, enabled);
    }
}
