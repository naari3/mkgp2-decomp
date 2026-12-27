/* clNameDisp and clNoDisp: the race HUD's player-name and card-number
 * panels (0x80245834..0x80246460), both `clCDispInterface`. One TU; in
 * address order clNameDisp Start/Draw/Update/factory/destructor/constructor,
 * then the same six for clNoDisp.
 *
 * GC/2.6 `-inline deferred`: the definitions below are written highest
 * address first (code comes out in the reverse of definition order), which
 * also puts clNameDisp's table into .data before the constructor is
 * generated, so the constructor reaches the table and the two label tables
 * through one section base (r31 + 0x74), as in the target.
 *
 * The counters' and the display base's destructors are inline, so this unit
 * also writes the weak tables of clCounterInterface (0x804EE88C),
 * clFloatCounter (0x804EE8A4) and clCDispInterface (0x804EE8B0, four slots).
 * mwld keeps the copies of HitMessageOverlay.cpp and clCoinDisp.cpp and
 * zero-fills these; only clFloatCounter's base list at 0x804EE898, a local,
 * is left between them. */
#define CLCOUNTERS_INLINE_DTORS
#include "game/RaceDigitGapPrivate.h"
#include "game/GameIds.h"
#include "game/types/PlayerData.h"
#include "game/types/clNameDisp.h"
#include "game/types/HudPosition.h"
#include "game/types/HudSelectionPosition.h"
#include "game/SpriteHandle.h"
#include "game/clGame.h"

extern "C" {
#include "game/TextRenderer_Draw.h"
}

/* Draw shows kanaLabels when isEnglishVersion() returns 0, as it always does
 * on this board (BootDispatcher.cpp). */
static const char *kanaLabels[13] = {
    "マリオ", "ルイージ", "ワリオ", "ピーチ",
    "クッパ", "キノピオ", "ドンキー",
    "ヨッシー", "パックマン",
    "ミズパック", "アカベイ",
    "ワルイージ", "まめっち"
};
static const char *latinLabels[13] = {
    "ＭＡＲＩＯ", "ＬＵＩＧＩ",
    "ＷＡＲＩＯ", "ＰＥＡＣＨ",
    "ＫＩＮＧ", "ＴＯＡＤ", "ＤＫ",
    "ＹＯＳＨＩ", "ＰＡＣ", "Ｍｓ．Ｐ",
    "ＲＥＤ", "ＷＡＬＵ", "ＭＡＭＥ"
};

/* .rodata 0x803EF668..: the character name literals of the two tables
 * above (Shift-JIS; the short ones in .sdata2), then the panel positions. */
extern "C" {
extern const HudPosition g_nameDispPlatePos[2] = {
    { 20.0f, 303.6f },
    { 20.0f, 339.0f }
};
extern const HudSelectionPosition g_nameDispTextPos[4] = {
    { 64.399994f, 303.6f },
    { 64.399994f, 339.0f },
    { 48.0f, 303.6f },
    { 48.0f, 339.0f }
};
}

clNoDisp::clNoDisp(int layer_)
    : layer(layer_), sprite(0), state(STATE_WAIT), index(1), slide(new clFloatCounter(0.0f)),
      scale(new clFloatCounter(0.0f)) {
    PreloadResource(0xC29);
    slide->Set(220.0f, 0.0f, 7);
    scale->Set(1.0f, 1.0f, 1);
    int resource = 0xC29;
    int idx = GetDisplayBufferIndex();
    if (idx >= 0 && idx <= 3) {
        resource = idx + 0xC29;
    } else {
        state = STATE_HIDDEN;
    }
    if (CardRwAvailable_Get() && !CardRwOff_Get() && Sci2Card_IsCardInReader()) {
        index = 0;
    }
    ResCtrl ctrl;
    ctrl.resId = resource;
    sprite = ctrl.CreateHandle(layer);
    SpriteHandle_SetActiveFlag(sprite, 0);
    SpriteHandle_RecomputeCull(sprite);
    if (g_gameMode != GAMEMODE_VS) {
        state = STATE_HIDDEN;
    }
}

clNoDisp::~clNoDisp() {
    ReleaseResource(0xc29);
    SpriteHandle_Destroy(sprite);
}

extern "C" clNoDisp *clNoDisp_Create(int layer) { return new clNoDisp(layer); }

void clNoDisp::Update() {
    switch (state) {
    case STATE_WAIT:
        if (g_countdownPhase <= 3) {
            state = STATE_SLIDE_IN;
            SpriteHandle_SetActiveFlag(sprite, 1);
        }
        return;
    case STATE_SLIDE_IN:
        slide->Step();
        if (slide->Done()) {
            state = STATE_READY;
            slide->Set(0.0f, 0.0f, 1);
        }
        break;
    case STATE_READY:
        if (g_countdownPhase <= 2) {
            scale->Set(1.0f, 1.2f, 4);
            state = STATE_POP;
        }
        break;
    case STATE_POP:
        if (scale->Done() && scale->Value() == 1.0f) {
            state = STATE_SHOWN;
        }
        break;
    case STATE_SHOWN:
        break;
    case STATE_SLIDE_OUT:
        slide->Step();
        if (slide->Done()) {
            state = STATE_HIDDEN;
            SpriteHandle_SetActiveFlag(sprite, 0);
            SpriteHandle_RecomputeCull(sprite);
            return;
        }
        break;
    case STATE_HIDDEN:
        return;
    default:
        return;
    }
    if (hideTimer > 0 && --hideTimer <= 0) {
        hideTimer = 0;
        state = STATE_SLIDE_OUT;
        slide->Set(0.0f, 220.0f, 7);
    }
    float offset = g_nameDispPlatePos[index].x - slide->Value();
    SpriteHandle_SetScale(sprite, scale->Value(), scale->Value());
    SpriteHandle_SetPos(sprite, offset, g_nameDispPlatePos[index].y);
    SpriteHandle_SetActiveFlag(sprite, 1);
    SpriteHandle_RecomputeCull(sprite);
    scale->Step();
    if (scale->Done()) {
        float value = scale->Value();
        if (1.2f == value) {
            scale->Set(1.2f, 1.0f, 4);
        } else if (1.0f == value) {
            scale->Set(1.0f, 1.0f, 1);
        }
    }
}

void clNoDisp::Draw() {}

void clNoDisp::Start(int delay) {
    if (state < STATE_SLIDE_OUT) {
        hideTimer = delay + 1;
    }
}

clNameDisp::clNameDisp(int layer_)
    : layer(layer_), state(STATE_WAIT), index(1), slide(new clFloatCounter(0.0f)), fade(new clFloatCounter(0.0f)) {
    text = new TextManager;
    context = TextRenderer_GetInstance();
    slide->Set(220.0f, 0.0f, 7);
    fade->Set(1.0f, 1.0f, 1);
    if (Sci2Card_IsCardInReader() == 1) {
        text->SetTextureW(g_playerData.name);
    } else {
        int character = g_characterId;
        const char *s = isEnglishVersion() == 0 ? kanaLabels[character] : latinLabels[character];
        text->SetTexture(s);
    }
    if (CardRwAvailable_Get() && !CardRwOff_Get() && Sci2Card_IsCardInReader()) {
        index = 0;
    }
    if (g_gameMode == GAMEMODE_VS) {
        index += 2;
        text->SetAlign(0);
    } else {
        text->SetAlign(1);
    }
    text->font = 0;
    text->SetScale(1.0f, 1.0f);
    text->ApplyAlign();
    TexMgr_Apply(text);
}

clNameDisp::~clNameDisp() {
    if (text) {
        MemoryManager_TimedFree(text);
    }
    CardName_ReleaseTexture();
    context = 0;
}

extern "C" clNameDisp *clNameDisp_Create(int layer) { return new clNameDisp(layer); }

void clNameDisp::Update() {
    switch (state) {
    case STATE_WAIT:
        if (g_countdownPhase <= 3) {
            state = STATE_SLIDE_IN;
        }
        return;
    case STATE_SLIDE_IN:
        slide->Step();
        if (slide->Done()) {
            state = STATE_READY;
            slide->Set(0.0f, 0.0f, 1);
        }
        break;
    case STATE_READY:
        if (g_countdownPhase <= 2) {
            fade->Set(1.0f, 1.2f, 4);
            state = STATE_POP;
        }
        break;
    case STATE_POP:
        if (fade->Done() && fade->Value() == 1.0f) {
            state = STATE_SHOWN;
        }
        break;
    case STATE_SLIDE_OUT:
        slide->Step();
        if (slide->Done()) {
            state = STATE_HIDDEN;
            return;
        }
        break;
    case STATE_HIDDEN:
        return;
    default:
        return;
    case STATE_SHOWN:
        break;
    }
    if (hideTimer > 0) {
        if (--hideTimer <= 0) {
            hideTimer = 0;
            state = STATE_SLIDE_OUT;
            slide->Set(0.0f, 220.0f, 7);
        }
    }
    float value = slide->Value();
    text->SetPos(g_nameDispTextPos[index].x - value, g_nameDispTextPos[index].y);
    float alpha = fade->Value();
    text->SetScale(alpha, alpha);
    TextRenderer_Draw(context, text, layer);
    fade->Step();
    if (fade->Done()) {
        float v = fade->Value();
        if (1.2f == v) {
            fade->Set(1.2f, 1.0f, 4);
        } else if (1.0f == v) {
            fade->Set(1.0f, 1.0f, 1);
        }
    }
}

void clNameDisp::Draw() {}

void clNameDisp::Start(int delay) {
    if (state < STATE_SLIDE_OUT) {
        hideTimer = delay + 1;
    }
}
