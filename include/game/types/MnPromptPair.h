#ifndef GAME_TYPES_MNPROMPTPAIR_H
#define GAME_TYPES_MNPROMPTPAIR_H

/*
 * The pedal and steering-wheel prompts of a yes/no or message window, as
 * one 0xC-byte object (game/MnPromptPair.cpp). Users: clCSPartsYNWindow.cpp,
 * clCSPartsMsgWindow.cpp.
 */
struct clMnPedalSprTask;
struct clMnHandleTask;

struct MnPromptPair {
    int layer;
    clMnPedalSprTask *pedal;
    clMnHandleTask *handle;
    MnPromptPair(int layer);
    ~MnPromptPair();
    void CloseHandle();
    void ShowHandle();
    void ClosePedal();
    void ShowPedal();
    void ShowPedalAlt();
    void Draw();
    void Update();
};

#endif /* GAME_TYPES_MNPROMPTPAIR_H */
