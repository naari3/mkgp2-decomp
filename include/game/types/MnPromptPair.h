#ifndef GAME_TYPES_MNPROMPTPAIR_H
#define GAME_TYPES_MNPROMPTPAIR_H

/*
 * The pedal and steering-wheel prompts of a yes/no or message window, as
 * one 0xC-byte object of plain functions (game/MnPromptPair_Prompts.cpp,
 * game/MnPromptPair.cpp). Users: clCSPartsYNWindow.c, PushPrompt.c.
 * The constructor is MnPromptPair_ctor (json-renamed).
 */
struct clMnPedalSprTask;
struct clMnHandleTask;

struct MnPromptPair {
    int layer;
    clMnPedalSprTask *pedal;
    clMnHandleTask *handle;
    MnPromptPair(int layer);
};

extern "C" {
void MnPromptPair_CloseHandle(MnPromptPair *self);
void MnPromptPair_ShowHandle(MnPromptPair *self);
void MnPromptPair_ClosePedal(MnPromptPair *self);
void MnPromptPair_ShowPedal(MnPromptPair *self);
void MnPromptPair_ShowPedalAlt(MnPromptPair *self);
void MnPromptPair_Draw(MnPromptPair *self);
void MnPromptPair_Update(MnPromptPair *self);
MnPromptPair *MnPromptPair_dtor(MnPromptPair *self, short flag);
void MnPromptPair_ctor(MnPromptPair *self, int layer);
}

#endif /* GAME_TYPES_MNPROMPTPAIR_H */
