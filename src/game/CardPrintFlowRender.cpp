#include "CardPrintFlowView.h"
inline TextManager::~TextManager() {}
extern "C" {
extern const float lbl_806DBFA0, lbl_806DBFA4, lbl_806DBFA8, lbl_806DBFAC;
extern const float lbl_806DBFB0, lbl_806DBFB4, lbl_806DBFB8, lbl_806DBFBC;
extern const char lbl_806DBFC0[4];
#include "game/types/PrintErrorCaption.h"
extern PrintErrorCaption CardPrintFlowRender_rodata_803EFD6C[];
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
    text.visible = 1;
    text.scale = lbl_806DBFB4;
    text.color = ~0U;
    TexMgr_SetPos(&text, lbl_806DBFAC, lbl_806DBFB0);
    TexMgr_SetTexture(&text, GetTextureByIdAndLang(153, -1));
    TexMgr_ApplyAlign(&text);
    TextRenderer_Draw(TextRenderer_GetInstance(), &text, 7);
    TexMgr_SetPos(&text, lbl_806DBFAC, lbl_806DBFB8);
    TexMgr_SetTexture(&text, GetTextureByIdAndLang(CardPrintFlowRender_rodata_803EFD6C[error].texture, -1));
    TexMgr_ApplyAlign(&text);
    TextRenderer_Draw(TextRenderer_GetInstance(), &text, 7);
    TexMgr_SetPos(&text, lbl_806DBFAC, lbl_806DBFBC);
    TexMgr_SetTexture(&text, lbl_806DBFC0, CardPrintFlowRender_rodata_803EFD6C[error].code);
    TexMgr_ApplyAlign(&text);
    TextRenderer_Draw(TextRenderer_GetInstance(), &text, 7);
}
