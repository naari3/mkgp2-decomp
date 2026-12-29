/* The continue scenes after a result: clRsContinue and its GP, TA and
 * battle variants. */
#include "game/ItemDisplay.h"
#include "game/PlayerData.h"
#include "game/FlowScene.h"
#include "game/types/clSceneInterface.h"
struct clRsContinue : clSceneInterface {
    /* route: the scene Start creates for it, as each Start case shows. */
    enum Route {
        ROUTE_NEXT_RACE = 4,     /* clCSSceneNextRaceGP / BT */
        ROUTE_CONTINUE = 5,      /* clRsContinue00, the continue prompt */
        ROUTE_CHANGE_SINGLE = 6, /* clCSSceneChangeSingle (battle) */
        ROUTE_CARD = 7,          /* clRsCard */
        ROUTE_FADE_OUT = 10      /* no scene: fade out, then done */
    };
    clSceneInterface *child;
    int route;
    std::auto_ptr<clMnTaskManager> list;
    std::auto_ptr<clIntCounter> fader;
    clRsContinue();
    virtual ~clRsContinue();
    virtual void Destroy() = 0;
    virtual void Update();
    virtual void Draw();
    virtual void Start(int) = 0;
    virtual void Finish(int) = 0;
};
struct clRsContinueBT : clRsContinue {
    clRsContinueBT();
    virtual ~clRsContinueBT();
    virtual void Destroy();
    virtual void Start(int);
    virtual void Finish(int);
};
struct clRsContinueTA : clRsContinue {
    clRsContinueTA();
    virtual ~clRsContinueTA();
    virtual void Destroy();
    virtual void Start(int);
    virtual void Finish(int);
};
struct clRsContinueGP : clRsContinue {
    clRsContinueGP();
    virtual ~clRsContinueGP();
    virtual void Destroy();
    virtual void Start(int);
    virtual void Finish(int);
};
#include "game/SceneRoleTransitions.h"
#include "game/SpriteHandle.h"
#include "game/types/FlashFx.h"
#include "game/clFlow.h"
#include "game/Sci2CardRW.h"
#include "game/CardSession.h"
#include "game/BootDispatcher.h"
#include "game/clCSSceneNextRaceBT.h"
#include "game/ContinueScene.h"
#include "game/clCSSceneChangeSingle.h"
#include "game/clCSSceneNextRaceGP.h"
#include "sysdolphin/baselib/state.h"
#include "game/GameIds.h"
#include "game/clGame.h"
#include "game/MenuFade.h"
extern "C" {
struct clSceneInterface;
clSceneInterface *clRsCard_Create(); /* clRsCard.cpp (card units) has no header yet */
}
/* Starts on the continue route, fading in from black when the backdrop is
 * not up, and saves the card. */
inline clRsContinue::clRsContinue()
    : child(0), route(ROUTE_CONTINUE), list(new clMnTaskManager), fader(new clIntCounter) {
    PreloadResource(RES_BLANK);
    PreloadResource(RES_SEL3_SHADOW);
    PreloadResource(RES_SEL_CARD_MARIO);
    PreloadResource(RES_SEL3_GLOW);
    /* the `== 1` on the comparison is in the code (a cror and a test) */
    if ((0.0f == g_flashFx->alpha) == 1) {
        fader->Set(255, 0, 15);
    }
    card_force_backup_now();
    CardSession_PrintResults();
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
    ReleaseResource(RES_SEL3_SHADOW);
    ReleaseResource(RES_SEL_CARD_MARIO);
    ReleaseResource(RES_SEL3_GLOW);
}

/* Runs the child scene of the current route; when it is done, Finish picks
 * the next route, and the last fades the screen out. A full-screen fade is
 * drawn over everything. */
void clRsContinue::Update() {
    list->Update();
    if (!child) {
        if (route == ROUTE_FADE_OUT) {
            g_flashFx->FadeOut();
            if (0.0f == g_flashFx->alpha && fader->Value() == 255) {
                list->Kill(0);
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
    DrawFade(fader);
}

void clRsContinue::Draw() {
    if (!done) {
        list->Draw();
        if (child) {
            child->Draw();
        }
        HSD_StateInvalidate(HSD_STATE_ALL);
    }
}

clRsContinueGP::~clRsContinueGP() {}

extern "C" clSceneInterface *clRsContinueGP_Create() { return new clRsContinueGP; }

void clRsContinueGP::Destroy() { delete this; }

/* The scene of each route: the next race, the continue choice, or the card save. */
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

/* After the next race or the card: fade out. After the continue choice: fade
 * out when the player continued, else go to the card save if the card reader
 * is fitted and on. */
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

/* The child scene of a route: the continue, or the card. */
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

/* After the continue, the card (when the reader is on and the player did
 * not continue) or the fade-out; after the card, the fade-out. */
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

/* The child scene of a route: the next race, the continue, the change to
 * a single game, or the card (leaving the link first). */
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
            SetLocalPcbRole(PCBROLE_NONE);
            SetSyncTarget(SYNC_TO_CARD);
            child = clRsCard_Create();
            break;
        default:
            child = 0;
            break;
        }
    }
}

/* Like GP, but a player who continues without being a guest of the link goes
 * through the change to a single game first. */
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
