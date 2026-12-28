/* clCSResultTA, the time attack result board (0x80149D90..0x8014ADB4):
 * the race time in clock digits and the rank it took in the time attack
 * records (TaRecord_GetLastInsertedRank), with that record's entry. */
#include "game/InputButtons.h"
#include "libc/wchar.h"
#include "game/Clamp.h"
#include "game/types/RaceHud_support.h"
#include "game/GameIds.h"
#include "game/types/clRankLog.h"
#include "game/types/StrPcb.h"
#include "game/types/InputManager.h"
#include "game/speed_curves.h"
#include "game/CSParts.h"
#include "game/types/clResultTask.h"
#include "game/types/clCSPartsMsgWindow.h"
#include "game/types/clCSPartsResultTimeNum.h"
#include "game/types/clCSPartsResultStage.h"
#include "game/types/SpritePairOwner.h"
#include "game/types/clCSResultTA.h"
#include "game/types/TaEntry.h"
/* Eight row heights nothing reads (38 apart). */
static const float sUnusedRowY[8] = { 37.0f, 75.0f, 113.0f, 151.0f, 189.0f, 227.0f, 265.0f, 303.0f };

/* clCSPartsGoal, included without CLYTASK_CLASS_DELETE: this unit's
 * `new` must see no class operator delete, or the constructor's EH cleanup
 * calls a weak clCTaskInterface::operator delete the target does not have. */
#include "game/types/clCSPartsGoal.h"

struct clCSPartsAppearGhost;

struct clCSPartsAppearGhost : clCSPartsMsgWindow {
    clCSPartsAppearGhost() : clCSPartsMsgWindow() {}
    virtual void DrawMessage() {
        Put(0x580, 0, 134.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f);
        if (isEnglishVersion() == 1) {
            Print(-212.0f, -52.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, "Staff ghost car");
            Print(-212.0f, -22.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, "     is available !");
        } else {
            Print(-212.0f, -52.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, "スタッフゴーストが出現");
            Print(-212.0f, -22.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, "するようになりました！");
        }
    }
    virtual ~clCSPartsAppearGhost();
};

inline unsigned char clCSResultTA_Pressed(int mask) {
    return GetInputManager()->GetPlayer(0)->IsPressed(mask);
}

/* The time trial result's rank panel: its title slides in from the left after
 * 10 frames, then the nine digits one after another, 2 frames apart; the
 * banner is drawn over them. */
inline void clCSResultTA_DrawRank(clCSResultTA *self, float alpha) {
    int i;
    float t;
    LUT_Sin12Bit(3.0f * self->blinkT);
    if (self->slideT > 10.0f) {
        t = 1.0f - Saturate<float>((self->slideT - 10.0f) / 25.0f, 0.0f, 1.0f);
        Draw2D_SpriteRGBA(self->layer, 173.0f - 320.0f * t, 112.0f, 1.0f, 1.0f, 1.0f, alpha, 0x9A4, 0);
    }
    for (i = 0; i < 9; i++) {
        if (!(self->slideT < 10.0f + 2.0f * (float)i)) {
            t = Saturate<float>((self->slideT - (8.0f + 2.0f * (float)i)) / 25.0f, 0.0f, 1.0f);
            if (0.0f == t) {
                self->digits[i]->Start();
            }
            self->digits[i]->SetPos((40.0f * (float)i + 139.0f) - 320.0f * (1.0f - t), 155.0f);
            self->digits[i]->alpha = alpha;
            self->digits[i]->Update();
            self->digits[i]->Draw();
        }
    }
    self->slideT += 1.0f;
    self->blinkT += 1.0f;
    if (self->blinkT >= 60.0f) {
        self->blinkT = 0.0f;
    }
    self->banner->alpha = alpha;
    self->banner->Update();
    self->banner->Draw();
}

clCSResultTA::clCSResultTA(int ly, int id) : clCTaskInterface(id) {
    int i;
    layer = ly;
    timer = 0.0f;
    slideT = 0.0f;
    blinkT = 0.0f;
    state = STATE_RANK;
    time = g_totalRaceTime;
    unused30 = -1.0f;
    rank = TaRecord_GetLastInsertedRank();
    cardInReader = Card_IsCardInReader();
    ghostAppeared = RoundResult_GetInstance()->firstClear;
    ghostMsg = 0;
    for (i = 0; i < 6; i++) {
        name[i] = 0;
    }
    for (i = 0; i < 9; i++) {
        int res = Time_GetClockDigit(8 - i, time) + 0x998;
        digits[i] = new clCSPartsResultTimeNum(res);
        digits[i]->SetLayer(ly);
        digits[i]->Start();
    }
    goal = new clCSPartsGoal(ly, 0);
    banner = new clCSPartsResultStage;
    unused64 = 0;
    banner->SetLayer(ly);
    box = new SpritePairOwner(0x74, -1, RES_JOU_CAPTION_SKIP, -1, 4);
    box->Reset();
    box->SetFrontPos(286.0f, 454.0f);
    box->SetFrontHandlePos(345.0f, 450.0f);
    unused6C = 0;
    StrPcb_GetInstance()->ClearStatusBits(STRPCB_LAMP_BLUE);
    StrPcb_GetInstance()->ClearStatusBits(STRPCB_LAMP_RED);
}

clCSResultTA::~clCSResultTA() {
    int i;
    StrPcb_GetInstance()->ClearStatusBits(STRPCB_LAMP_BLUE);
    if (goal != 0) {
        goal->Finish();
    }
    delete banner;
    delete box;
    if (ghostMsg != 0) {
        delete ghostMsg;
    }
    for (i = 0; i < 9; i++) {
        delete digits[i];
    }
}

clCSPartsAppearGhost::~clCSPartsAppearGhost() {
    ReleaseResource(0x580);
}

/* Shows the rank board until 450 frames pass or, after 145, the accel or
 * button 0x2000 is pressed; then waits up to 600 frames more (or for those
 * buttons) and is done. The states between (see State) are never entered. */
void clCSResultTA::Update() {
    float a;
    float t;
    float x;
    switch (this->state) {
    case STATE_RANK:
        clCSResultTA_DrawRank(this, 1.0f);
        if (145.0f == this->timer) {
            StrPcb_GetInstance()->SetStatusBits(STRPCB_LAMP_BLUE, 0);
            this->box->FadeIn();
        }
        if ((this->timer += 1.0f) >= 450.0f ||
            (this->timer > 145.0f && (clCSResultTA_Pressed(INPUT_ACCEL) || clCSResultTA_Pressed(INPUT_ITEM)))) {
            this->box->FadeOut();
            this->timer = 0.0f;
            this->finishState = 1;
            this->state = STATE_WAIT;
        }
        break;
    case STATE_RANK_FADE_OUT:
        a = 1.0f - this->timer / 30.0f;
        clCSResultTA_DrawRank(this, a);
        DrawScreenFill(this->layer, 0.0f, 0.0f, 0.0f, 0.5f * (1.0f - a));
        if ((this->timer += 1.0f) >= 30.0f) {
            this->timer = 0.0f;
            if (this->ghostAppeared == 1) {
                this->state = STATE_GHOST;
            } else if (this->cardInReader == 0) {
                this->state = STATE_RECORD_IN;
            } else {
                this->state = STATE_WAIT;
            }
        }
        break;
    case STATE_GHOST:
        DrawScreenFill(this->layer, 0.0f, 0.0f, 0.0f, 0.5f);
        if (this->ghostMsg == 0) {
            clCSPartsAppearGhost *m = new clCSPartsAppearGhost;
            this->ghostMsg = m;
            if (m != 0) {
                this->ghostMsg->SetLayer(this->layer);
            }
        } else {
            this->ghostMsg->Update();
            if (this->ghostMsg->finished) {
                delete this->ghostMsg;
                this->ghostMsg = 0;
                this->timer = 0.0f;
                if (this->rank >= 0 && this->rank < 10) {
                    if (this->cardInReader == 0) {
                        this->state = STATE_RECORD_IN;
                    } else {
                        this->state = STATE_WAIT;
                    }
                } else {
                    this->finishState = 1;
                    this->state = STATE_DONE;
                }
            }
        }
        break;
    case STATE_RECORD_IN: {
        TaEntry *e;
        clRankLog *p;
        this->timer += 1.0f;
        DrawScreenFill(this->layer, 0.0f, 0.0f, 0.0f, 0.5f);
        t = this->timer;
        x = 284.0f;
        if (t < 10.0f) {
            x += 640.0f;
        } else if (t < 25.0f) {
            x += 640.0f + -660.0f * (t - 10.0f) / 15.0f;
        } else if (t < 30.0f) {
            x += -20.0f + 21.0f * (t - 25.0f) / 5.0f;
        }
        Draw2D_Sprite(this->layer, x, 60.0f, 0x8AE, 0);
        this->unused6C = 0;
        e = TaRecord_GetEntry_Current(this->rank);
        wcscpy((unsigned short *)e, (const unsigned short *)this->name);
        p = teSingleton<clRankLog>::GetInstance();
        if (p != 0) {
            int ra;
            int rb;
            if (p->GetTitleResult(&ra, &rb, 0)) {
                e->title = ra;
                e->titleCount = rb;
            }
        }
        this->state = STATE_RECORD_OUT;
        this->timer = 0.0f;
        break;
    }
    case STATE_RECORD_OUT:
        this->timer += 1.0f;
        DrawScreenFill(this->layer, 0.0f, 0.0f, 0.0f, 0.5f);
        t = this->timer;
        if (t < 7.0f) {
            x = 50.0f * (t / 7.0f) + 284.0f;
        } else if (t < 13.0f) {
            x = 334.0f - 167.0f * ((t - 7.0f) / 6.0f);
        } else if (t < 17.0f) {
            x = 167.0f - 192.0f * ((t - 13.0f) / 4.0f);
        } else if (t < 20.0f) {
            x = -25.0f - 331.0f * ((t - 17.0f) / 3.0f);
        } else {
            x = -356.0f;
        }
        Draw2D_Sprite(this->layer, x, 60.0f, 0x8AE, 0);
        if (this->timer > 20.0f) {
            this->state = STATE_WAIT;
            this->timer = 0.0f;
        }
        break;
    case STATE_WAIT:
        if (0.0f == this->timer) {
            ReleaseResource(0x8AE);
        }
        DrawScreenFill(this->layer, 0.0f, 0.0f, 0.0f, 0.5f);
        if ((this->timer += 1.0f) >= 600.0f || clCSResultTA_Pressed(INPUT_ACCEL) || clCSResultTA_Pressed(INPUT_ITEM)) {
            this->finishState = 1;
            this->timer = 0.0f;
            this->state = STATE_DONE;
        }
        break;
    }
    this->box->Tick();
    if (this->goal != 0) {
        if (this->goal->CanUpdate()) {
            this->goal->Update();
        }
    }
    if (this->ghostMsg != 0) {
        this->ghostMsg->Draw();
    }
    RumbleUpdate();
}

void clCSResultTA::Draw() {
    box->Draw();
    if (goal != 0) {
        if (goal->CanDraw()) {
            goal->Draw();
        }
    }
    if (ghostMsg != 0) {
        ghostMsg->Render();
    }
}
