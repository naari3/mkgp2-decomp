/* The continue scenes after a result: clRsContinue and its GP, TA and
 * battle variants. */
#include "game/ItemDisplay.h"
#include "game/types/clRsCardT1.h"
#include "game/types/PlayerData.h"
#include "game/types/clRsContinue.h"
#include "game/SceneRoleTransitions.h"
#include "game/SpriteHandle.h"
extern "C" {
#include "game/types/FlashFx.h"
#include "game/clFlow.h"
#include "game/Sci2CardRW.h"
#include "game/CardSession.h"
#include "game/BootDispatcher.h"
#include "game/clCSSceneNextRaceBT.h"
#include "game/ContinueScene.h"
#include "game/clCSSceneChangeSingle.h"
#include "game/clCSSceneNextRaceGP.h"
struct clSceneInterface;
struct clSceneInterface *clRsCard_Create(); /* clRsCard.cpp (card units) has no header yet */
#include "game/clGame.h"
#include "sysdolphin/baselib/state.h"
#include "game/clMnPopup.h"
#include "game/GameIds.h"
}
inline clRsContinue::clRsContinue()
    : child(0), route(ROUTE_CONTINUE), list(new clMnTaskManager), fader(new clIntCounter) {
    PreloadResource(RES_BLANK);
    PreloadResource(0x72F);
    PreloadResource(RES_SEL_CARD_MARIO);
    PreloadResource(0x730);
    /* the `== 1` on the comparison is in the code (a cror and a test) */
    if ((0.0f == g_flashFx->alpha) == 1) {
        fader->Set(255, 0, 15);
    }
    card_force_backup_now();
    CardSession_AbortForService();
}
inline clRsContinueBT::clRsContinueBT() {
    if (g_continueAfterGpClear) {
        route = ROUTE_NEXT_RACE;
    } else {
        route = ROUTE_CONTINUE;
    }
    Start(route);
}
inline clRsContinueTA::clRsContinueTA() {
    fader->Set(255, 0, 15);
    route = ROUTE_CONTINUE;
    Start(route);
}
inline clRsContinueGP::clRsContinueGP() {
    g_playerData.RefreshAllCupsComplete();
    if (g_continueAfterGpClear && g_continueChosen) {
        route = ROUTE_NEXT_RACE;
    } else {
        route = ROUTE_CONTINUE;
    }
    Start(route);
}

/* Deferred generation: reverse target order. */
clRsContinue::~clRsContinue() {
    list->KillAll();
    ItemDisplay_GetOrCreate()->Hide();
    ReleaseResource(0x72F);
    ReleaseResource(RES_SEL_CARD_MARIO);
    ReleaseResource(0x730);
}

void clRsContinue::Update() {
    list->Update();
    if (!child) {
        if (route == ROUTE_FADE_OUT) {
            g_flashFx->FadeOut();
            if (0.0f == g_flashFx->alpha && fader->Value() == 255) {
                clMnTaskManager_Kill(list.get(), 0);
                done = 1;
            }
        } else {
            Start(route);
        }
    }
    if (child) {
        if (!child->done) {
            child->Update();
        } else {
            Finish(route);
        }
    }
    ResCtrl ctrl;
    unsigned char color = fader->Value();
    ctrl.mode = RESCTRL_TEV_COLOR;
    ctrl.SetSize(640.0f, 480.0f);
    ctrl.Show(320.0f, 240.0f, 1.0f);
    ctrl.SetColor(color);
    ctrl.DrawOnce(7);
    fader->Step();
}

void clRsContinue::Draw() {
    if (!done) {
        list->Draw();
        if (child) {
            child->Draw();
        }
        HSD_StateInvalidate(~0U);
    }
}

clRsContinueGP::~clRsContinueGP() {}

extern "C" struct clSceneInterface *clRsContinueGP_Create() { return new clRsContinueGP; }

void clRsContinueGP::Destroy() { delete this; }

void clRsContinueGP::Start(int route) {
    if (!child) {
        switch (route) {
        case ROUTE_NEXT_RACE:
            child = clCSSceneNextRaceGP_Create();
            break;
        case ROUTE_CONTINUE:
            fader->Set(255, 0, 15);
            child = clRsContinue00_Create();
            break;
        case ROUTE_CARD:
            child = clRsCard_Create();
            break;
        default:
            child = 0;
            break;
        }
    }
}

void clRsContinueGP::Finish(int route) {
    if (child) {
        switch (route) {
        case ROUTE_NEXT_RACE:
            fader->Set(0, 255, 15);
            this->route = ROUTE_FADE_OUT;
            break;
        case ROUTE_CONTINUE:
            if (g_continueChosen) {
                fader->Set(0, 255, 15);
                this->route = ROUTE_FADE_OUT;
            } else {
                if (CardRwAvailable_Get() && !CardRwOff_Get()) {
                    this->route = ROUTE_CARD;
                } else {
                    fader->Set(0, 255, 15);
                    this->route = ROUTE_FADE_OUT;
                }
            }
            break;
        case ROUTE_CARD:
            fader->Set(0, 255, 15);
            this->route = ROUTE_FADE_OUT;
            break;
        }
        if (child) {
            child->Destroy();
            child = 0;
        }
    }
}

clRsContinueTA::~clRsContinueTA() {}

extern "C" clSceneInterface *clRsContinueTA_Create() { return new clRsContinueTA; }

void clRsContinueTA::Destroy() { delete this; }

void clRsContinueTA::Start(int route) {
    if (!child) {
        switch (route) {
        case ROUTE_CONTINUE:
            child = clRsContinue00_Create();
            break;
        case ROUTE_CARD:
            child = clRsCard_Create();
            break;
        case ROUTE_CHANGE_SINGLE:
        default:
            child = 0;
            break;
        }
    }
}

void clRsContinueTA::Finish(int route) {
    if (child) {
        switch (route) {
        case ROUTE_CONTINUE:
            if (g_continueChosen) {
                fader->Set(0, 255, 15);
                this->route = ROUTE_FADE_OUT;
            } else if (CardRwAvailable_Get() && !CardRwOff_Get()) {
                this->route = ROUTE_CARD;
            } else {
                fader->Set(0, 255, 15);
                this->route = ROUTE_FADE_OUT;
            }
            break;
        case ROUTE_CHANGE_SINGLE:
            break;
        case ROUTE_CARD:
            fader->Set(0, 255, 15);
            this->route = ROUTE_FADE_OUT;
            break;
        }
        if (child) {
            child->Destroy();
            child = 0;
        }
    }
}

clRsContinueBT::~clRsContinueBT() {}

extern "C" clSceneInterface *clRsContinueBT_Create() { return new clRsContinueBT; }

void clRsContinueBT::Destroy() { delete this; }

void clRsContinueBT::Start(int route) {
    if (!child) {
        switch (route) {
        case ROUTE_NEXT_RACE:
            child = clCSSceneNextRaceBT_Create();
            break;
        case ROUTE_CONTINUE:
            child = clRsContinue00_Create();
            break;
        case ROUTE_CHANGE_SINGLE:
            child = clCSSceneChangeSingle_Create();
            break;
        case ROUTE_CARD:
            SetLocalPcbRole(0);
            SetSyncTarget(SYNC_TO_CARD);
            child = clRsCard_Create();
            break;
        default:
            child = 0;
            break;
        }
    }
}

void clRsContinueBT::Finish(int route) {
    if (child) {
        switch (route) {
        case ROUTE_NEXT_RACE:
            if (g_continueAsBattleGuest) {
                fader->Set(0, 255, 15);
                this->route = ROUTE_FADE_OUT;
            } else {
                this->route = ROUTE_CHANGE_SINGLE;
            }
            break;
        case ROUTE_CONTINUE:
            if (g_continueChosen) {
                if (g_continueAsBattleGuest) {
                    fader->Set(0, 255, 15);
                    this->route = ROUTE_FADE_OUT;
                } else {
                    this->route = ROUTE_CHANGE_SINGLE;
                }
            } else {
                if (CardRwAvailable_Get() && !CardRwOff_Get()) {
                    this->route = ROUTE_CARD;
                } else {
                    fader->Set(0, 255, 15);
                    this->route = ROUTE_FADE_OUT;
                }
            }
            break;
        case ROUTE_CHANGE_SINGLE:
            fader->Set(0, 255, 15);
            this->route = ROUTE_FADE_OUT;
            break;
        case ROUTE_CARD:
            fader->Set(0, 255, 15);
            this->route = ROUTE_FADE_OUT;
            break;
        }
        if (child) {
            child->Destroy();
            child = 0;
        }
    }
}

/* The code of this function follows clRsCard.cpp's static initialiser, so it
 * belongs to this file or to a header's inline copy; as an inline of
 * types/clRsCardT1.h it came out in front of the initialiser. */
void clRsCardT1::Finish() { delete this; }
