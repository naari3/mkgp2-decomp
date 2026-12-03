#ifndef GAME_TYPES_CLEZMENU_H
#define GAME_TYPES_CLEZMENU_H
#include "game/types/pmf.h"
#include "game/FlowScene.h"
#include "game/TestMenuPage.h"

struct EzMenuRect { float x, y, w, h; };
/* The 0x94-byte sprite draw record (SpriteParams_SetColor; trivial
 * destructor dtor_80122120, as in HomingMarker.cpp). */
struct EffectSlot {
    char opaque[0x94];
    ~EffectSlot();
};
#include "game/types/clSceneInterface.h"
struct clEzMenu : clSceneInterface {
    virtual ~clEzMenu();
    virtual void Destroy();
    virtual void Update();
    virtual void Draw();
    /* Three additional null vtable slots in the target; original names unknown. */
    virtual void Slot18() = 0;
    virtual void Slot1C() = 0;
    virtual void Slot20() = 0;
    void *context;
    EffectSlot *sprites;
    VHolder<clIntCounter> fade;
    int pad_14;
    int selection;
    int option;
    int level;
    int state;
    void TickTitleFadeIn();
    void TickTitleWait();
    void TickTitleToSelect();
    void TickSelectToTitle();
    void TickSelectFadeIn();
    void TickSelect();
    void TickSelectToOption();
    void TickOptionToSelect();
    void TickOption();
    void TickOptionToLevel();
    void TickLevelToOption();
    void TickLevel();
    void TickLevelFadeOut();
    void TickFinish();
    void DrawTitle();
    void DrawTitleAndSelect();
    void DrawSelect();
    void DrawSelectAndOption();
    void DrawOption();
    void DrawOptionAndLevel();
    void DrawLevel();
    void DrawNone();
};

/* Defined in this header (not the .cpp), as the original: with -sym on
 * it goes to this header's .text section, after the .cpp's functions,
 * while being generated first. */
void clEzMenu::Destroy() { delete this; }
PMF_TYPE(clEzMenuMethod, clEzMenu, void, ());
typedef clEzMenuMethod MenuMethod801F;
extern "C" {
extern const float lbl_806DA550, lbl_806DA554, lbl_806DA558;
extern const float lbl_806DA55C, lbl_806DA560, lbl_806DA564;
extern const float lbl_806DA568, lbl_806DA56C;
extern char lbl_804E4C28[];
extern char lbl_804E4D30[];
extern clEzMenuMethod lbl_804E5050[], lbl_804E51A0[];
void clCGameDemoWC_StubBlr_800adda0(clEzMenu *);
void clCGameDemoWC_StubBlr_800adda4();
void clCGameDemoWC_StubBlr_800adda8(int);
int TweenI_GetValue(clIntCounter *);
void TweenI_Set(clIntCounter *, int, int, int);
void SpriteParams_SetColor(EffectSlot *, unsigned int);
void G2DSprite_DrawAtZ(void *, EffectSlot *, float);
void SpriteTex_SetRect(EffectSlot *, void *, int, int);
void TextureSprite_SetRect(EffectSlot *, void *, int, int);
void ScrollState_SetPos(EffectSlot *, void *, float);
void ScrollState_SetPosHalfVel(EffectSlot *, void *, float);
void SpriteParams_SetScale(EffectSlot *, float, float);
void TPLHolder_dtor(void *, int);
void *StrPcb_GetInstance();
void StrPcb_RunAndWaitIdle(void *);
void StrPcb_ResetCommands_Neutral(void *, int);
void GX_EndDraw(int);
void GX_BeginDraw();
}
#endif
