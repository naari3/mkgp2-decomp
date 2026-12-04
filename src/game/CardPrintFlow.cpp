/* clRsCardT1, the card print screen @ 0x8024B77C..0x8024BE64: the error
 * panel, the error checks, the destructor and the static initializer of
 * the print message pointers that closes the file. */
#include "CardPrintFlowView.h"
inline TextManager::~TextManager() {}
extern "C" {
extern const float lbl_806DBFA0, lbl_806DBFA4, lbl_806DBFA8, lbl_806DBFAC;
extern const float lbl_806DBFB0, lbl_806DBFB4, lbl_806DBFB8, lbl_806DBFBC;
extern const char lbl_806DBFC0[4];
#include "game/types/PrintErrorCaption.h"
extern PrintErrorCaption g_printErrorCaptions[];
void SpriteHandle_DrawOnce(ResCtrl *, int);
const char *GetTextureByIdAndLang(int, int);
void *TextRenderer_GetInstance();
void TextRenderer_Draw(void *, TextManager *, int);
}
void clRsCardT1::DrawError() {
    int error = this->error - 100;
    if (error < 0) error = 0;
    if (error > 6) error = 0;
    ResCtrl ctrl;
    ctrl.mode = 2;
    ctrl.SetSize(lbl_806DBFA4, lbl_806DBFA8);
    ctrl.Show(lbl_806DBFAC, lbl_806DBFB0, lbl_806DBFA0);
    ctrl.SetColor(255);
    SpriteHandle_DrawOnce(&ctrl, 6);
    TextManager text;
    TexMgr_SetAlign(&text, 1);
    text.font = 1;
    text.advance = lbl_806DBFB4;
    text.color = ~0U;
    TexMgr_SetPos(&text, lbl_806DBFAC, lbl_806DBFB0);
    TexMgr_SetTexture(&text, GetTextureByIdAndLang(153, -1));
    TexMgr_ApplyAlign(&text);
    TextRenderer_Draw(TextRenderer_GetInstance(), &text, 7);
    TexMgr_SetPos(&text, lbl_806DBFAC, lbl_806DBFB8);
    TexMgr_SetTexture(&text, GetTextureByIdAndLang(g_printErrorCaptions[error].texture, -1));
    TexMgr_ApplyAlign(&text);
    TextRenderer_Draw(TextRenderer_GetInstance(), &text, 7);
    TexMgr_SetPos(&text, lbl_806DBFAC, lbl_806DBFBC);
    TexMgr_SetTexture(&text, lbl_806DBFC0, g_printErrorCaptions[error].code);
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
        if (this->kart.p->layout != 5) {
            FlowPanel_Close(this->kart.p);
            clFlowKart_SetupTextLayout(this->kart.p, 5);
        }
        break;
    case 2:
    case 3:
        if (this->kart.p->layout != 2) {
            FlowPanel_Close(this->kart.p);
            clFlowKart_SetupTextLayout(this->kart.p, 2);
        }
        break;
    }
}

clRsCardT1::~clRsCardT1() {
    MnTaskManager_KillAll(list.p);
}

/* Dynamic initialization of the print message/configuration pointers.
 * The generated __sinit and .ctors entry match the original initializer.
 * Its symbol is local, as expected for compiler-generated initialization.
 * Configuration storage remains externally owned to avoid a reversed data
 * versus text link-order cycle with CardPrintFlowUpdate's switch table.
 */
extern "C" {
extern const char *const lbl_806DBF80, *const lbl_806DBF84;
extern const char *const lbl_806DBF88, *const lbl_806DBF8C;
extern const char *const lbl_806DBF90, *const lbl_806DBF94;
extern const char *const lbl_806DBF98, *const lbl_806DBF9C;
extern const int lbl_806DA848;
extern const char *CardPrintConfig_bss_806D1AA0, *CardPrintConfig_bss_806D1AA4;
extern const char *CardPrintConfig_bss_806D1AA8, *CardPrintConfig_bss_806D1AAC;
extern const char *CardPrintConfig_data_804EED20[12];
}
struct CardPrintConfigInit {
    CardPrintConfigInit() {
        CardPrintConfig_bss_806D1AA0 = lbl_806DBF98;
        CardPrintConfig_bss_806D1AA4 = lbl_806DBF98;
        CardPrintConfig_bss_806D1AA8 = lbl_806DBF9C;
        CardPrintConfig_bss_806D1AAC = lbl_806DBF9C;
        CardPrintConfig_data_804EED20[0] = lbl_806DBF80;
        CardPrintConfig_data_804EED20[1] = lbl_806DBF84;
        CardPrintConfig_data_804EED20[2] = lbl_806DBF88;
        CardPrintConfig_data_804EED20[3] = lbl_806DBF8C;
        CardPrintConfig_data_804EED20[4] = lbl_806DBF90;
        CardPrintConfig_data_804EED20[5] = lbl_806DBF94;
        CardPrintConfig_data_804EED20[6] = lbl_806DBF98;
        CardPrintConfig_data_804EED20[7] = lbl_806DBF98;
        CardPrintConfig_data_804EED20[8] = lbl_806DBF98;
        CardPrintConfig_data_804EED20[9] = lbl_806DBF9C;
        CardPrintConfig_data_804EED20[10] = lbl_806DBF9C;
        CardPrintConfig_data_804EED20[11] = lbl_806DBF9C;
        /* g_cardFadeFrames is const for its readers (a dynamic const set
         * here once). */
        *(int *)&g_cardFadeFrames = lbl_806DA848;
    }
};
static CardPrintConfigInit printConfigInit;
/* MWCC emits __sinit after the source; retain its startup side effects. */
#pragma force_active on
