/* clRsCardT1, the card print screen @ 0x8024B77C..0x8024BE64: the error
 * panel, the error checks, the destructor and the static initializer of
 * the print message pointers that closes the file. */
#include "CardPrintFlowView.h"
#include "game/FlowPanelMsg.h"
#include "game/TextRenderer_Draw.h"
#include "game/CardRwResult.h"
inline TextManager::~TextManager() {}
extern "C" {
#include "game/CardSetupFlowDraw.h"
#include "game/SpriteHandle.h"
#include "game/GetTextureByIdAndLang.h"
}
/* Shows a control at full size. An ordinary function in front of DrawError:
 * its 1.0 is numbered ahead of DrawError's literals, as in the target;
 * the call is inlined and the linker drops this copy. ASSUMED name. */
void ShowFullSize(ResCtrl &ctrl, float x, float y) { ctrl.Show(x, y, 1.0f); }

void clRsCardT1::DrawError() {
    int error = this->error - 100;
    if (error < 0) {
        error = 0;
    }
    if (error > 6) {
        error = 0;
    }
    ResCtrl ctrl;
    ctrl.mode = 2;
    ctrl.SetSize(640.0f, 480.0f);
    ShowFullSize(ctrl, 320.0f, 240.0f);
    ctrl.SetColor(255);
    SpriteHandle_DrawOnce(&ctrl, 6);
    TextManager text;
    text.SetAlign(1);
    text.font = 1;
    text.advance = -2.0f;
    text.color = ~0U;
    text.SetPos(320.0f, 240.0f);
    text.SetTexture(GetTextureByIdAndLang(153, -1));
    text.ApplyAlign();
    TextRenderer_Draw(TextRenderer_GetInstance(), &text, 7);
    text.SetPos(320.0f, 270.0f);
    text.SetTexture(GetTextureByIdAndLang(g_printErrorCaptions[error].texture, -1));
    text.ApplyAlign();
    TextRenderer_Draw(TextRenderer_GetInstance(), &text, 7);
    text.SetPos(320.0f, 300.0f);
    text.SetTexture("E%d", g_printErrorCaptions[error].code);
    text.ApplyAlign();
    TextRenderer_Draw(TextRenderer_GetInstance(), &text, 7);
}

static inline void SetError(clRsCardT1 *self, int error) {
    switch (error) {
    case CARDRW_ERR_WRITE:
        self->error = CARDRW_ERR_WRITE;
        self->phase = clRsCardT1::PHASE_ERROR;
        break;
    case CARDRW_ERR_JAM:
        self->error = CARDRW_ERR_JAM;
        self->phase = clRsCardT1::PHASE_ERROR;
        break;
    case CARDRW_ERR_PRINTER:
        self->error = CARDRW_ERR_PRINTER;
        self->phase = clRsCardT1::PHASE_ERROR;
        break;
    case CARDRW_ERR_EJECT_JAM:
    case CARDRW_ERR_SYSTEM:
    case 255:
        self->error = CARDRW_ERR_SYSTEM;
        self->phase = clRsCardT1::PHASE_ERROR;
        break;
    case CARDRW_ERR_LINK:
        self->error = CARDRW_ERR_LINK;
        self->phase = clRsCardT1::PHASE_ERROR;
        break;
    }
}
void clRsCardT1::CheckErrors() {
    if (CardSession_IsFinished() == 1) {
        if (phase != PHASE_ERROR) {
            SetError(this, Sci2Card_GetPrintErrorCode());
        }
        if (phase != PHASE_ERROR) {
            SetError(this, CardSession_GetRwError());
        }
        if (phase != PHASE_ERROR) {
            SetError(this, CardSession_GetEjectError());
        }
        if (phase != PHASE_ERROR && card_is_ejected()) {
            phase = PHASE_WAIT_EJECT;
        }
    } else if (CardSession_IsRwDone() == 1) {
        SetError(this, CardSession_GetRwError());
    }
    switch (card_rw_get_substate()) {
    case CARDCMD_WRITE:
    case CARDCMD_PRINT:
        if (kart->layout != FLOWMSG_SAVING) {
            kart->Close();
            clFlowKart_SetupTextLayout(kart.get(), FLOWMSG_SAVING);
        }
        break;
    case CARDCMD_EJECT_START:
    case CARDCMD_EJECT:
        if (kart->layout != FLOWMSG_TAKE_CARD) {
            kart->Close();
            clFlowKart_SetupTextLayout(kart.get(), FLOWMSG_TAKE_CARD);
        }
        break;
    }
}

clRsCardT1::~clRsCardT1() { list->KillAll(); }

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
#include "game/clMnSetting.h"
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
