/* clRsCardT1, the card print screen @ 0x8024B77C..0x8024BE64: the error
 * panel, the error checks, the destructor and the static initializer of
 * the print message pointers that closes the file. */
#include "CardPrintFlowView.h"
#include "game/TextRenderer_Draw.h"
inline TextManager::~TextManager() {}
extern "C" {
#include "game/types/PrintErrorCaption.h"
#include "game/SpriteHandle.h"
extern PrintErrorCaption g_printErrorCaptions[];
const char *GetTextureByIdAndLang(int, int);
}
/* Shows a control at full size. An ordinary function in front of DrawError:
 * its 1.0 is numbered ahead of DrawError's literals, as in the target;
 * the call is inlined and the linker drops this copy. ASSUMED name. */
void ShowFullSize(ResCtrl &ctrl, float x, float y) { ctrl.Show(x, y, 1.0f); }

void clRsCardT1::DrawError() {
    int error = this->error - 100;
    if (error < 0) error = 0;
    if (error > 6) error = 0;
    ResCtrl ctrl;
    ctrl.mode = 2;
    ctrl.SetSize(640.0f, 480.0f);
    ShowFullSize(ctrl, 320.0f, 240.0f);
    ctrl.SetColor(255);
    SpriteHandle_DrawOnce(&ctrl, 6);
    TextManager text;
    TexMgr_SetAlign(&text, 1);
    text.font = 1;
    text.advance = (-2.0f);
    text.color = ~0U;
    TexMgr_SetPos(&text, 320.0f, 240.0f);
    TexMgr_SetTexture(&text, GetTextureByIdAndLang(153, -1));
    TexMgr_ApplyAlign(&text);
    TextRenderer_Draw(TextRenderer_GetInstance(), &text, 7);
    TexMgr_SetPos(&text, 320.0f, 270.0f);
    TexMgr_SetTexture(&text, GetTextureByIdAndLang(g_printErrorCaptions[error].texture, -1));
    TexMgr_ApplyAlign(&text);
    TextRenderer_Draw(TextRenderer_GetInstance(), &text, 7);
    TexMgr_SetPos(&text, 320.0f, 300.0f);
    TexMgr_SetTexture(&text, "E%d", g_printErrorCaptions[error].code);
    TexMgr_ApplyAlign(&text);
    TextRenderer_Draw(TextRenderer_GetInstance(), &text, 7);
}

static inline void SetError(clRsCardT1 *self, int error) {
    switch (error) {
    case 102: self->error = 102; self->phase = -1; break;
    case 104: self->error = 104; self->phase = -1; break;
    case 105: self->error = 105; self->phase = -1; break;
    case 100:
    case 106:
    case 255: self->error = 106; self->phase = -1; break;
    case 101: self->error = 101; self->phase = -1; break;
    }
}
void clRsCardT1::CheckErrors() {
    if (CardSession_IsFinished() == 1) {
        if (this->phase != -1) SetError(this, Sci2Card_GetPrintErrorCode());
        if (this->phase != -1) SetError(this, CardSession_GetRwError());
        if (this->phase != -1) SetError(this, CardSession_GetEjectError());
        if (this->phase != -1 && card_is_ejected()) this->phase = 8;
    } else if (CardSession_IsRwDone() == 1) {
        SetError(this, CardSession_GetRwError());
    }
    switch (card_rw_get_substate()) {
    case 0:
    case 1:
        if (this->kart->layout != 5) {
            this->kart->Close();
            clFlowKart_SetupTextLayout(this->kart.get(), 5);
        }
        break;
    case 2:
    case 3:
        if (this->kart->layout != 2) {
            this->kart->Close();
            clFlowKart_SetupTextLayout(this->kart.get(), 2);
        }
        break;
    }
}

clRsCardT1::~clRsCardT1() {
    list->KillAll();
}

/* Dynamic initialization of the print message/configuration pointers.
 * The generated __sinit and .ctors entry match the original initializer.
 * Its symbol is local, as expected for compiler-generated initialization.
 * Configuration storage remains externally owned to avoid a reversed data
 * versus text link-order cycle with CardPrintFlowUpdate's switch table.
 */
extern "C" {
extern const char *const g_nameKeysHiraganaPtr, *const g_nameKeysHiraganaDakutenPtr;
extern const char *const g_nameKeysHiraganaHandakutenPtr, *const g_nameKeysKatakanaPtr;
extern const char *const g_nameKeysKatakanaDakutenPtr, *const g_nameKeysKatakanaHandakutenPtr;
extern const char *const g_nameKeysUpperPtr, *const g_nameKeysLowerPtr;
extern const int g_mnFadeFrames;
const char *g_nameKeyLatinPageA, *g_nameKeyLatinPageB;
const char *g_nameKeyLatinPageC, *g_nameKeyLatinPageD;
extern const char *g_nameKeyPages[12];
}
/* g_nameKeyLatinPageA..D: four more page pointers (upper, upper, lower,
 * lower), written here and read nowhere; names are guesses. */
struct CardPrintConfigInit {
    CardPrintConfigInit() {
        g_nameKeyLatinPageA = g_nameKeysUpperPtr;
        g_nameKeyLatinPageB = g_nameKeysUpperPtr;
        g_nameKeyLatinPageC = g_nameKeysLowerPtr;
        g_nameKeyLatinPageD = g_nameKeysLowerPtr;
        g_nameKeyPages[0] = g_nameKeysHiraganaPtr;
        g_nameKeyPages[1] = g_nameKeysHiraganaDakutenPtr;
        g_nameKeyPages[2] = g_nameKeysHiraganaHandakutenPtr;
        g_nameKeyPages[3] = g_nameKeysKatakanaPtr;
        g_nameKeyPages[4] = g_nameKeysKatakanaDakutenPtr;
        g_nameKeyPages[5] = g_nameKeysKatakanaHandakutenPtr;
        g_nameKeyPages[6] = g_nameKeysUpperPtr;
        g_nameKeyPages[7] = g_nameKeysUpperPtr;
        g_nameKeyPages[8] = g_nameKeysUpperPtr;
        g_nameKeyPages[9] = g_nameKeysLowerPtr;
        g_nameKeyPages[10] = g_nameKeysLowerPtr;
        g_nameKeyPages[11] = g_nameKeysLowerPtr;
    }
};
static CardPrintConfigInit printConfigInit;
/* A const with a dynamic initialiser: zero data set by __sinit. */
extern "C" const int g_cardFadeFrames = g_mnFadeFrames;
/* MWCC emits __sinit after the source; retain its startup side effects. */
#pragma force_active on
