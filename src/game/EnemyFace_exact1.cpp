#include "game/EnemyFace_private.h"

void TireSprite_Release() {
    for (int i = 0; i < 2; i++) {
        if (g_tireSpritePalettes[i]) {
            TEXReleasePalette(&g_tireSpritePalettes[i]);
            g_tireSpritePalettes[i] = 0;
        }
        if (g_tireSpriteTextures[i]) {
            MemoryManager_Free(g_tireSpriteTextures[i]);
            g_tireSpriteTextures[i] = 0;
        }
        if (g_tireSpriteTluts[i]) {
            MemoryManager_Free(g_tireSpriteTluts[i]);
            g_tireSpriteTluts[i] = 0;
        }
    }
}
