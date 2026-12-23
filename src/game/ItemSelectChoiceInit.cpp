#include "game/ItemSelectRefillPrivate.h"
extern "C" {
extern const int g_itemGridIds[6][10];
const char *Item_GetLocalizedAsset(int, int);
#include "game/TextRenderer_Draw.h"
}
static inline int ChoiceCharacter() {
    int character = g_characterId;
    if (character < 0) character = 0;
    if (character >= 13) character = 0;
    return character;
}
RefillChoice::RefillChoice() {
    phase = 0;
    timer = 0;
    row = 0;
    column = 0;
    active = 0;
    selected = 0;
    done = 1;
    resource = 0x13b9;
    count = 0;
    for (int i = 0; i < 4; i++) {
        groups[i] = 0;
    }
    slots[0][0] = -1;
    slots[0][1] = -1;
    slots[1][0] = -1;
    slots[1][1] = -1;
    slots[2][0] = -1;
    slots[2][1] = -1;
    for (int i = 0; i < 4; i++) {
        text[i] = 0;
    }
    TextManager text;
    PlayerData *player = &g_playerData;
    int row;
    int column;
    for (row = 0; row < 6; ++row) {
        for (column = 0; column < 11; ++column) {
            int character = ChoiceCharacter();
            int id;
            if (column >= 10) id = ItemUnlock_Get(character, row);
            else id = g_itemGridIds[row][column];
            if (player->unlockFlags[id] == 1) {
                int descriptor = PlayerData_ResolveUnlockedIdByIndex(player, id);
                TexMgr_SetTexture(&text, Item_GetLocalizedAsset(descriptor, 0));
                TexMgr_Apply(&text);
                TexMgr_SetTexture(&text, Item_GetLocalizedAsset(descriptor, 1));
            }
        }
    }
}
