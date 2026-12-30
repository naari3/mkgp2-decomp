#include "game/GameIds.h"
#include "game/clEnemyFace.h"
#include "game/clGame.h"
extern "C" unsigned int g_kartSlotLastHitModel[8] = { 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x00000000, 0x00000000 };
extern "C" unsigned int g_kartSlotMaskVariant[8] = { 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x00000000, 0x00000000 };
struct KartDriver;

/* An item hit this kart: put up its face mark, and keep the hitting item's
 * model; for the mask (ITEM_KAMEN) the model says which of the three masks. */
void KartDriver::RecordItemHit(int item, int modelIndex) {
    EnemyFace_Request(this, item);
    for (int i = 0; i < 8; ++i) {
        if (RaceSlot_GetDriverPtr(i) == this) {
            g_kartSlotLastHitModel[i] = modelIndex;
            if (item == ITEM_KAMEN) {
                g_kartSlotMaskVariant[i] = modelIndex - ITEMMODEL_IT_W_00_MASK_01;
            }
            break;
        }
    }
}

/* Which of the three masks (0..2) last hit this kart, -1 before the first; 0
 * for a kart in none of the race slots. */
int KartDriver::GetMaskVariant() {
    for (int i = 0; i < 8; ++i) {
        if (RaceSlot_GetDriverPtr(i) == this) {
            return g_kartSlotMaskVariant[i];
        }
    }
    return 0;
}
