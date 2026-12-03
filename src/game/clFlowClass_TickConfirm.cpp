#include "game/FlowScene.h"
#include "game/types/clFlowClass.h"
#include "game/types/AnimIds.h"
extern "C" {
extern AnimIds lbl_8039AA08, lbl_8039AA14;
extern const float lbl_806D9AF0, lbl_806D9AF4, lbl_806D9AF8;
extern int g_ccClass, g_gameMode;
extern signed char g_flowHintFade;
void *GetInputManager();
void *InputMgr_GetPlayer(void *, int);
void SetRumbleMode(int, int, int);
void Sprite_SetupAnim(void *, int, int, int);
void SpriteHandle_Destroy(int);
void Sprite_Destroy(void *, int);
void PlayDecideSE();
void FlowTimer_Set(float);
int clFlowClass_TickConfirm(clFlowClass *self) {
    AnimIds selected = lbl_8039AA08;
    AnimIds normal = lbl_8039AA14;
    if (self->result != -1) return self->result;
    self->timeLeft -= lbl_806D9AF0;
    InputMgr_GetPlayer(GetInputManager(), 0);
    if (GetInput()->held == 1 || self->timeLeft < lbl_806D9AF4) {
        SetRumbleMode(0, 1, 1);
        if (GetInput()) {
            InputState *input = GetInput();
            input->enabled = 0;
            input->held = 0;
            input->edge = 0;
        }
        if (self->selection == 0) g_ccClass = 0;
        if (self->selection == 1) g_ccClass = 1;
        if (self->selection == 2) g_ccClass = 2;
        if (g_gameMode != 2) {
            g_gameMode = self->mode != 0;
            self->result = 13;
            self->count = 3;
            for (int i = 0; i < 3; i++) {
                if (self->sprites[i]) {
                    if (i == self->selection) Sprite_SetupAnim(self->sprites[i], selected.values[i], 1, 0);
                    else Sprite_SetupAnim(self->sprites[i], normal.values[i], 1, 0);
                }
            }
        } else {
            self->result = 12;
            self->state = 9;
            for (int i = 0; i < 3; i++) {
                if (self->sprites[i] && i == self->selection) Sprite_SetupAnim(self->sprites[i], selected.values[i], 1, 0);
            }
        }
        /* Releases 0x18 and 0x1C as sprite handles, although Update keeps
         * flags there: this tick is from another version of the flow. */
        if (self->selectedSpecial) SpriteHandle_Destroy(self->selectedSpecial);
        if (self->indicatorStarted) SpriteHandle_Destroy(self->indicatorStarted);
        if (self->extra) Sprite_SetupAnim(self->extra, 0x45, 1, 0);
        Sprite_Destroy(self->indicator, 1);
        self->indicator = 0;
        self->selectedSpecial = 0;
        self->indicatorStarted = 0;
        self->timeLeft = lbl_806D9AF8;
        g_flowHintFade = -1;
        PlayDecideSE();
    }
    FlowTimer_Set(self->timeLeft);
    return self->result;
}
}
