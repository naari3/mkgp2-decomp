/*
 * MnPromptPair (0x80167310..0x80167744, types/MnPromptPair.h): the pedal and
 * steering-wheel prompts of the result screens' yes/no and message windows
 * (clCSPartsYNWindow, clCSPartsMsgWindow). Opening and closing the prompts
 * come first, then Draw, Update, the destructor and the constructor.
 */
#include "game/types/clMnPedalTasks.h"
#include "game/types/MnPromptPair.h"

extern "C" {

/* Where the menus put the handle and pedal prompts (clCSPartsChallenge.cpp too); the
 * shared .sdata2 block at 0x806DA848 holds them. */
extern const float g_handlePromptX, g_handlePromptY;
extern const float g_pedalPromptX, g_pedalPromptY;

void MnPromptPair::CloseHandle() {
    if (this->handle) {
        this->handle->Close();
    }
}

/* Tests the handle but finishes the pedal prompt: the original does so. */
void MnPromptPair::ShowHandle() {
    if (this->handle) {
        this->pedal->Finish();
    }
    this->handle = clMnHandleTask_Create(this->layer, 0);
    this->handle->SetPos(g_handlePromptX, g_handlePromptY);
}

void MnPromptPair::ClosePedal() {
    if (this->pedal) {
        this->pedal->Close();
    }
}

void MnPromptPair::ShowPedal() {
    if (this->pedal) {
        this->pedal->Finish();
    }
    this->pedal = clMnPedalSprTask_Create(0, this->layer, 0);
    this->pedal->SetPos(g_pedalPromptX, g_pedalPromptY);
}

void MnPromptPair::ShowPedalForMessage() {
    if (this->pedal) {
        this->pedal->Finish();
    }
    this->pedal = clMnPedalSprTask_Create(1, this->layer, 0);
    this->pedal->SetPos(g_pedalPromptX, g_pedalPromptY);
}
}

/*
 * 0x801674AC..0x80167744: MnPromptPair's draw, update, deleting destructor
 * and constructor (types/MnPromptPair.h). A prompt that has finished is
 * deleted (Finish) and dropped.
 */

extern "C" {

void MnPromptPair::Draw() {
    if (this->pedal) {
        if (this->pedal->CanDraw()) {
            this->pedal->Draw();
        }
    }
    if (this->handle) {
        if (this->handle->CanDraw()) {
            this->handle->Draw();
        }
    }
}

void MnPromptPair::Update() {
    if (this->pedal) {
        if (this->pedal->CanUpdate()) {
            this->pedal->Update();
        }
        if (this->pedal->finishState >= 2) {
            this->pedal->Finish();
            this->pedal = 0;
        }
    }
    if (this->handle) {
        if (this->handle->CanUpdate()) {
            this->handle->Update();
        }
        if (this->handle->finishState >= 2) {
            this->handle->Finish();
            this->handle = 0;
        }
    }
}

extern "C++" MnPromptPair::~MnPromptPair() {
    if (pedal) {
        pedal->Finish();
    }
    if (handle) {
        handle->Finish();
    }
}

extern "C++" MnPromptPair::MnPromptPair(int layer) {
    this->layer = layer;
    pedal = 0;
    handle = 0;
}

}
