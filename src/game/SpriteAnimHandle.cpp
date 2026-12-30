/*
 * SpriteAnimHandle (a Sprite with a cached copy of its animation parameters)
 * and the small helpers behind it, 0x8023EF38..0x8023F76C: create a sprite
 * once, whether the card can be used, the VS bonus setting. -inline deferred:
 * the functions are written in reverse address order.
 */
#include "game/GameIds.h"
#include "game/sprite/Sprite.h"
#include "game/types/SpriteAnimHandle.h"
#include "game/SpritePairOwner.h"
#include "game/types/SpriteResourceId.h"
#include "game/SpriteGroupCreate.h"
#include "game/types/BackupData.h"
#include "game/PCBCheck.h"
#include "game/types/PcbLinkSlot.h"
#include "game/SafeDelete.h"

/* The VS bonus setting: this cabinet's link status, or the saved setting
 * while the link is not ready. */
unsigned char VsBonus_IsEnabled(void) {
    if (PcbSlot_IsReadyByIndex(0)) {
        return PcbSlot_GetByIndex(0)->hdr.bytes.status.vsBonus != 0;
    } else {
        return g_backupData.options.vsBonus;
    }
}

/* Whether this cabinet plays with cards now, from the operator settings
 * (REGION_ENG never does; REGION_ENG_A needs the card reader switched on and
 * present) and, when linked, from the first cabinet's reader. No card is
 * looked at. */
unsigned char IsCardPlayAvailable(void) {
    int region = g_backupData.options.region;

    if (region == REGION_ENG) {
        return 0;
    }
    if (region == REGION_ENG_A) {
        if (g_backupData.options.cardRw == 0) {
            return 0;
        }
        if (g_backupData.options.cardRwAvailable == 0) {
            return 0;
        }
        if (g_backupData.options.cabinet != 1 && (int)PcbSlot_GetSceneByIndex(0) > 0 &&
            (int)PcbSlot_GetSceneByIndex(0) < SYNC_SERVICE_MENU && PcbSlot_GetByIndex(0)->hdr.bytes.status.cardRw == 0) {
            return 0;
        }
    }
    return 1;
}

void Sprite_CreateOnce(Sprite **self, const SpriteResourceId *resource, int loop, float x, float y) {
    if (!*self) {
        *self = new Sprite(resource->id);
        (*self)->SetPos(x, y);
        (*self)->SetLoop(loop);
    }
}

void SpriteGroup_CreateOrInit(SpriteAnimHandle **out, const int *resource, int loop, float x, float y) {
    if (*out == 0) {
        *out = new SpriteAnimHandle(*resource);
        (*out)->sprite->SetPos(x, y);
        (*out)->sprite->SetLoop(loop);
    }
}

SpriteAnimHandle::SpriteAnimHandle(int resource) : sprite(0) {
    sprite = new Sprite(resource);
    short *src = sprite->data->params;
    for (int i = 0; i < 50; ++i) {
        keys[i] = src[i];
        params[i] = src[i];
        if (src[i] == -1) break;
    }
}

SpriteAnimHandle::~SpriteAnimHandle() {
    Flush();
    SAFE_DELETE(sprite);
}

/* Gives every parameter that was changed its original value back (up to 50,
 * ending at -1), then releases the sprite. */
void SpriteAnimHandle::Flush() {
    if (sprite) {
        for (int i = 0; i < 50; ++i) {
            if (keys[i] == -1) break;
            if (params[i] != keys[i]) {
                sprite->SetAnimParam(params[i], keys[i]);
                params[i] = keys[i];
            }
        }
        sprite->Release();
    }
}

void SpriteAnimHandle::Reload(int resource) {
    Flush();
    if (sprite) {
        sprite->Load(resource, 1, 0);
        LoadKeys();
    }
}

/* Swaps the picture oldParam for newParam on the first key currently
 * showing it, and remembers the new one. */
void SpriteAnimHandle::SetAnimParamCached(int oldParam, int newParam) {
    if (sprite) {
        for (int i = 0; i < 50; i++) {
            if (keys[i] == -1) {
                break;
            }
            if (oldParam == params[i]) {
                sprite->SetAnimParam(oldParam, newParam);
                params[i] = newParam;
                break;
            }
        }
    }
}

/* Sets key's picture to param, whatever it shows now. */
void SpriteAnimHandle::SetKey(int key, int param) {
    if (sprite) {
        for (int i = 0; i < 50; i++) {
            if (keys[i] == -1) {
                break;
            }
            if (key == keys[i]) {
                sprite->SetAnimParam(params[i], param);
                params[i] = param;
                break;
            }
        }
    }
}
