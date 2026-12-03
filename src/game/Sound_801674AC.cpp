/*
 * 0x801674AC..0x80167744: MnPromptPair's draw, update, deleting destructor
 * and constructor (types/MnPromptPair.h). A prompt that has finished is
 * deleted (Finish) and dropped.
 */
#include "game/types/clMnPedalTasks.h"
#include "game/types/MnPromptPair.h"

extern "C" {
extern void MemoryManager_TimedFree(void *);

#pragma exceptions on

void MnPromptPair_Draw(MnPromptPair *self) {
    if (self->pedal) {
        if (self->pedal->CanDraw()) {
            self->pedal->Draw();
        }
    }
    if (self->handle) {
        if (self->handle->CanDraw()) {
            self->handle->Draw();
        }
    }
}

void MnPromptPair_Update(MnPromptPair *self) {
    if (self->pedal) {
        if (self->pedal->CanUpdate()) {
            self->pedal->Update();
        }
        if (self->pedal->finishState >= 2) {
            self->pedal->Finish();
            self->pedal = 0;
        }
    }
    if (self->handle) {
        if (self->handle->CanUpdate()) {
            self->handle->Update();
        }
        if (self->handle->finishState >= 2) {
            self->handle->Finish();
            self->handle = 0;
        }
    }
}

MnPromptPair *MnPromptPair_dtor(MnPromptPair *self, short flag) {
    if (self) {
        if (self->pedal) {
            self->pedal->Finish();
        }
        if (self->handle) {
            self->handle->Finish();
        }
        if (flag > 0) {
            MemoryManager_TimedFree(self);
        }
    }
    return self;
}

void MnPromptPair_ctor(MnPromptPair *self, int layer) {
    self->layer = layer;
    self->pedal = 0;
    self->handle = 0;
}

}
