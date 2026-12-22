/*
 * clMnCardT0Interface flow callbacks, card-system result tasks and Sci2Card
 * error mapping @ 0x801FD800..0x801FE150.
 */

#include "game/FlowScene.h"
#include "game/types/PlayerData.h"

#include "game/types/FlowController.h"

#include "game/types/clCardErrCheck.h"

extern "C" {
extern int g_cardErrorCode;
extern int g_cardErrorAction;
extern PlayerData g_playerData;
void PlayerData_Reset(PlayerData *data, int mode);
extern const char clCardErrCheck_rodata_803BFEF8[];
void DebugPrintf(const char *fmt, ...);
void card_save_trigger(int mode);
void card_eject_init(void);
void card_send_read_cmd_init(void);
void card_send_ping_cmd_init(void);
void card_send_cleaning_cmd_init(void);
int Sci2Card_GetUnpackStatusCode(void);
int Sci2Card_GetPrintErrorCode(void);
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

extern "C" bool FlowSceneHost_HasEjectTask(FlowController *self) {
    return MnTaskManager_Find(self->owner, 100) != 0;
}

clCardErrCheck::~clCardErrCheck() {
    MnTaskManager_KillAll(list.p);
}

clCardErrCheck::clCardErrCheck() : list(new clMnTaskManager) {
}

static inline int MapCommonCardError(int code) {
    int handled;
    switch (code) {
    case 101:
        g_cardErrorCode = 0x33;
        handled = 1;
        g_cardErrorAction = 6;
        break;
    case 102:
        g_cardErrorCode = 0x34;
        handled = 1;
        g_cardErrorAction = 7;
        break;
    case 100:
    case 104:
        g_cardErrorCode = 0x35;
        handled = 1;
        g_cardErrorAction = 6;
        break;
    case 105:
        g_cardErrorCode = 0x36;
        handled = 1;
        g_cardErrorAction = 7;
        break;
    case 106:
        g_cardErrorCode = 0x37;
        handled = 1;
        g_cardErrorAction = 7;
        break;
    default:
        handled = 0;
        break;
    }
    return handled;
}

extern "C" int CardErr_CheckSave(int code) {
    g_cardErrorCode = 0;
    g_cardErrorAction = 0;
    if (MapCommonCardError(code)) {
        return g_cardErrorAction;
    }
    switch (code) {
    case 1:
        break;
    case 2:
        g_cardErrorCode = 1;
        g_cardErrorAction = 5;
        break;
    default:
        card_save_trigger(1);
        g_cardErrorAction = 9;
        break;
    }
    return g_cardErrorAction;
}

extern "C" int CardErr_CheckSaveAlt(int code) {
    g_cardErrorCode = 0;
    g_cardErrorAction = 0;
    if (MapCommonCardError(code)) {
        return g_cardErrorAction;
    }
    switch (code) {
    case 1:
        break;
    case 2:
        g_cardErrorCode = 1;
        g_cardErrorAction = 5;
        break;
    default:
        card_save_trigger(0);
        g_cardErrorAction = 9;
        break;
    }
    return g_cardErrorAction;
}

extern "C" int CardErr_CheckEject(int code) {
    g_cardErrorCode = 0;
    g_cardErrorAction = 0;
    if (MapCommonCardError(code)) {
        return g_cardErrorAction;
    }
    switch (code) {
    case 1:
        break;
    case 7:
    default:
        card_eject_init();
        g_cardErrorAction = 9;
        break;
    }
    return g_cardErrorAction;
}

extern "C" int CardErr_CheckRead(int code) {
    g_cardErrorCode = 0;
    g_cardErrorAction = 0;
    if (MapCommonCardError(code)) {
        return g_cardErrorAction;
    }
    switch (code) {
    case 1:
        break;
    case 4:
        g_cardErrorAction = 1;
        break;
    case 3:
        if (Sci2Card_GetUnpackStatusCode() == 6) g_cardErrorAction = 2;
        break;
    case 103:
        g_cardErrorAction = 3;
        break;
    case 5:
        g_cardErrorAction = 4;
        break;
    case 2:
    case 6:
    default:
        DebugPrintf("%s %d\n", clCardErrCheck_rodata_803BFEF8, 0xD7);
        card_send_read_cmd_init();
        g_cardErrorAction = 9;
        break;
    }
    return g_cardErrorAction;
}

extern "C" int CardErr_CheckPing(void) {
    int code = Sci2Card_GetPrintErrorCode();
    g_cardErrorCode = 0;
    g_cardErrorAction = 0;
    if (code == 100) {
        g_cardErrorCode = 0;
        g_cardErrorAction = 9;
        return 9;
    }
    if (MapCommonCardError(code)) {
        return g_cardErrorAction;
    }
    if (code != 1) {
        card_send_ping_cmd_init();
        g_cardErrorAction = 9;
    }
    return g_cardErrorAction;
}

extern "C" int CardErr_CheckCleaning(int code, unsigned char clean) {
    g_cardErrorCode = 0;
    g_cardErrorAction = 0;
    if (MapCommonCardError(code)) {
        return g_cardErrorAction;
    }
    switch (code) {
    case 1:
        break;
    case 6:
    default:
        if (clean == 1) {
            DebugPrintf("%s %d\n", clCardErrCheck_rodata_803BFEF8, 0x6D);
            card_send_cleaning_cmd_init();
        }
        g_cardErrorAction = 9;
        break;
    }
    return g_cardErrorAction;
}
