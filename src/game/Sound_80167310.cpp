/*
 * 0x80167310..0x801674AC: MnPromptPair, opening and closing its prompts
 * (types/MnPromptPair.h).
 */
#include "game/types/clMnPedalTasks.h"
#include "game/types/MnPromptPair.h"

extern "C" {

#pragma exceptions on

void MnPromptPair_CloseHandle(MnPromptPair *self) {
    if (self->handle) {
        clMnHandleTask_Close(self->handle);
    }
}

/* Tests the handle but finishes the pedal prompt: the original does so. */
void MnPromptPair_ShowHandle(MnPromptPair *self) {
    if (self->handle) {
        self->pedal->Finish();
    }
    self->handle = clMnHandleTask_Create(self->layer, 0);
    self->handle->SetPos(89.0f, 458.0f);
}

void MnPromptPair_ClosePedal(MnPromptPair *self) {
    if (self->pedal) {
        clMnPedalSprTask_Close(self->pedal);
    }
}

void MnPromptPair_ShowPedal(MnPromptPair *self) {
    if (self->pedal) {
        self->pedal->Finish();
    }
    self->pedal = clMnPedalSprTask_Create(0, self->layer, 0);
    self->pedal->SetPos(315.0f, 457.0f);
}

void MnPromptPair_ShowPedalAlt(MnPromptPair *self) {
    if (self->pedal) {
        self->pedal->Finish();
    }
    self->pedal = clMnPedalSprTask_Create(1, self->layer, 0);
    self->pedal->SetPos(315.0f, 457.0f);
}

}
