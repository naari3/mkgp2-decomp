#include "game/types/clRsCardT1.h"
#include "game/types/PlayerData.h"
#include "game/types/clRsContinue.h"
#include "game/SpriteHandle.h"
struct ContinueSettings { char pad[12]; float value; };
extern "C" {
extern ContinueSettings *g_flashFx;
extern unsigned char g_continueChosen, g_continueAsBattleGuest, g_continueAfterGpClear;
extern PlayerData g_playerData;
void card_force_backup_now();
void CardSession_AbortForService();
void *ItemDisplay_GetOrCreate();
void ItemDisplay_Hide(void *);
#include "game/BootDispatcher.h"
clSceneInterface *clCSSceneNextRaceBT_Create();
clSceneInterface *clRsContinue00_Create();
clSceneInterface *clCSSceneChangeSingle_Create();
clSceneInterface *clRsCard_Create();
clSceneInterface *clCSSceneNextRaceGP_Create();
#include "game/clGame.h"
void PlayerData_RefreshAllCupsComplete(void *);
void HSD_StateInvalidate(unsigned int);
void FlashFx_FadeOut(ContinueSettings *);
#include "game/clMnPopup.h"
}
inline clRsContinue::clRsContinue()
    : child(0), route(ROUTE_CONTINUE), list(new clMnTaskManager), fader(new clIntCounter)
{
    PreloadResource(0x1ECD);
    PreloadResource(0x72F);
    PreloadResource(0x734);
    PreloadResource(0x730);
    if ((0.0f == g_flashFx->value) == 1)
        fader.p->Set(255, 0, 15);
    card_force_backup_now();
    CardSession_AbortForService();
}
inline clRsContinueBT::clRsContinueBT() {
    if (g_continueAfterGpClear) route = ROUTE_NEXT_RACE;
    else route = ROUTE_CONTINUE;
    Start(route);
}
inline clRsContinueTA::clRsContinueTA() { fader.p->Set(255, 0, 15); route = ROUTE_CONTINUE; Start(route); }
inline clRsContinueGP::clRsContinueGP() {
    PlayerData_RefreshAllCupsComplete(&g_playerData);
    if (g_continueAfterGpClear && g_continueChosen)
        route = ROUTE_NEXT_RACE;
    else
        route = ROUTE_CONTINUE;
    Start(route);
}

/* Deferred generation: reverse target order. */
clRsContinue::~clRsContinue() {
    MnTaskManager_KillAll(list.p);
    ItemDisplay_Hide(ItemDisplay_GetOrCreate());
    ReleaseResource(0x72F);
    ReleaseResource(0x734);
    ReleaseResource(0x730);
}

void clRsContinue::Update() {
    list.p->Update();
    if (!child) {
        if (route == ROUTE_FADE_OUT) {
            FlashFx_FadeOut(g_flashFx);
            if (0.0f == g_flashFx->value && fader.p->Value() == 255) {
                clMnTaskManager_Kill(list.p, 0);
                done = 1;
            }
        } else Start(route);
    }
    if (child) {
        if (!child->done) child->Update();
        else Finish(route);
    }
    ResCtrl ctrl;
    unsigned char color = fader.p->Value();
    ctrl.mode = 2;
    ctrl.SetSize(640.0f, 480.0f);
    ctrl.Show(320.0f, 240.0f, 1.0f);
    ctrl.SetColor(color);
    SpriteHandle_DrawOnce(&ctrl, 7);
    fader.p->Step();
}

void clRsContinue::Draw() {
    if (!done) {
        list.p->Draw();
        if (child)
            child->Draw();
        HSD_StateInvalidate(~0U);
    }
}

clRsContinueGP::~clRsContinueGP() {}

extern "C" clRsContinueGP *clRsContinueGP_Create() { return new clRsContinueGP; }

void clRsContinueGP::Destroy() { delete this; }

void clRsContinueGP::Start(int route) {
    if (!child) {
        switch (route) {
        case ROUTE_NEXT_RACE: child = clCSSceneNextRaceGP_Create(); break;
        case ROUTE_CONTINUE:
            fader.p->Set(255, 0, 15);
            child = clRsContinue00_Create(); break;
        case ROUTE_CARD: child = clRsCard_Create(); break;
        default: child = 0; break;
        }
    }
}

void clRsContinueGP::Finish(int route) {
    if (child) {
        switch (route) {
        case ROUTE_NEXT_RACE:
            fader.p->Set(0, 255, 15);
            this->route = ROUTE_FADE_OUT;
            break;
        case ROUTE_CONTINUE:
            if (g_continueChosen) {
                fader.p->Set(0, 255, 15);
                this->route = ROUTE_FADE_OUT;
            } else {
                if (ServiceEnable_Get() && !ServiceValue_Get()) this->route = ROUTE_CARD;
                else {
                    fader.p->Set(0, 255, 15);
                    this->route = ROUTE_FADE_OUT;
                }
            }
            break;
        case ROUTE_CARD:
            fader.p->Set(0, 255, 15);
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

extern "C" clRsContinueTA *clRsContinueTA_Create() { return new clRsContinueTA; }

void clRsContinueTA::Destroy() { delete this; }

void clRsContinueTA::Start(int route) {
    if (!child) {
        switch (route) {
        case ROUTE_CONTINUE: child = clRsContinue00_Create(); break;
        case ROUTE_CARD: child = clRsCard_Create(); break;
        case ROUTE_CHANGE_SINGLE:
        default: child = 0; break;
        }
    }
}

void clRsContinueTA::Finish(int route) {
    if (child) {
        switch (route) {
        case ROUTE_CONTINUE:
            if (g_continueChosen) {
                fader.p->Set(0, 255, 15);
                this->route = ROUTE_FADE_OUT;
            } else if (ServiceEnable_Get() && !ServiceValue_Get()) {
                this->route = ROUTE_CARD;
            } else {
                fader.p->Set(0, 255, 15);
                this->route = ROUTE_FADE_OUT;
            }
            break;
        case ROUTE_CHANGE_SINGLE: break;
        case ROUTE_CARD:
            fader.p->Set(0, 255, 15);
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

extern "C" clRsContinueBT *clRsContinueBT_Create() { return new clRsContinueBT; }

void clRsContinueBT::Destroy() { delete this; }

void clRsContinueBT::Start(int route) {
    if (!child) {
        switch (route) {
        case ROUTE_NEXT_RACE: child = clCSSceneNextRaceBT_Create(); break;
        case ROUTE_CONTINUE: child = clRsContinue00_Create(); break;
        case ROUTE_CHANGE_SINGLE: child = clCSSceneChangeSingle_Create(); break;
        case ROUTE_CARD:
            SetLocalPcbRole(0);
            SetSyncTarget(0x33);
            child = clRsCard_Create();
            break;
        default: child = 0; break;
        }
    }
}

void clRsContinueBT::Finish(int route) {
    if (child) {
        switch (route) {
        case ROUTE_NEXT_RACE:
            if (g_continueAsBattleGuest) {
                fader.p->Set(0, 255, 15);
                this->route = ROUTE_FADE_OUT;
            } else this->route = ROUTE_CHANGE_SINGLE;
            break;
        case ROUTE_CONTINUE:
            if (g_continueChosen) {
                if (g_continueAsBattleGuest) {
                    fader.p->Set(0, 255, 15);
                    this->route = ROUTE_FADE_OUT;
                } else this->route = ROUTE_CHANGE_SINGLE;
            } else {
                if (ServiceEnable_Get() && !ServiceValue_Get()) {
                    this->route = ROUTE_CARD;
                } else {
                    fader.p->Set(0, 255, 15);
                    this->route = ROUTE_FADE_OUT;
                }
            }
            break;
        case ROUTE_CHANGE_SINGLE:
            fader.p->Set(0, 255, 15);
            this->route = ROUTE_FADE_OUT;
            break;
        case ROUTE_CARD:
            fader.p->Set(0, 255, 15);
            this->route = ROUTE_FADE_OUT;
            break;
        }
        if (child) {
            child->Destroy();
            child = 0;
        }
    }
}

void clRsCardT1::Finish() { delete this; }
