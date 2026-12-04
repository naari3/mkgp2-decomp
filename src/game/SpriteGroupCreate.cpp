/*
 * Small scene helpers @ 0x8023F444..0x8023F76C, one unit: create a sprite
 * (group) once, the local card slot check and the VS bonus flag.
 */
#include "game/SpriteAnimHandle_private.h"
extern "C" void SpriteGroup_CreateOrInit(SpriteAnimHandle **out, int *__restrict resource, int mode, float x, float y) {
    if (*out == 0) {
        *out = new SpriteAnimHandle(resource);
        (*out)->sprite->SetPos(x, y);
        SpriteAnim_SetFlag((*out)->sprite, mode);
    }
}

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

extern "C" {
/*
 * IsCardValid @ 0x8023F65C (size 0xB8).
 *
 * Validates the local PCB's card slot state. Returns 1 if the card is OK to
 * proceed, 0 if validation fails. Reads a small status block at
 * g_backupData (offsets 0x20/0x21/0x23/0x24) and consults
 * PcbSlot_GetSceneByIndex(0) / PcbSlot_GetByIndex(0) for further checks.
 *
 * Behaviour (per Ghidra / disasm):
 *   - state = (signed char)p[0x20];
 *   - if (state == 2) return 0;          // disabled
 *   - if (state == 1) {                   // normal card path
 *         if (p->cardRw == 0) return 0;
 *         if (p->cardRwAvailable == 0) return 0;
 *         if (p[0x21] != 1 &&
 *             PcbSlot_GetSceneByIndex(0) > 0 &&
 *             PcbSlot_GetSceneByIndex(0) < 0x35 &&
 *             ((PcbSlot_GetByIndex(0)[3] >> 4) & 1) == 0) {
 *             return 0;
 *         }
 *     }
 *   - return 1;
 *
 * Note: PcbSlot_GetSceneByIndex(0) is called twice in the && chain -- target asm
 * has two separate `bl` instructions in sequence, no value caching.
 */

#include "game/types/BackupData.h"
extern BackupData g_backupData;

extern unsigned int PcbSlot_GetSceneByIndex(int pcbIdx);
extern unsigned char *PcbSlot_GetByIndex(int pcbIdx);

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
        if (p->cabinet != 1 &&
            (int)PcbSlot_GetSceneByIndex(0) > 0 &&
            (int)PcbSlot_GetSceneByIndex(0) < 0x35 &&
            ((PcbSlot_GetByIndex(0)[3] >> 4) & 1) == 0) {
            return 0;
        }
    }
    return 1;
}
}

/* Local PCB status bit, with the saved status as the offline fallback. */
extern "C" unsigned char PcbSlot_IsReadyByIndex(int);
extern "C" unsigned char *PcbSlot_GetByIndex(int);
#include "game/types/BackupData.h"
extern "C" BackupData g_backupData;
extern "C" unsigned int VsBonus_IsEnabled(void) {
    if (PcbSlot_IsReadyByIndex(0)) { unsigned int bit = PcbSlot_GetByIndex(0)[3] & 1; return (0U - bit | bit) >> 31; }
    else return g_backupData.vsBonus;
}
