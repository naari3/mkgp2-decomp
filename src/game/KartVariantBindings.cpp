/* --- owned .data 0x804EE5D8..0x804EE618 (tools/own_data.py) --- */
extern "C" unsigned int g_kartSlotLastHitValue[8] = { 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x00000000, 0x00000000 };
extern "C" unsigned int g_kartSlotHitFace[8] = { 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x00000000, 0x00000000 };
struct KartDriver;
#include "game/clEnemyFace.h"
extern "C" {
#include "game/KartVariantBindings.h"
#include "game/clGame.h"
}

void KartDriver::RecordItemHit(int resource, int value) {
    EnemyFace_Request(this, resource);
    for (int i = 0; i < 8; ++i) {
        if (RaceSlot_GetDriverPtr(i) == this) {
            g_kartSlotLastHitValue[i] = value;
            if (resource == 0x93) {
                g_kartSlotHitFace[i] = value - 0x8A;
            }
            break;
        }
    }
}

int KartDriver::GetHitFaceVariant() {
    for (int i = 0; i < 8; ++i) {
        if (RaceSlot_GetDriverPtr(i) == this) {
            return g_kartSlotHitFace[i];
        }
    }
    return 0;
}
