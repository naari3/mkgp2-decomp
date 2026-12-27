/*
 * clMnCardT0Interface flow callbacks, card-system result tasks and Sci2Card
 * error mapping @ 0x801FD800..0x801FE150.
 */

#include "game/FlowScene.h"
#include "game/types/PlayerData.h"

#include "game/types/FlowController.h"

#include "game/types/clCardErrCheck.h"
#include "game/clCardErrCheck.h"

extern "C" {
extern int g_cardErrorCode;
extern int g_cardErrorAction;
#include "game/Debug.h"
#include "game/Sci2CardRW.h"
}

#include "game/types/clMnCardClasses.h"

extern "C" void clMnCardT0Interface_DrawOwner(FlowController *self) { self->owner->Draw(); }

static inline bool IsSceneActive(FlowController *self) { return self->owner->Find(100) != 0; }

extern "C" void FlowSceneHost_UpdateScenes(FlowController *self) {
    bool active = IsSceneActive(self);
    if (!active) {
        if (g_cardErrorAction == CARDACT_ERROR_DEVICE) {
            card_eject_init();
            g_playerData.Reset(1);
            FlowSceneList *owner = self->owner;
            owner->Add(new clMnCardErr(100), 0);
        } else if (g_cardErrorAction == CARDACT_ERROR_LINK || g_cardErrorAction == CARDACT_CARD_EMPTY) {
            FlowSceneList *owner = self->owner;
            owner->Add(new clMnCardErr(100), 0);
        }
    }
    self->owner->Update();
}

extern "C" bool FlowSceneHost_HasEjectTask(FlowController *self) { return self->owner->Find(100) != 0; }

clCardErrCheck::~clCardErrCheck() { list->KillAll(); }

clCardErrCheck::clCardErrCheck() : list(new clMnTaskManager) {}

static inline int MapCommonCardError(int code) {
    int handled;
    switch (code) {
    case CARDRW_ERR_LINK:
        g_cardErrorCode = CARDERRNO_LINK;
        handled = 1;
        g_cardErrorAction = CARDACT_ERROR_LINK;
        break;
    case CARDRW_ERR_WRITE:
        g_cardErrorCode = CARDERRNO_WRITE;
        handled = 1;
        g_cardErrorAction = CARDACT_ERROR_DEVICE;
        break;
    case CARDRW_ERR_EJECT_JAM:
    case CARDRW_ERR_JAM:
        g_cardErrorCode = CARDERRNO_JAM;
        handled = 1;
        g_cardErrorAction = CARDACT_ERROR_LINK;
        break;
    case CARDRW_ERR_PRINTER:
        g_cardErrorCode = CARDERRNO_PRINTER;
        handled = 1;
        g_cardErrorAction = CARDACT_ERROR_DEVICE;
        break;
    case CARDRW_ERR_SYSTEM:
        g_cardErrorCode = CARDERRNO_SYSTEM;
        handled = 1;
        g_cardErrorAction = CARDACT_ERROR_DEVICE;
        break;
    default:
        handled = 0;
        break;
    }
    return handled;
}

extern "C" int CardErr_CheckSave(int code) {
    g_cardErrorCode = CARDERRNO_NONE;
    g_cardErrorAction = CARDACT_NONE;
    if (MapCommonCardError(code)) {
        return g_cardErrorAction;
    }
    switch (code) {
    case CARDRW_OK:
        break;
    case CARDRW_CARD_EMPTY:
        g_cardErrorCode = CARDERRNO_CARD_EMPTY;
        g_cardErrorAction = CARDACT_CARD_EMPTY;
        break;
    default:
        card_save_trigger(1);
        g_cardErrorAction = CARDACT_RETRY;
        break;
    }
    return g_cardErrorAction;
}

extern "C" int CardErr_CheckSaveAlt(int code) {
    g_cardErrorCode = CARDERRNO_NONE;
    g_cardErrorAction = CARDACT_NONE;
    if (MapCommonCardError(code)) {
        return g_cardErrorAction;
    }
    switch (code) {
    case CARDRW_OK:
        break;
    case CARDRW_CARD_EMPTY:
        g_cardErrorCode = CARDERRNO_CARD_EMPTY;
        g_cardErrorAction = CARDACT_CARD_EMPTY;
        break;
    default:
        card_save_trigger(0);
        g_cardErrorAction = CARDACT_RETRY;
        break;
    }
    return g_cardErrorAction;
}

extern "C" int CardErr_CheckEject(int code) {
    g_cardErrorCode = CARDERRNO_NONE;
    g_cardErrorAction = CARDACT_NONE;
    if (MapCommonCardError(code)) {
        return g_cardErrorAction;
    }
    switch (code) {
    case CARDRW_OK:
        break;
    case CARDRW_CARD_INSIDE:
    default:
        card_eject_init();
        g_cardErrorAction = CARDACT_RETRY;
        break;
    }
    return g_cardErrorAction;
}

extern "C" int CardErr_CheckRead(int code) {
    g_cardErrorCode = CARDERRNO_NONE;
    g_cardErrorAction = CARDACT_NONE;
    if (MapCommonCardError(code)) {
        return g_cardErrorAction;
    }
    switch (code) {
    case CARDRW_OK:
        break;
    case CARDRW_CARD_UNREADABLE:
        g_cardErrorAction = CARDACT_UNREADABLE;
        break;
    case CARDRW_CARD_USED_UP:
        if (Sci2Card_GetUnpackStatusCode() == CARDREAD_UPDATE_PENDING) {
            g_cardErrorAction = CARDACT_UPDATE_PENDING;
        }
        break;
    case CARDRW_ERR_UNUSABLE_CARD:
        g_cardErrorAction = CARDACT_UNUSABLE_STATUS;
        break;
    case CARDRW_CARD_UNUSABLE:
        g_cardErrorAction = CARDACT_UNUSABLE;
        break;
    case CARDRW_CARD_EMPTY:
    case CARDRW_NO_CARD:
    default:
        DebugPrintf("%s %d\n", "MnCardSys.cpp", 0xD7);
        card_send_read_cmd_init();
        g_cardErrorAction = CARDACT_RETRY;
        break;
    }
    return g_cardErrorAction;
}

extern "C" int CardErr_CheckPing(void) {
    int code = Sci2Card_GetPrintErrorCode();
    g_cardErrorCode = CARDERRNO_NONE;
    g_cardErrorAction = CARDACT_NONE;
    if (code == CARDRW_ERR_EJECT_JAM) {
        g_cardErrorCode = CARDERRNO_NONE;
        g_cardErrorAction = CARDACT_RETRY;
        return CARDACT_RETRY;
    }
    if (MapCommonCardError(code)) {
        return g_cardErrorAction;
    }
    if (code != CARDRW_OK) {
        card_send_ping_cmd_init();
        g_cardErrorAction = CARDACT_RETRY;
    }
    return g_cardErrorAction;
}

extern "C" int CardErr_CheckCleaning(int code, unsigned char clean) {
    g_cardErrorCode = CARDERRNO_NONE;
    g_cardErrorAction = CARDACT_NONE;
    if (MapCommonCardError(code)) {
        return g_cardErrorAction;
    }
    switch (code) {
    case CARDRW_OK:
        break;
    case CARDRW_NO_CARD:
    default:
        if (clean == 1) {
            DebugPrintf("%s %d\n", "MnCardSys.cpp", 0x6D);
            card_send_cleaning_cmd_init();
        }
        g_cardErrorAction = CARDACT_RETRY;
        break;
    }
    return g_cardErrorAction;
}
