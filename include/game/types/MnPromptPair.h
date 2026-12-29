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
    /* Both restart the pedal prompt; they differ only in its label sprite:
     * type 0 (resource 0x88D, the yes/no window) or type 1 (0x88E, the
     * message window). */
    void ShowPedal();
    void ReplacePedal(int picture);
    void ShowPedalForMessage();
    void Draw();
    void Update();
};

#endif /* GAME_TYPES_MNPROMPTPAIR_H */
