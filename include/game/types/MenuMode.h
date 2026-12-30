#ifndef GAME_TYPES_MENUMODE_H
#define GAME_TYPES_MENUMODE_H

#include "game/types/clSceneInterface.h"
#include "game/CreditHud.h"

/* The EzTop / flow menu mode objects (clFlow, clEzTop, clResult). The
 * includer declares operator new / delete. */
struct MenuModeBase : clSceneInterface {
    virtual void _key();
    /* startAnim goes to g_lakituStartAnimDone, which nothing reads (the
     * option does nothing); autoAccelerate only applies with role 0. */
    int cup, longRound, variant, reverse, startAnim, timer, enemyMax, autoAccelerate;
    int role, itemChoiceMode, items[3], character, kart, mode, roundIndex, cc, timerOn;
    int jumpMode;
    int selection;
    MenuModeBase();
    ~MenuModeBase();
};
struct MenuWidget {
    char pad[0x3c]; float x, y;
    MenuWidget(int);
    void SetPosition(float px, float py) { x=px; y=py; }
};
struct MenuScene : MenuModeBase {
    virtual void _key();
    ~MenuScene();
    int state, state2;
    MenuWidget *widgets[3];
    MenuScene();
};
struct GameModeBase {
    void *vt;
    GameModeBase();
    ~GameModeBase();
};
struct MenuMode : GameModeBase {
    MenuMode();
    MenuModeBase *scene;
    int cup, longRound, variant, reverse, startAnim, timer, enemyMax, autoAccelerate;
    int role, itemChoiceMode, character, kart, menuId, mode, roundIndex, timerOn, selection;
    CreditHud *display;
};

#endif /* GAME_TYPES_MENUMODE_H */
