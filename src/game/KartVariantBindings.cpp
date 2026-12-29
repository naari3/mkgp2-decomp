/* --- owned .data 0x804EE5D8..0x804EE618 (tools/own_data.py) --- */
extern "C" unsigned int g_kartSlotLastHitModel[8] = { 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x00000000, 0x00000000 };
extern "C" unsigned int g_kartSlotMaskVariant[8] = { 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x00000000, 0x00000000 };
struct KartDriver;
#include "game/GameIds.h"
#include "game/clEnemyFace.h"
#include "game/KartVariantBindings.h"
#include "game/clGame.h"

/* An item hit this kart: put up its face mark, and keep the hitting item's
 * model; for the mask (ITEM_KAMEN) the model says which of the three masks. */
void KartDriver::RecordItemHit(int item, int modelIndex) {
    EnemyFace_Request(this, item);
    for (int i = 0; i < 8; ++i) {
        if (RaceSlot_GetDriverPtr(i) == this) {
            g_kartSlotLastHitModel[i] = modelIndex;
            if (item == ITEM_KAMEN) {
                g_kartSlotMaskVariant[i] = modelIndex - 0x8A;
            }
            break;
        }
    }
}

/* The mask variant of the race slot this kart drives in. */
int KartDriver::GetMaskVariant() {
    for (int i = 0; i < 8; ++i) {
        if (RaceSlot_GetDriverPtr(i) == this) {
            return g_kartSlotMaskVariant[i];
        }
    }
    return 0;
}
