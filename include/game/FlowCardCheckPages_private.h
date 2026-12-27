#ifndef GAME_FLOW_CARD_CHECK_PAGES_PRIVATE_H
#define GAME_FLOW_CARD_CHECK_PAGES_PRIVATE_H

#include "game/clFlow.h"

#include "game/sprite/Sprite.h"

#include "game/Rumble.h"
#include "game/types/size_t.h"
/* Private layouts and declarations shared by the scene-update and page TUs. */

extern "C++" {
void *operator new(size_t size);
void operator delete(void *p) throw();
}

#include "game/types/Vec2.h"

#include "game/types/Sprite.h"
#define SPRITE_HANDLE_OUTLINE
#include "game/SpriteAnimHandle_private.h"

#include "game/types/TextManager.h"

#include "game/types/PlayerData.h"

#include "game/types/clInputInterface.h"
typedef clInputInterface InputPlayer;

#include "game/types/InputState.h"

#include "game/types/ResCtrl.h"

#include "game/types/SpritePairOwner.h"

extern "C" {
#include "game/MenuInput.h"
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
/* TextDraw_ReleaseGlyphs.cpp's, which has no header of its own */
void TextDraw_ReleaseLargeGlyphs(TextManager *tm);
void TextDraw_ReleaseNormalGlyphs(TextManager *tm);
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
extern clRankLog *g_rankLog;
}

class clFlowCCBattle;
class clFlowCCGP;
class clFlowCCCharaItem;
class clFlowCCItem;
class clFlowCCDate;

class clFlowCCBattle : public clFlowCCInterface {
public:
    int blink;
    float grid[101];
    SpriteAnimHandle *grp[3];
    TextManager *text[7];

    clFlowCCBattle();
    virtual ~clFlowCCBattle();
    virtual int Update();
    virtual void Draw();
    virtual void Unk14();
    virtual void SlideIn();
    virtual void OnHidden();
};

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
    virtual void Unk14();
    virtual void SlideIn();
    virtual void OnHidden();
};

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
    virtual void Unk14();
    virtual void SlideIn();
    virtual void OnHidden();
};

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
    virtual void Unk14();
    virtual void SlideIn();
    virtual void SlideOut();
    virtual void OnHidden();
};

class clFlowCCDate : public clFlowCCInterface {
public:
    bool datePage;            /* PlayerData::camera while the page is open */
    unsigned char dateMode, leverLatched;
    int flashTimer;
    SpritePairOwner *indicator;
    SpriteAnimHandle *grp[6];
    TextManager *text[12];

    clFlowCCDate();
    virtual ~clFlowCCDate();
    virtual int Update();
    virtual void Draw();
    virtual void Unk14();
    virtual void SlideIn();
    virtual void OnHidden();
};

#include "game/singleton.h"

static inline InputState *input_state() {
    return SINGLETON_INSTANCE(g_pInputState);
}

static inline PlayerData *GetPlayerData() {
    return &g_playerData;
}

#endif
