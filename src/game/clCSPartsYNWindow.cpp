#include "game/misc3d/Draw2D.h"
#include "game/types/c_region.h"
C_REGION_BEGIN
/*
 * 0x80146410..0x80147468: clCSPartsYNWindow, the yes/no (continue) window.
 */
C_REGION_END
#include <stdarg.h>

#include "game/types/InputPlayer.h"
#include "game/types/clMnTimeSprTask.h"
#include "game/types/SelSlot.h"

/* TOP-END */

extern "C" {
struct InputManager;
struct InputManager *GetInputManager(void);
InputPlayer *InputMgr_GetPlayer(struct InputManager *mgr, int idx);
void UiSE_CountdownTick(int n);
void UiSE_SelectChange(void);
extern void clMnTimeSprTask_SetTimer(clMnTimeSprTask *c, int timer);
extern void UiSE_Decide2(void);
extern void clMnTimeSprTask_SetPos(clMnTimeSprTask *c, float x, float y);
extern clMnTimeSprTask *clMnTimeSprTask_Create(int a, int b);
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
int vsprintf(char *buf, const char *fmt, va_list ap);
class clCSPartsYNWindow;

}

#include "game/CSParts.h"
extern "C" void YnSelectSound(void *);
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
            self->slots[self->cur].t = (-1.0f);
        }
        self->cur = idx;
        self->modeTimer = 0.0f;
        UiSE_SelectChange();
    }
}
void clCSPartsYNWindow::DrawExtra() {}

bool clCSPartsYNWindow::IsReady()
{
    clCSPartsYNWindow *self = this;
    if (!CountDown(self)) {
        return 1;
    }
    if (self->cur == 0) {
        if (InputMgr_GetPlayer(GetInputManager(), 0)->IsPressed(0x20)) {
            Select(self, 1);
        }
    } else {
        if (InputMgr_GetPlayer(GetInputManager(), 0)->IsPressed(0x10)) {
            Select(self, 0);
        }
    }
    return 0;
}

void clCSPartsYNWindow::Render()
{
    clCSPartsYNWindow *self = this;
    self->prompts->Draw();
    if (self->cd) {
        if (self->cd->CanDraw()) {
            self->cd->Draw();
        }
    }
}

void clCSPartsYNWindow::Draw()
{
    clCSPartsYNWindow *self = this;
    if (self->mode == YNWIN_DONE) {
        return;
    }
    for (int i = 0; i < 2; i++) {
        XfSlot *s = &self->slots[i];
        Draw2D_SpriteScaledRGBA(self->obj, s->ox, s->oy, s->scx, s->scy, s->red, s->green, s->blue, s->alpha, 0x8cc, 0);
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
            Draw2D_SpriteScaledRGBA(self->obj, s->ox - 9.0f * s->scx, 11.0f * s->scy + s->oy, s->scx * sx, s->scy * sy, s->red, s->green, s->blue, s->alpha * alpha, 0x730, 1);
        }
    }
    self->DrawExtra();
    Draw2D_SpriteScaledRGBA(self->obj, self->slots[0].ox - 12.0f * self->slots[0].scx, self->slots[0].oy - 88.0f * self->slots[0].scy, self->slots[0].scx, self->slots[0].scy, self->slots[0].red, self->slots[0].green, self->slots[0].blue, self->slots[0].alpha, 0x8ca, 0);
    Draw2D_SpriteScaledRGBA(self->obj, self->slots[1].ox - 12.0f * self->slots[1].scx, self->slots[1].oy - 88.0f * self->slots[1].scy, self->slots[1].scx, self->slots[1].scy, self->slots[1].red, self->slots[1].green, self->slots[1].blue, self->slots[1].alpha, 0x8cb, 0);
    if (self->cd && self->cd->CanUpdate()) {
        clMnTimeSprTask_SetTimer(self->cd, self->timer);
        self->cd->Update();
    }
    self->prompts->Update();
    self->arrow->Update();
    self->arrow->Draw();
}

void clCSPartsYNWindow::Update()
{
    clCSPartsYNWindow *self = this;
    if (self->mode == YNWIN_DONE) {
        return;
    }
    switch (self->mode) {
    case YNWIN_OPENING: {
        float k = 0.06666667f * self->modeTimer;
        for (int i = 0; i < 2; i++) {
            self->slots[i].ox = 0.0f;
            self->slots[i].oy = 0.0f;
            self->slots[i].scx = k;
            self->slots[i].scy = k;
            self->slots[i].red = 1.0f;
            self->slots[i].green = 1.0f;
            self->slots[i].blue = 1.0f;
            self->slots[i].alpha = 1.0f;
        }
        if ((self->modeTimer += 1.0f) >= 15.0f) {
            self->mode = YNWIN_SELECTING;
            self->modeTimer = 0.0f;
            self->prompts->ShowPedal();
            self->prompts->ShowHandle();
            if (self->cd == 0) {
                self->cd = clMnTimeSprTask_Create(0, 0);
                clMnTimeSprTask_SetPos(self->cd, 586.0f, 55.0f);
            }
            if (self->cur == 0) {
                self->arrow->PlayTrack1();
            } else {
                self->arrow->PlayTrack0();
            }
        }
        break;
    }
    case YNWIN_SELECTING:
        for (int i = 0; i < 2; i++) {
            XfSlot *s = &self->slots[i];
            s->ox = 0.0f;
            s->oy = 0.0f;
            if (i == self->cur && s->sel == 15.0f) {
                float t = self->modeTimer;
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
                if ((self->modeTimer += 1.0f) >= 50.0f) {
                    self->modeTimer = 0.0f;
                }
                if (i == 0) {
                    self->arrow->PlayTrack1();
                } else {
                    self->arrow->PlayTrack0();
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
        if (self->IsReady()) {
            self->mode = YNWIN_DECIDED;
            self->modeTimer = 0.0f;
        }
        break;
    case YNWIN_DECIDED:
        for (int i = 0; i < 2; i++) {
            self->slots[i].Reset();
        }
        if (self->slots[self->cur].sel == 15.0f) {
            if (self->cur == 0) {
                self->mode = YNWIN_YES_SETTLE;
                if (self->slots[0].t < 0.0f) {
                    self->slots[0].t = 0.0f;
                }
            } else {
                self->mode = YNWIN_CLOSING;
            }
            self->modeTimer = 0.0f;
            self->prompts->ClosePedal();
            self->prompts->CloseHandle();
            UiSE_Decide2();
        }
        break;
    case YNWIN_YES_SETTLE: {
        bool done = true;
        for (int i = 0; i < 2; i++) {
            self->slots[i].Reset();
            if (self->slots[i].t >= 0.0f) {
                done = false;
            }
        }
        if (done) {
            self->mode = YNWIN_CLOSING;
            self->modeTimer = 0.0f;
        }
        break;
    }
    case YNWIN_CLOSING:
        for (int i = 0; i < 2; i++) {
            XfSlot *s = &self->slots[i];
            if (i == self->cur) {
                float t = self->modeTimer;
                if (t <= 5.0f) {
                    s->ox = 0.0f;
                    s->oy = 0.0f;
                    s->scx = 1.0f - 0.2f * (0.2f * self->modeTimer);
                    s->scy = s->scx;
                } else if (t <= 10.0f) {
                    s->ox = 0.0f;
                    s->oy = 0.0f;
                    s->scx = 0.8f - 0.05f * (0.2f * (self->modeTimer - 5.0f));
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
                if (self->modeTimer <= 10.0f) {
                    s->scx = 0.1f * (10.0f - self->modeTimer);
                    s->scy = s->scx;
                } else {
                    s->scx = 0.0f;
                    s->scy = 0.0f;
                }
            }
            s->red = 1.0f;
            s->green = 1.0f;
            s->blue = 1.0f;
            if (self->modeTimer <= 10.0f) {
                s->alpha = 1.0f;
            } else if (self->modeTimer <= 25.0f) {
                s->alpha = 0.06666667f * (25.0f - self->modeTimer);
            } else {
                s->alpha = 0.0f;
            }
        }
        if ((self->modeTimer += 1.0f) >= 30.0f) {
            self->mode = YNWIN_DONE;
            self->modeTimer = 0.0f;
            self->finished = 1;
        }
        break;
    }
    for (int i = 0; i < 2; i++) {
        XfSlot *s = &self->slots[i];
        if (i == self->cur) {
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
        if (i == self->cur) {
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
                if (self->mode == YNWIN_SELECTING || self->mode == YNWIN_DECIDED) {
                    s->t = 0.0f;
                } else {
                    s->t = -1.0f;
                }
            }
        }
    }
}

void clCSPartsYNWindow::DrawText(int idx, const char *fmt, float x, float y, float sx, float sy, float c0, float c1, float c2, float c3, ...) {
    if (idx < 0 || idx >= 2) {
        return;
    }
    char buf[256] = {0};
    va_list ap;
    va_start(ap, c3);
    vsprintf(buf, fmt, ap);
    va_end(ap);
    Draw2D_TextF1ScaledRGBA(this->obj, x * this->slots[idx].scx + this->slots[idx].ox, y * this->slots[idx].scy + this->slots[idx].oy, sx * this->slots[idx].scx, sy * this->slots[idx].scy, c0 * this->slots[idx].red, c1 * this->slots[idx].green, c2 * this->slots[idx].blue, c3 * this->slots[idx].alpha, buf);
}

void clCSPartsYNWindow::DrawSprite(int idx, int a, int b, float x, float y, float sx, float sy, float c0, float c1, float c2, float c3) {
    if (idx < 0 || idx >= 2) {
        return;
    }
    Draw2D_SpriteScaledRGBA(this->obj, x * this->slots[idx].scx + this->slots[idx].ox, y * this->slots[idx].scy + this->slots[idx].oy, sx * this->slots[idx].scx, sy * this->slots[idx].scy, c0 * this->slots[idx].red, c1 * this->slots[idx].green, c2 * this->slots[idx].blue, c3 * this->slots[idx].alpha, a, b);
}

int clCSPartsYNWindow::GetCursor() {
    return this->cur;
}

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
            YnSelectSound(this);
        }
        return 1;
    }
    return 0;
}

void clCSPartsYNWindow::StartSlotAnim(int idx) {
    if (idx < 0 || idx >= 2) {
        return;
    }
    if (this->slots[idx].t < 0.0f) {
        this->slots[idx].t = 0.0f;
    }
}

unsigned char clCSPartsYNWindow::TickTimer() {
    if (this->timer > 0) {
        this->timer = this->timer - 1;
        UiSE_CountdownTick(this->timer);
        return 1;
    }
    return 0;
}

void clCSPartsYNWindow::SetTimer(int v) {
    if (v < 0) {
        return;
    }
    this->timer = v;
}

clCSPartsYNWindow::~clCSPartsYNWindow() {
    if (cd != 0) cd->Finish();
    delete prompts;
    delete arrow;
}
clCSPartsYNWindow::clCSPartsYNWindow(int n) {
    int i;
    mode = YNWIN_OPENING;
    modeTimer = 0.0f;
    cur = n;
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
        if (i == cur) slots[i].sel = 15.0f;
        else slots[i].sel = 0.0f;
        slots[i].t = -1.0f;
    }
}
