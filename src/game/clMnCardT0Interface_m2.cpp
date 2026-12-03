/*
 * clMnCardT0Interface base and the card-eject result task (clMnCardErr) @ 0x801FD320..0x801FD924.
 */

#include "game/FlowScene.h"
#include "game/types/PlayerData.h"

#include "game/types/FlowController.h"

extern "C" {
extern int g_cardErrorAction;
extern PlayerData g_playerData;
void card_eject_init(void);
void PlayerData_Reset(PlayerData *data, int mode);
}

#include "game/types/clMnCardClasses.h"

extern "C" void clMnCardT0Interface_DrawOwner(FlowController *self) {
    self->owner->Draw();
}

static inline bool IsSceneActive(FlowController *self) {
    return MnTaskManager_Find(self->owner, 100) != 0;
}

extern "C" void FlowSceneHost_UpdateScenes(FlowController *self) {
    bool active = IsSceneActive(self);
    if (!active) {
        if (g_cardErrorAction == 7) {
            card_eject_init();
            PlayerData_Reset(&g_playerData, 1);
            FlowSceneList *owner = self->owner;
            MnTaskManager_Add(owner, new clMnCardErr(100), 0);
        } else if (g_cardErrorAction == 6 || g_cardErrorAction == 5) {
            FlowSceneList *owner = self->owner;
            MnTaskManager_Add(owner, new clMnCardErr(100), 0);
        }
    }
    self->owner->Update();
}
