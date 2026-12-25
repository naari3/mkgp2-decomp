#ifndef GAME_FLOWCARD_MENU_INPUT_HPP
#define GAME_FLOWCARD_MENU_INPUT_HPP

/* Small helpers of the card flow and the name entry: the menu input, a colour
 * and the countdown display. Used by clFlowCard.cpp and
 * clCSSceneAccoladeTA.cpp; the includer declares g_pInputState and
 * g_flowCardFader first. */
#include "game/singleton.h"
#include "game/types/InputState.h"
#include "game/types/clTimerDisp.h"

static inline InputState *GetInput() {
    InputState *p = g_pInputState;
    return SINGLETON_INSTANCE(p);
}

/* The stick direction and the held button. Each has a local: NameEntry::Update
 * keeps the two values in those (regalloc_patterns 98). */
static inline int InputDir() {
    int d = GetInput()->dir;
    return d;
}
static inline int InputHeld() {
    int h = GetInput()->held;
    return h;
}

static inline void SetInput(unsigned char en) {
    InputState *in = GetInput();
    in->enabled = en;
    in->held = 0;
    in->edge = 0;
}

static inline unsigned int PackColor(int r, int g, int b, int a) {
    return ((r & 0xFF) << 24) | ((g & 0xFF) << 16) | ((b & 0xFF) << 8) | (a & 0xFF);
}

static inline clTimerDisp *GetFader() {
    return g_flowCardFader ? g_flowCardFader : (g_flowCardFader = new clTimerDisp);
}

#endif /* GAME_FLOWCARD_MENU_INPUT_HPP */
