/* ---- MnPromptPair_Prompts.cpp ---- */
/*
 * 0x80167310..0x801674AC: MnPromptPair, opening and closing its prompts
 * (types/MnPromptPair.h).
 */
#include "game/types/clMnPedalTasks.h"
#include "game/types/MnPromptPair.h"

extern "C" {

/* Where the menus put the handle and pedal prompts (ResultFx.c too); the
 * shared .sdata2 block at 0x806DA848 holds them. */
extern const float g_handlePromptX, g_handlePromptY;
extern const float g_pedalPromptX, g_pedalPromptY;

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
    self->handle->SetPos(g_handlePromptX, g_handlePromptY);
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
    self->pedal->SetPos(g_pedalPromptX, g_pedalPromptY);
}

void MnPromptPair_ShowPedalAlt(MnPromptPair *self) {
    if (self->pedal) {
        self->pedal->Finish();
    }
    self->pedal = clMnPedalSprTask_Create(1, self->layer, 0);
    self->pedal->SetPos(g_pedalPromptX, g_pedalPromptY);
}

}

/* ---- MnPromptPair.cpp ---- */
/*
 * 0x801674AC..0x80167744: MnPromptPair's draw, update, deleting destructor
 * and constructor (types/MnPromptPair.h). A prompt that has finished is
 * deleted (Finish) and dropped.
 */
#include "game/types/clMnPedalTasks.h"
#include "game/types/MnPromptPair.h"

extern "C" {
extern void MemoryManager_TimedFree(void *);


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
