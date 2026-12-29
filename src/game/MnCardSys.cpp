/*
 * 0x801FD800..0x801FE150: clCardErrCheck (the card error watcher of the
 * menus and the race HUD) and the CardErr_Check* functions, one per card
 * job: each turns the job's result (CardRwResult) into the error number
 * shown (g_cardErrorCode) and what the caller does next (g_cardErrorAction),
 * starting the job again where it can.
 */

#include "game/FlowScene.h"
#include "game/types/PlayerData.h"
#include "game/types/clCardErrCheck.h"
#include "game/clCardErrCheck.h"
#include "game/types/clMnCardClasses.h"
#include "game/Debug.h"
#include "game/Sci2CardRW.h"

extern "C" {
extern int g_cardErrorCode;
extern int g_cardErrorAction;
}

/* The device errors every CardErr_Check* shares: sets g_cardErrorCode and
 * g_cardErrorAction (a link error or a jam: CARDACT_ERROR_LINK; a write,
 * printer or system error: CARDACT_ERROR_DEVICE) and returns 1; 0 for any
 * other code. */
static int MapCommonCardError(int code) {
    switch (code) {
    case CARDRW_ERR_LINK:
        g_cardErrorCode = CARDERRNO_LINK;
        g_cardErrorAction = CARDACT_ERROR_LINK;
        return 1;
    case CARDRW_ERR_WRITE:
        g_cardErrorCode = CARDERRNO_WRITE;
        g_cardErrorAction = CARDACT_ERROR_DEVICE;
        return 1;
    case CARDRW_ERR_EJECT_JAM:
    case CARDRW_ERR_JAM:
        g_cardErrorCode = CARDERRNO_JAM;
        g_cardErrorAction = CARDACT_ERROR_LINK;
        return 1;
    case CARDRW_ERR_PRINTER:
        g_cardErrorCode = CARDERRNO_PRINTER;
        g_cardErrorAction = CARDACT_ERROR_DEVICE;
        return 1;
    case CARDRW_ERR_SYSTEM:
        g_cardErrorCode = CARDERRNO_SYSTEM;
        g_cardErrorAction = CARDACT_ERROR_DEVICE;
        return 1;
    default:
        return 0;
    }
}

static inline void ClearCardError() {
    g_cardErrorCode = CARDERRNO_NONE;
    g_cardErrorAction = CARDACT_NONE;
}

/* The result of waiting for a card: a device error, or without a card the
 * insert command sent again (with retry set) and CARDACT_RETRY. */
extern "C" int CardErr_CheckInsert(int code, unsigned char retry) {
    ClearCardError();
    if (MapCommonCardError(code)) {
        return g_cardErrorAction;
    }
    switch (code) {
    case CARDRW_OK:
        break;
    case CARDRW_NO_CARD:
    default:
        if (retry == 1) {
            DebugPrintf("%s %d\n", __FILE__, 109);
            card_send_insert_cmd_init();
        }
        g_cardErrorAction = CARDACT_RETRY;
        break;
    }
    return g_cardErrorAction;
}

/* The result of cancelling a card command: an eject jam is retried
 * silently, a device error is reported, any other failure sends the
 * cancel again. */
extern "C" int CardErr_CheckCancel(void) {
    int code = Sci2Card_GetJobResult();
    ClearCardError();
    if (code == CARDRW_ERR_EJECT_JAM) {
        g_cardErrorCode = CARDERRNO_NONE;
        g_cardErrorAction = CARDACT_RETRY;
        return CARDACT_RETRY;
    }
    if (MapCommonCardError(code)) {
        return g_cardErrorAction;
    }
    if (code != CARDRW_OK) {
        card_send_cancel_cmd_init();
        g_cardErrorAction = CARDACT_RETRY;
    }
    return g_cardErrorAction;
}

/* The result of reading a card: unreadable, unusable or waiting for an
 * update are reported; a used-up card with no update pending passes as
 * read; an empty card, no card or anything else reads again. */
extern "C" int CardErr_CheckRead(int code) {
    ClearCardError();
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
        DebugPrintf("%s %d\n", __FILE__, 215);
        card_send_read_cmd_init();
        g_cardErrorAction = CARDACT_RETRY;
        break;
    }
    return g_cardErrorAction;
}

/* The result of ejecting a card: a device error, or with the card still
 * inside the eject sent again. */
extern "C" int CardErr_CheckEject(int code) {
    ClearCardError();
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

/* The result of writing a new card: a device error, the reader out of
 * blank cards, or the write sent again. */
extern "C" int CardErr_CheckNewCardSave(int code) {
    ClearCardError();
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

/* The result of a card rewrite (renew): a device error, the reader out of
 * cards, or for any other failure the write sent again (CARDACT_RETRY).
 * CardErr_CheckNewCardSave is the same for a new card's first write. */
extern "C" int CardErr_CheckRewrite(int code) {
    ClearCardError();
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

inline clCardErrCheck::~clCardErrCheck() {
    list->KillAll();
}

clCardErrCheck::clCardErrCheck() : list(new clMnTaskManager) {}

/* ASSUMED: nothing calls it, so the linker dropped it. A function that deletes
 * a clCardErrCheck has to stand here: the destructor is inline (its table comes
 * after clMnTaskManager's) and is written out behind its first user, which in
 * the image is after HasEjectTask and before the constructor. */
void clCardErrCheck_Delete(clCardErrCheck *self) {
    delete self;
}

/* True while the card error menu is up. */
bool clCardErrCheck::HasEjectTask() {
    return list->Find(100) != 0;
}

/* Opens the card error menu (task 100) when a card error asks for one and
 * none is up, then runs the list. */
void clCardErrCheck::UpdateScenes() {
    bool active = this->list->Find(100) != 0;
    if (!active) {
        if (g_cardErrorAction == CARDACT_ERROR_DEVICE) {
            card_eject_init();
            g_playerData.Reset(1);
            clMnTaskManager *owner = list.get();
            owner->Add(new clMnCardErr(100), 0);
        } else if (g_cardErrorAction == CARDACT_ERROR_LINK || g_cardErrorAction == CARDACT_CARD_EMPTY) {
            clMnTaskManager *owner = list.get();
            owner->Add(new clMnCardErr(100), 0);
        }
    }
    list->Update();
}

void clCardErrCheck::DrawScenes() {
    list->Draw();
}
