/*
 * 0x80231D4C..0x802321D4: clFAllDisp, the pulsing "ALL" banner (resource
 * 0xC6F) that slides in above the face icons.
 * Owns .rodata 0x803DB630..0x803DB6E0: the leading block holds the RTTI names
 * of weak classes whose copies the linker dropped.
 */
#include "game/types/text_word.h"

#include "game/FlowScene.h"
#include "game/SpriteHandle.h"
#include "game/clGame.h"


#pragma force_active on
/* Class name strings (clFloatCounter, clCounterInterface, clIntCounter,
 * clCTaskInterface, clYTaskInterface, clFaceNRightEye, clFaceNamidaITask,
 * clFaceNLeftEye, clFaceNTears), packed as words.
 * fakematch (hand-written class names): these are the RTTI names of classes
 * the unit used, kept in .rodata after the linker dropped their tables; the
 * clFaceN* classes appear nowhere else in the binary. natural: the classes
 * themselves, with their weak tables, as dead-stripped users marked ASSUMED
 * (matching_rules §0, 12-02 00:07Z); not tried yet. */
extern const unsigned int kFAllDisp_classNames[40] = {TEXT_WORD('c', 'l', 'F', 'l'), TEXT_WORD('o', 'a', 't', 'C'), TEXT_WORD('o', 'u', 'n', 't'), TEXT_WORD('e', 'r', 0, 0), TEXT_WORD('c', 'l', 'C', 'o'), TEXT_WORD('u', 'n', 't', 'e'), TEXT_WORD('r', 'I', 'n', 't'), TEXT_WORD('e', 'r', 'f', 'a'), TEXT_WORD('c', 'e', 0, 0), TEXT_WORD('c', 'l', 'I', 'n'), TEXT_WORD('t', 'C', 'o', 'u'), TEXT_WORD('n', 't', 'e', 'r'), 0x00000000, TEXT_WORD('c', 'l', 'C', 'T'), TEXT_WORD('a', 's', 'k', 'I'), TEXT_WORD('n', 't', 'e', 'r'), TEXT_WORD('f', 'a', 'c', 'e'), 0x00000000, TEXT_WORD('c', 'l', 'Y', 'T'), TEXT_WORD('a', 's', 'k', 'I'), TEXT_WORD('n', 't', 'e', 'r'), TEXT_WORD('f', 'a', 'c', 'e'), 0x00000000, TEXT_WORD('c', 'l', 'F', 'a'), TEXT_WORD('c', 'e', 'N', 'R'), TEXT_WORD('i', 'g', 'h', 't'), TEXT_WORD('E', 'y', 'e', 0), TEXT_WORD('c', 'l', 'F', 'a'), TEXT_WORD('c', 'e', 'N', 'a'), TEXT_WORD('m', 'i', 'd', 'a'), TEXT_WORD('I', 'T', 'a', 's'), TEXT_WORD('k', 0, 0, 0), TEXT_WORD('c', 'l', 'F', 'a'), TEXT_WORD('c', 'e', 'N', 'L'), TEXT_WORD('e', 'f', 't', 'E'), TEXT_WORD('y', 'e', 0, 0), TEXT_WORD('c', 'l', 'F', 'a'), TEXT_WORD('c', 'e', 'N', 'T'), TEXT_WORD('e', 'a', 'r', 's'), 0x00000000};
#pragma force_active reset

#include "game/types/clFAllDisp.h"

/* Called once per frame from the kart driver; empty. */
void clFAllDisp::Update() {}

void clFAllDisp::Draw() {
    if (g_finalLapCoinJumpEnabled == 1) {
        return;
    }
    if (visible) {
        ResCtrl r;
        float s = scale->Value();
        r.resId = 0xC6F;
        float px = x;
        float dy = -19.2f;
        r.Show(px, (y + dy) + slide->Value(), 1.0f);
        r.SetScale(s);
        r.DrawOnce(3);
        r.mode = RESCTRL_TEV_TINT;
        r.SetColor(fade->Value() | 0xFFFFFF00);
        r.DrawOnce(3);
    }
    fade->Step();
    slide->Step();
    scale->Step();
    if (slide->Done()) {
        if (32.0f == slide->Value()) {
            fade->Set(0xFF, 0, 15);
            slide->Set(32.0f, 0.0f, 15);
            scale->Set(1.08f, 0.6f, 15);
            return;
        }
        fade->Set(0, 0xFF, 15);
        slide->Set(0.0f, 32.0f, 15);
        scale->Set(0.6f, 1.08f, 15);
    }
}

clFAllDisp::~clFAllDisp() { ReleaseResource(0xC6F); }

clFAllDisp::clFAllDisp()
    : visible(0), x(0.0f), y(0.0f), fade(new clIntCounter), slide(new clFloatCounter(0.0f)),
      scale(new clFloatCounter(0.0f)) {
    PreloadResource(0xC6F);
    fade->Set(0, 0xFF, 15);
    slide->Set(0.0f, 32.0f, 15);
    scale->Set(0.6f, 1.08f, 15);
}
