#ifndef GAME_FLOW_CARD_CHECK_PAGES_PRIVATE_H
#define GAME_FLOW_CARD_CHECK_PAGES_PRIVATE_H

#include "game/clFlow.h"

#include "game/sprite/Sprite.h"

#include "game/Rumble.h"
#include "game/types/size_t.h"
/* FlowCardCheck.cpp's declarations: the card check pages and what they call
 * (once shared by the scene-update and page units, now one file). */

extern "C++" {
#include "game/types/operator_new.h"
}

#include "game/types/Vec2.h"

#include "game/types/Sprite.h"
#include "game/SpriteAnimHandle_private.h"

#include "game/types/TextManager.h"

#include "game/types/PlayerData.h"

#include "game/types/clInputInterface.h"
typedef clInputInterface InputPlayer;

#include "game/types/clMenuInput.h"

#include "game/types/ResCtrl.h"

#include "game/types/SpritePairOwner.h"

extern "C" {
#include "game/types/clMenuInput.h"
struct InputManager;
struct InputManager *GetInputManager(void);
#include "game/InputMgr.h"
#include "game/ItemTables.h"
#include "game/UISeHelpers.h"
#include "game/PlayerData.h"
#include "game/SpriteHandle.h"
#include "game/TextRenderer_Draw.h"
#include "game/GetLangText.h"
#include "game/PlayerData_AllCupsCleared3rd.h"
#include "game/SpriteGroupCreate.h"
void SetSyncTarget(int target); /* clGame.cpp's */
#include "game/BootDispatcher.h"
extern unsigned char g_allCupsComplete[4];
}

#include "game/FlowCardCheckInterface.h"

inline clFlowCCInterface::~clFlowCCInterface() {}

struct SpritePairOwner;
#include "game/types/clFlowProcess.h"

#include "game/types/clFlowCardCheck.h"


extern "C" const Vec2 g_cardCheckTitlePos;
extern "C" {

class clRankLog;
#include "game/types/teSingleton.h"
class clRankLog;
}

class clFlowCCBattle;
class clFlowCCGP;
class clFlowCCCharaItem;
class clFlowCCItem;
class clFlowCCDate;

/* The versus page: wins and the number of races. */
class clFlowCCBattle : public clFlowCCInterface {
public:
    int blink;        /* the shine's clock: 0-15 lit, then 120 frames dark */
    float grid[101];  /* the anim time of each win mark (20 x 5); [100] feeds the shine in */
    SpriteAnimHandle *grp[3];
    TextManager *text[7];

    clFlowCCBattle();
    virtual ~clFlowCCBattle();
    virtual int Update();
    virtual void Draw();
    virtual void Unused14();
    virtual void SlideIn();
    virtual void OnHidden();
};

/* The Grand Prix page: the rank of each cup in class cc. */
class clFlowCCGP : public clFlowCCInterface {
public:
    int cc;
    unsigned char first;
    SpriteAnimHandle *grp[9];
    TextManager *text[4];
    int handles[2];

    clFlowCCGP(int cc);
    virtual ~clFlowCCGP();
    virtual int Update();
    virtual void Draw();
    virtual void Unused14();
    virtual void SlideIn();
    virtual void OnHidden();
};

/* A character item page: which character group's items are unlocked. */
class clFlowCCCharaItem : public clFlowCCInterface {
public:
    int which, unlockedCount, cursorGroup, cursorSlot;
    float slots[2][5];
    unsigned char first;
    SpriteAnimHandle *grp[11];
    TextManager *text[8];
    int resId, paramId;

    void Select(int delta);
    clFlowCCCharaItem(int which);
    virtual ~clFlowCCCharaItem();
    virtual int Update();
    virtual void Draw();
    virtual void Unused14();
    virtual void SlideIn();
    virtual void OnHidden();
};

/* The item page: the grid of the 60 items, owned ones selectable. */
class clFlowCCItem : public clFlowCCInterface {
public:
    int cursorColumn, cursorRow;
    int resId, paramId;
    unsigned char first;
    SpritePairOwner *indicator;
    SpriteAnimHandle *grp[7];
    TextManager *text[8];
    int handle;
    int handles[60];
    ResCtrl cards[60];

    void PositionSelection();
    void Select(int delta);
    clFlowCCItem();
    virtual ~clFlowCCItem();
    virtual int Update();
    virtual void Draw();
    virtual void Unused14();
    virtual void SlideIn();
    virtual void SlideOut();
    virtual void OnHidden();
};

/* The basic data page: name, plays left and coins. */
class clFlowCCDate : public clFlowCCInterface {
public:
    bool camera;              /* PlayerData::camera while the page is open; the brake flips it */
    unsigned char live;       /* PlayerData::live, set by steering */
    unsigned char brakeLatched;
    int flashTimer;           /* "setting changed" (text 11) shows for 120 frames after a live change */
    SpritePairOwner *indicator;
    SpriteAnimHandle *grp[6];
    TextManager *text[12];

    clFlowCCDate();
    virtual ~clFlowCCDate();
    virtual int Update();
    virtual void Draw();
    virtual void Unused14();
    virtual void SlideIn();
    virtual void OnHidden();
};

#include "game/singleton.h"

static inline clMenuInput *input_state() {
    return teSingleton<clMenuInput>::GetInstance();
}

#endif
