/*
 * MnPromptPair (0x80167310..0x80167744, types/MnPromptPair.h): the pedal and
 * steering-wheel prompts of the result screens' yes/no and message windows
 * (clCSPartsYNWindow, clCSPartsMsgWindow). Opening and closing the prompts
 * come first, then Draw, Update, the destructor and the constructor.
 */
#include "game/types/clMnPedalTasks.h"
#include "game/types/MnPromptPair.h"
#include "game/clMnSetting.h"

extern "C" {
/* Where the menus put the handle and pedal prompts (clCSPartsChallenge.cpp too); the
 * shared .sdata2 block at 0x806DA848 holds them. */
extern const float g_handlePromptX, g_handlePromptY;
}

/*
 * 0x801674AC..0x80167744: MnPromptPair (types/MnPromptPair.h), the pedal and
 * handle prompts of a menu screen. A prompt that has finished is deleted
 * (Finish) and dropped.
 */

MnPromptPair::MnPromptPair(int layer) {
    this->layer = layer;
    pedal = 0;
    handle = 0;
}

MnPromptPair::~MnPromptPair() {
    if (pedal) {
        pedal->Finish();
    }
    if (handle) {
        handle->Finish();
    }
}

/* Updates the pedal and wheel prompts and drops each once it has finished. */
void MnPromptPair::Update() {
    if (pedal) {
        if (pedal->CanUpdate()) {
            pedal->Update();
        }
        if (pedal->finishState >= 2) {
            pedal->Finish();
            pedal = 0;
        }
    }
    if (handle) {
        if (handle->CanUpdate()) {
            handle->Update();
        }
        if (handle->finishState >= 2) {
            handle->Finish();
            handle = 0;
        }
    }
}

/* Draws the pedal and handle prompts that are ready. */
void MnPromptPair::Draw() {
    if (pedal) {
        if (pedal->CanDraw()) {
            pedal->Draw();
        }
    }
    if (handle) {
        if (handle->CanDraw()) {
            handle->Draw();
        }
    }
}

/* Puts a new pedal prompt in place of the old one. */
inline void MnPromptPair::ReplacePedal(int picture) {
    if (pedal) {
        pedal->Finish();
    }
    pedal = clMnPedalSprTask_Create(picture, layer, 0);
    pedal->SetPos(g_pedalPromptX, g_pedalPromptY);
}

void MnPromptPair::ShowPedalForMessage() {
    ReplacePedal(PEDALS_SKIP);
}

void MnPromptPair::ShowPedal() {
    ReplacePedal(PEDALS_OK);
}

void MnPromptPair::ClosePedal() {
    if (pedal) {
        pedal->Close();
    }
}

/* Tests the handle but finishes the pedal prompt: the original does so. */
void MnPromptPair::ShowHandle() {
    if (handle) {
        pedal->Finish();
    }
    handle = clMnHandleTask_Create(layer, 0);
    handle->SetPos(g_handlePromptX, g_handlePromptY);
}

void MnPromptPair::CloseHandle() {
    if (handle) {
        handle->Close();
    }
}
