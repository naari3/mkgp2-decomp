#include "game/types/clRsCardT1.h"
#include "game/types/PlayerData.h"
#include "game/types/clRsContinue.h"
struct ContinueSettings { char pad[12]; float value; };
extern "C" {
extern ContinueSettings *g_flashFx;
extern const float lbl_806DBFC8, lbl_806DBFCC, lbl_806DBFD0, lbl_806DBFD4, lbl_806DBFD8, lbl_806DBFDC;
extern unsigned char g_continueChosen, lbl_806D17F1, lbl_806D17F2;
extern PlayerData g_playerData;
void PreloadResource(int);
void card_force_backup_now();
void CardSession_AbortForService();
void *ItemDisplay_GetOrCreate();
void ItemDisplay_Hide(void *);
void ReleaseResource(int);
unsigned char ServiceEnable_Get();
unsigned char ServiceValue_Get();
clSceneInterface *clCSSceneNextRaceBT_Create();
clSceneInterface *clRsContinue00_Create();
clSceneInterface *clCSSceneChangeSingle_Create();
clSceneInterface *clRsCard_Create();
clSceneInterface *clCSSceneNextRaceGP_Create();
void SetLocalPcbRole(int);
void SetSyncTarget(int);
void PlayerData_RefreshAllCupsComplete(void *);
void HSD_StateInvalidate(unsigned int);
void FlashFx_FadeOut(ContinueSettings *);
void clMnTaskManager_Kill(FlowSceneList *, int);
void SpriteHandle_DrawOnce(ResCtrl *, int);
}
inline clRsContinue::clRsContinue()
    : child(0), route(5), list(new clMnTaskManager), fader(new clIntCounter)
{
    PreloadResource(0x1ECD);
    PreloadResource(0x72F);
    PreloadResource(0x734);
    PreloadResource(0x730);
    if ((lbl_806DBFC8 == g_flashFx->value) == 1)
        fader.p->Set(255, 0, 15);
    card_force_backup_now();
    CardSession_AbortForService();
}
inline clRsContinueBT::clRsContinueBT() {
    if (lbl_806D17F2) route = 4;
    else route = 5;
    Start(route);
}
inline clRsContinueTA::clRsContinueTA() { fader.p->Set(255, 0, 15); route = 5; Start(route); }
inline clRsContinueGP::clRsContinueGP() {
    PlayerData_RefreshAllCupsComplete(&g_playerData);
    if (lbl_806D17F2 && g_continueChosen)
        route = 4;
    else
        route = 5;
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
        if (route == 10) {
            FlashFx_FadeOut(g_flashFx);
            if (lbl_806DBFC8 == g_flashFx->value && fader.p->Value() == 255) {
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
    ctrl.SetSize(lbl_806DBFCC, lbl_806DBFD0);
    ctrl.Show(lbl_806DBFD4, lbl_806DBFD8, lbl_806DBFDC);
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
        case 4: child = clCSSceneNextRaceGP_Create(); break;
        case 5:
            fader.p->Set(255, 0, 15);
            child = clRsContinue00_Create(); break;
        case 7: child = clRsCard_Create(); break;
        default: child = 0; break;
        }
    }
}

void clRsContinueGP::Finish(int route) {
    if (child) {
        switch (route) {
        case 4:
            fader.p->Set(0, 255, 15);
            this->route = 10;
            break;
        case 5:
            if (g_continueChosen) {
                fader.p->Set(0, 255, 15);
                this->route = 10;
            } else {
                if (ServiceEnable_Get() && !ServiceValue_Get()) this->route = 7;
                else {
                    fader.p->Set(0, 255, 15);
                    this->route = 10;
                }
            }
            break;
        case 7:
            fader.p->Set(0, 255, 15);
            this->route = 10;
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
        case 5: child = clRsContinue00_Create(); break;
        case 7: child = clRsCard_Create(); break;
        case 6:
        default: child = 0; break;
        }
    }
}

void clRsContinueTA::Finish(int route) {
    if (child) {
        switch (route) {
        case 5:
            if (g_continueChosen) {
                fader.p->Set(0, 255, 15);
                this->route = 10;
            } else if (ServiceEnable_Get() && !ServiceValue_Get()) {
                this->route = 7;
            } else {
                fader.p->Set(0, 255, 15);
                this->route = 10;
            }
            break;
        case 6: break;
        case 7:
            fader.p->Set(0, 255, 15);
            this->route = 10;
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
        case 4: child = clCSSceneNextRaceBT_Create(); break;
        case 5: child = clRsContinue00_Create(); break;
        case 6: child = clCSSceneChangeSingle_Create(); break;
        case 7:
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
        case 4:
            if (lbl_806D17F1) {
                fader.p->Set(0, 255, 15);
                this->route = 10;
            } else this->route = 6;
            break;
        case 5:
            if (g_continueChosen) {
                if (lbl_806D17F1) {
                    fader.p->Set(0, 255, 15);
                    this->route = 10;
                } else this->route = 6;
            } else {
                if (ServiceEnable_Get() && !ServiceValue_Get()) {
                    this->route = 7;
                } else {
                    fader.p->Set(0, 255, 15);
                    this->route = 10;
                }
            }
            break;
        case 6:
            fader.p->Set(0, 255, 15);
            this->route = 10;
            break;
        case 7:
            fader.p->Set(0, 255, 15);
            this->route = 10;
            break;
        }
        if (child) {
            child->Destroy();
            child = 0;
        }
    }
}

void clRsCardT1::Finish() { delete this; }
