#ifndef GAME_TYPES_CLEZMENU_H
#define GAME_TYPES_CLEZMENU_H
#include "game/types/pmf.h"
#include "game/StrPcbDevice.h"
#include "game/FlowScene.h"
#include "game/TestMenuPage.h"

#include "game/types/G2DSprite.h"
#include "game/types/TPLHolder.h"
#include "game/types/clSceneInterface.h"
struct clEzMenu : clSceneInterface {
    /* state: the index of the Tick* / Draw* pair Update and Draw call
     * (liveA / liveB in clEzMenu.cpp), named after the Tick */
    enum State {
        STATE_TITLE_FADE_IN = 0,
        STATE_TITLE_WAIT = 1,
        STATE_TITLE_TO_SELECT = 2,
        STATE_SELECT_TO_TITLE = 3,
        STATE_SELECT_FADE_IN = 4,
        STATE_SELECT = 5,
        STATE_SELECT_TO_OPTION = 6,
        STATE_OPTION_TO_SELECT = 7,
        STATE_OPTION = 8,
        STATE_OPTION_TO_LEVEL = 9,
        STATE_LEVEL_TO_OPTION = 10,
        STATE_LEVEL = 11,
        STATE_LEVEL_FADE_OUT = 12,
        STATE_FINISH = 13,
        STATE_COUNT = 14
    };
    clEzMenu(); /* dropped by the linker, see clEzMenu.cpp */
    virtual ~clEzMenu();
    virtual void Destroy();
    virtual void Update();
    virtual void Draw();
    /* Three additional null vtable slots in the target; original names unknown. */
    virtual void Slot18() = 0;
    virtual void Slot1C() = 0;
    virtual void Slot20() = 0;
    TPLHolder *context;
    G2DSprite *sprites;
    std::auto_ptr<clIntCounter> fade;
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
extern char clEzMenu_data_804E4C28[];
extern char clEzMenu_data_804E4D30[];
extern clEzMenuMethod clEzMenu_data_804E5050[], clEzMenu_data_804E51A0[];
void DebugHook_EzMenuDone(clEzMenu *);
void DebugHook_Flush();
void DebugHook_SetPhase(int);
void TPLHolder_dtor(void *, int);
#include "game/G2DLoad.h"
void GX_BeginDraw();
}
#endif
