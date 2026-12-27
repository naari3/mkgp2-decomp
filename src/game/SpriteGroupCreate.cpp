/*
 * Small scene helpers @ 0x8023F444..0x8023F76C, one unit: create a sprite
 * (group) once, the local card slot check and the VS bonus flag.
 */
#include "game/SpriteAnimHandle_private.h"
extern "C" void SpriteGroup_CreateOrInit(SpriteAnimHandle **out, const int *resource, int mode, float x, float y) {
    if (*out == 0) {
        *out = new SpriteAnimHandle(resource);
        (*out)->sprite->SetPos(x, y);
        ((*out)->sprite)->SetFlag(mode);
    }
}

#include "game/SpritePairOwner.h"

#include "game/types/SpriteResourceId.h"

static inline void SetPosition(Sprite *self, float x, float y) {
    self->x = x;
    self->y = y;
}

extern "C" void Sprite_CreateOnce(Sprite **self, const SpriteResourceId *resource, int enabled, float x, float y) {
    if (!*self) {
        *self = new Sprite(resource->id, 1, 0);
        SetPosition(*self, x, y);
        (*self)->SetFlag(enabled);
    }
}

extern "C" {
#include "game/types/BackupData.h"
#include "game/PCBCheck.h"
#include "game/types/PcbLinkSlot.h"

/*
 * IsCardValid @ 0x8023F65C: whether the card can be used now (1) or not (0),
 * from the saved settings and the local cabinet's link status.
 * PcbSlot_GetSceneByIndex(0) is called twice in the && chain, as in the binary.
 */
unsigned int IsCardValid(void) {
    BackupData *p = &g_backupData;
    int state = p->region;

    if (state == 2) {
        return 0;
    }
    if (state == 1) {
        if (p->cardRw == 0) {
            return 0;
        }
        if (p->cardRwAvailable == 0) {
            return 0;
        }
        if (p->cabinet != 1 && (int)PcbSlot_GetSceneByIndex(0) > 0 && (int)PcbSlot_GetSceneByIndex(0) < 0x35 &&
            PcbSlot_GetByIndex(0)->hdr.bytes.status.cardRw == 0) {
            return 0;
        }
    }
    return 1;
}
}

/* Local PCB status bit, with the saved status as the offline fallback. */
extern "C" unsigned int VsBonus_IsEnabled(void) {
    if (PcbSlot_IsReadyByIndex(0)) {
        unsigned int bit = PcbSlot_GetByIndex(0)->hdr.bytes.status.vsBonus;
        return (0U - bit | bit) >> 31; /* bit != 0 */
    } else {
        return g_backupData.vsBonus;
    }
}
