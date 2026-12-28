/*
 * 0x8014640C..0x801477BC: clCSPartsYNWindow, the yes/no (continue) window.
 * -inline deferred: the functions are written in reverse address order.
 */
#include "game/misc3d/Draw2D.h"
#include "game/GameIds.h"
#include <stdarg.h>

#include "game/types/InputPlayer.h"
#include "game/types/clMnTimeSprTask.h"
#include "game/types/SelSlot.h"

#include "game/clMnBackTask.h"
extern "C" {
struct InputManager;
#include "game/InputMgr.h"
#include "game/UISeHelpers.h"
/* The yes and no buttons: where they rest, their colours when picked and
 * not, and how far each rests from the middle of the window (320, 262),
 * which is where they fly in from. The last table is computed: the unit's
 * static initializer fills it. */
extern const float g_ynWindowButtonOffsets[2][2] = {
    { 178.0f, 306.0f },
    { 478.0f, 306.0f }
};
extern const float kYNWindowButtonTint[2][4] = {
    { 1.0f, 1.0f, 1.0f, 1.0f },
    { 0.5f, 0.5f, 1.0f, 1.0f }
};
extern const float g_ynWindowBurstDirs[2][2] = {
    { 320.0f - g_ynWindowButtonOffsets[0][0], 262.0f - g_ynWindowButtonOffsets[0][1] },
    { 320.0f - g_ynWindowButtonOffsets[1][0], 262.0f - g_ynWindowButtonOffsets[1][1] }
};
#include <stdio.h>
class clCSPartsYNWindow;

}

#include "game/CSParts.h"
#include "game/UISeHelpers.h"
#include "game/types/MnPromptPair.h"
#include "game/types/clCSPartsWindowArrow.h"
#include "game/types/clCSPartsYNWindow.h"
/* SetCursor and TickTimer as IsReady expands them. */
inline bool CountDown(clCSPartsYNWindow *self) {
    if (self->timer > 0) {
        self->timer--;
        UiSE_CountdownTick(self->timer);
        return 1;
    }
    return 0;
}
/* clCSPartsYNWindow::mode: the window grows in, takes input, waits for the
 * picked button's press animation, lets YES's slot finish, bursts the picked
 * button out and fades the other, then stays hidden. */
enum YNWindowMode {
    YNWIN_OPENING = 0,
    YNWIN_SELECTING = 1,
    YNWIN_DECIDED = 2,
    YNWIN_YES_SETTLE = 3,
    YNWIN_CLOSING = 4,
    YNWIN_DONE = 5
};

inline void Select(clCSPartsYNWindow *self, int idx) {
    if (self->mode == YNWIN_SELECTING && self->cur != idx) {
        if (self->slots[self->cur].t >= 0.0f) {
            self->slots[self->cur].t = -1.0f;
        }
        self->cur = idx;
        self->modeTimer = 0.0f;
        UiSE_SelectChange();
    }
}
clCSPartsYNWindow::clCSPartsYNWindow(int cursor) {
    int i;
    mode = YNWIN_OPENING;
    modeTimer = 0.0f;
    cur = cursor;
    timer = 1200;
    cd = 0;
    prompts = new MnPromptPair(0);
    arrow = new clCSPartsWindowArrow;
    arrow->SetLayer(obj);
    for (i = 0; i < 2; i++) {
        slots[i].ox = 0.0f;
        slots[i].oy = 0.0f;
        slots[i].scx = 0.0f;
        slots[i].scy = 0.0f;
        if (i == cur) {
            slots[i].sel = 15.0f;
        } else {
            slots[i].sel = 0.0f;
        }
        slots[i].t = -1.0f;
    }
}

clCSPartsYNWindow::~clCSPartsYNWindow() {
    if (cd != 0) {
        cd->Finish();
    }
    delete prompts;
    delete arrow;
}

/* The frames left to choose (1200 at first); a negative count is ignored. */
void clCSPartsYNWindow::SetTimer(int frames) {
    if (frames < 0) {
        return;
    }
    this->timer = frames;
}

/* Counts the time left down by one frame, with the countdown sound. 0 once it
 * has run out. */
unsigned char clCSPartsYNWindow::TickTimer() {
    if (this->timer > 0) {
        this->timer = this->timer - 1;
        UiSE_CountdownTick(this->timer);
        return 1;
    }
    return 0;
}

/* Starts button idx's press animation unless it already runs. */
void clCSPartsYNWindow::StartSlotAnim(int idx) {
    if (idx < 0 || idx >= 2) {
        return;
    }
    if (this->slots[idx].t < 0.0f) {
        this->slots[idx].t = 0.0f;
    }
}

/* Moves the choice to idx (0 or 1) while choosing: the old button's
 * highlight starts its fade (t = -1) and the select sound plays. 1 when
 * choosing (also for the button already chosen), 0 otherwise. */
int clCSPartsYNWindow::SetCursor(int idx) {
    if (idx < 0 || idx >= 2) {
        return 0;
    }
    if (this->mode == YNWIN_SELECTING) {
        if (this->cur != idx) {
            if (this->slots[this->cur].t >= 0.0f) {
                this->slots[this->cur].t = -1.0f;
            }
            this->cur = idx;
            this->modeTimer = 0.0f;
            UiSE_SelectChange();
        }
        return 1;
    }
    return 0;
}

int clCSPartsYNWindow::GetCursor() {
    return this->cur;
}

void clCSPartsYNWindow::DrawSprite(int slot, int id, int flags, float x, float y, float sx, float sy, float red,
                                   float green, float blue, float alpha) {
    if (slot < 0 || slot >= 2) {
        return;
    }
    Draw2D_SpriteScaledRGBA(this->obj, x * this->slots[slot].scx + this->slots[slot].ox,
                            y * this->slots[slot].scy + this->slots[slot].oy, sx * this->slots[slot].scx,
                            sy * this->slots[slot].scy, red * this->slots[slot].red, green * this->slots[slot].green,
                            blue * this->slots[slot].blue, alpha * this->slots[slot].alpha, id, flags);
}

void clCSPartsYNWindow::DrawText(int slot, const char *fmt, float x, float y, float sx, float sy, float red,
                                 float green, float blue, float alpha, ...) {
    if (slot < 0 || slot >= 2) {
        return;
    }
    char buf[256] = { 0 };
    va_list ap;
    va_start(ap, alpha);
    vsprintf(buf, fmt, ap);
    va_end(ap);
    Draw2D_TextF1ScaledRGBA(this->obj, x * this->slots[slot].scx + this->slots[slot].ox,
                            y * this->slots[slot].scy + this->slots[slot].oy, sx * this->slots[slot].scx,
                            sy * this->slots[slot].scy, red * this->slots[slot].red, green * this->slots[slot].green,
                            blue * this->slots[slot].blue, alpha * this->slots[slot].alpha, buf);
}

/* One frame of the window by mode (YNWindowMode above): the buttons grow in
 * over 15 frames, the picked one pulses in a 50-frame loop while the player
 * chooses, and IsReady ends the choice; the picked button then bursts out
 * along g_ynWindowBurstDirs while the other shrinks away, and both fade. */
void clCSPartsYNWindow::Update() {
    if (this->mode == YNWIN_DONE) {
        return;
    }
    switch (this->mode) {
    case YNWIN_OPENING: {
        float k = 0.06666667f * this->modeTimer;
        for (int i = 0; i < 2; i++) {
            this->slots[i].ox = 0.0f;
            this->slots[i].oy = 0.0f;
            this->slots[i].scx = k;
            this->slots[i].scy = k;
            this->slots[i].red = 1.0f;
            this->slots[i].green = 1.0f;
            this->slots[i].blue = 1.0f;
            this->slots[i].alpha = 1.0f;
        }
        if ((this->modeTimer += 1.0f) >= 15.0f) {
            this->mode = YNWIN_SELECTING;
            this->modeTimer = 0.0f;
            this->prompts->ShowPedal();
            this->prompts->ShowHandle();
            if (this->cd == 0) {
                this->cd = clMnTimeSprTask_Create(0, 0);
                this->cd->SetPos(586.0f, 55.0f);
            }
            if (this->cur == 0) {
                this->arrow->PlayTrack1();
            } else {
                this->arrow->PlayTrack0();
            }
        }
        break;
    }
    case YNWIN_SELECTING:
        for (int i = 0; i < 2; i++) {
            XfSlot *s = &this->slots[i];
            s->ox = 0.0f;
            s->oy = 0.0f;
            if (i == this->cur && s->sel == 15.0f) {
                float t = this->modeTimer;
                if (t < 15.0f) {
                    float k = 0.06666667f * t;
                    s->scx = 0.06f * k + 1.0f;
                    s->scy = 0.04f * k + 1.0f;
                } else if (t < 20.0f) {
                    float r = 0.2f * (t - 15.0f);
                    s->scx = 1.06f - 0.02f * r;
                    s->scy = 1.04f + 0.02f * r;
                } else if (t < 35.0f) {
                    float k = 0.06666667f * (t - 20.0f);
                    s->scx = 1.04f - 0.08f * k;
                    s->scy = 1.06f - 0.12f * k;
                } else if (t < 40.0f) {
                    float r = 0.2f * (t - 35.0f);
                    s->scx = 0.96f - 0.02f * r;
                    s->scy = 0.94f + 0.02f * r;
                } else {
                    float k = 0.1f * (t - 40.0f);
                    s->scx = 0.06f * k + 0.94f;
                    s->scy = 0.04f * k + 0.96f;
                }
                if ((this->modeTimer += 1.0f) >= 50.0f) {
                    this->modeTimer = 0.0f;
                }
                if (i == 0) {
                    this->arrow->PlayTrack1();
                } else {
                    this->arrow->PlayTrack0();
                }
            } else {
                s->scx = 1.0f;
                s->scy = 1.0f;
            }
            s->red = 1.0f;
            s->green = 1.0f;
            s->blue = 1.0f;
            s->alpha = 1.0f;
        }
        if (this->IsReady()) {
            this->mode = YNWIN_DECIDED;
            this->modeTimer = 0.0f;
        }
        break;
    case YNWIN_DECIDED:
        for (int i = 0; i < 2; i++) {
            this->slots[i].Reset();
        }
        if (this->slots[this->cur].sel == 15.0f) {
            if (this->cur == 0) {
                this->mode = YNWIN_YES_SETTLE;
                if (this->slots[0].t < 0.0f) {
                    this->slots[0].t = 0.0f;
                }
            } else {
                this->mode = YNWIN_CLOSING;
            }
            this->modeTimer = 0.0f;
            this->prompts->ClosePedal();
            this->prompts->CloseHandle();
            UiSE_Decide2();
        }
        break;
    case YNWIN_YES_SETTLE: {
        bool done = true;
        for (int i = 0; i < 2; i++) {
            this->slots[i].Reset();
            if (this->slots[i].t >= 0.0f) {
                done = false;
            }
        }
        if (done) {
            this->mode = YNWIN_CLOSING;
            this->modeTimer = 0.0f;
        }
        break;
    }
    case YNWIN_CLOSING:
        for (int i = 0; i < 2; i++) {
            XfSlot *s = &this->slots[i];
            if (i == this->cur) {
                float t = this->modeTimer;
                if (t <= 5.0f) {
                    s->ox = 0.0f;
                    s->oy = 0.0f;
                    s->scx = 1.0f - 0.2f * (0.2f * this->modeTimer);
                    s->scy = s->scx;
                } else if (t <= 10.0f) {
                    s->ox = 0.0f;
                    s->oy = 0.0f;
                    s->scx = 0.8f - 0.05f * (0.2f * (this->modeTimer - 5.0f));
                    s->scy = s->scx;
                } else if (t <= 25.0f) {
                    float k = 0.06666667f * (t - 10.0f);
                    s->ox = k * g_ynWindowBurstDirs[i][0];
                    s->oy = k * g_ynWindowBurstDirs[i][1];
                    s->scx = 1.75f * k + 0.75f;
                    s->scy = s->scx;
                }
            } else {
                s->ox = 0.0f;
                s->oy = 0.0f;
                if (this->modeTimer <= 10.0f) {
                    s->scx = 0.1f * (10.0f - this->modeTimer);
                    s->scy = s->scx;
                } else {
                    s->scx = 0.0f;
                    s->scy = 0.0f;
                }
            }
            s->red = 1.0f;
            s->green = 1.0f;
            s->blue = 1.0f;
            if (this->modeTimer <= 10.0f) {
                s->alpha = 1.0f;
            } else if (this->modeTimer <= 25.0f) {
                s->alpha = 0.06666667f * (25.0f - this->modeTimer);
            } else {
                s->alpha = 0.0f;
            }
        }
        if ((this->modeTimer += 1.0f) >= 30.0f) {
            this->mode = YNWIN_DONE;
            this->modeTimer = 0.0f;
            this->finished = 1;
        }
        break;
    }
    for (int i = 0; i < 2; i++) {
        XfSlot *s = &this->slots[i];
        if (i == this->cur) {
            if (s->sel < 15.0f) {
                s->sel += 1.0f;
                if (s->sel > 15.0f) {
                    s->sel = 15.0f;
                }
            }
        } else {
            if (s->sel > 0.0f) {
                s->sel -= 1.0f;
                if (s->sel < 0.0f) {
                    s->sel = 0.0f;
                }
            }
        }
        s->ox += g_ynWindowButtonOffsets[i][0];
        s->oy += g_ynWindowButtonOffsets[i][1];
        float k;
        if (s->sel < 5.0f) {
            k = 0.75f - 0.08f * (0.2f * s->sel);
        } else if (s->sel < 10.0f) {
            k = 0.41f * (0.2f * (s->sel - 5.0f)) + 0.67f;
        } else {
            k = 1.08f - 0.08f * (0.2f * (s->sel - 10.0f));
        }
        s->scx *= k;
        s->scy *= k;
        if (i == this->cur) {
            s->red *= kYNWindowButtonTint[0][0];
            s->green *= kYNWindowButtonTint[0][1];
            s->blue *= kYNWindowButtonTint[0][2];
            s->alpha *= kYNWindowButtonTint[0][3];
        } else {
            s->red *= kYNWindowButtonTint[1][0];
            s->green *= kYNWindowButtonTint[1][1];
            s->blue *= kYNWindowButtonTint[1][2];
            s->alpha *= kYNWindowButtonTint[1][3];
        }
        if (s->t >= 0.0f) {
            s->t += 1.0f;
            if (s->t > 50.0f) {
                if (this->mode == YNWIN_SELECTING || this->mode == YNWIN_DECIDED) {
                    s->t = 0.0f;
                } else {
                    s->t = -1.0f;
                }
            }
        }
    }
}

/* Both button panels (sp_ceremony) and, while a button's clock t runs, its
 * highlight (sprite_sel_3_1): it stretches and fades in over 20 frames,
 * squashes and settles, and fades out from 35 to 50. Then DrawExtra, the
 * two captions, the countdown, the prompts and the arrow. */
void clCSPartsYNWindow::Draw() {
    if (this->mode == YNWIN_DONE) {
        return;
    }
    for (int i = 0; i < 2; i++) {
        XfSlot *s = &this->slots[i];
        Draw2D_SpriteScaledRGBA(this->obj, s->ox, s->oy, s->scx, s->scy, s->red, s->green, s->blue, s->alpha,
                                0x8cc, 0);
        float t = s->t;
        if (t >= 0.0f) {
            float sx, sy;
            if (t <= 15.0f) {
                float k = 0.06666667f * t;
                sx = 0.15f * k + 2.5f;
                sy = 0.1f * k + 2.5f;
            } else if (t <= 20.0f) {
                float r = 0.2f * (t - 15.0f);
                sx = 2.65f - 0.05f * r;
                sy = 2.6f + 0.05f * r;
            } else if (t <= 35.0f) {
                float k = 0.06666667f * (t - 20.0f);
                sx = 2.6f - 0.2f * k;
                sy = 2.65f - 0.3f * k;
            } else if (t <= 40.0f) {
                float r = 0.2f * (t - 35.0f);
                sx = 2.4f - 0.05f * r;
                sy = 2.35f + 0.05f * r;
            } else {
                float k = 0.1f * (t - 40.0f);
                sx = 0.12f * k + 2.35f;
                sy = 0.07f * k + 2.4f;
            }
            float alpha;
            if (t <= 20.0f) {
                alpha = 0.05f * t;
            } else if (t <= 35.0f) {
                alpha = 1.0f;
            } else {
                alpha = 0.06666667f * (50.0f - t);
            }
            Draw2D_SpriteScaledRGBA(this->obj, s->ox - 9.0f * s->scx, 11.0f * s->scy + s->oy, s->scx * sx,
                                    s->scy * sy, s->red, s->green, s->blue, s->alpha * alpha, RES_SEL3_GLOW, 1);
        }
    }
    this->DrawExtra();
    Draw2D_SpriteScaledRGBA(this->obj, this->slots[0].ox - 12.0f * this->slots[0].scx,
                            this->slots[0].oy - 88.0f * this->slots[0].scy, this->slots[0].scx,
                            this->slots[0].scy, this->slots[0].red, this->slots[0].green, this->slots[0].blue,
                            this->slots[0].alpha, 0x8ca, 0);
    Draw2D_SpriteScaledRGBA(this->obj, this->slots[1].ox - 12.0f * this->slots[1].scx,
                            this->slots[1].oy - 88.0f * this->slots[1].scy, this->slots[1].scx,
                            this->slots[1].scy, this->slots[1].red, this->slots[1].green, this->slots[1].blue,
                            this->slots[1].alpha, 0x8cb, 0);
    if (this->cd && this->cd->CanUpdate()) {
        this->cd->SetTimer(this->timer);
        this->cd->Update();
    }
    this->prompts->Update();
    this->arrow->Update();
    this->arrow->Draw();
}

void clCSPartsYNWindow::Render() {
    this->prompts->Draw();
    if (this->cd) {
        if (this->cd->CanDraw()) {
            this->cd->Draw();
        }
    }
}

/* Counts the time down and moves the choice with the wheel. True once the
 * time has run out. */
bool clCSPartsYNWindow::IsReady() {
    if (!CountDown(this)) {
        return 1;
    }
    if (this->cur == 0) {
        if (GetInputManager()->GetPlayer(0)->IsPressed(INPUT_STEER_PLUS)) {
            Select(this, 1);
        }
    } else {
        if (GetInputManager()->GetPlayer(0)->IsPressed(INPUT_STEER_MINUS)) {
            Select(this, 0);
        }
    }
    return 0;
}

void clCSPartsYNWindow::DrawExtra() {}
