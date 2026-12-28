#ifndef GAME_TYPES_MENUMODE_H
#define GAME_TYPES_MENUMODE_H

/* The EzTop / flow menu mode objects (clFlow, clEzTop, clResult). The
 * includer declares operator new / delete. */
#include "game/types/clSceneInterface.h"
struct MenuModeBase : clSceneInterface {
    virtual void _key();
    int cup, course, variant, round, startAnim, timer, itemCount, randomItem;
    int role, itemChoiceMode, items[3], character, kart, mode, roundIndex, cc, timerOn;
    int jumpMode;
    int selection;
    MenuModeBase();
    ~MenuModeBase();
};
struct MenuWidget {
    char pad[0x3c]; float x, y;
    MenuWidget(int);
    void SetPosition(float a, float b) { x=a; y=b; }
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
#include "game/CreditHud.h"
struct MenuMode : GameModeBase {
    MenuMode();
    MenuModeBase *scene;
    int cup, course, variant, round, startAnim, timer, itemCount, randomItem;
    int role, itemChoiceMode, character, kart, menuId, mode, roundIndex, timerOn, selection;
    CreditHud *display;
};

#endif /* GAME_TYPES_MENUMODE_H */
