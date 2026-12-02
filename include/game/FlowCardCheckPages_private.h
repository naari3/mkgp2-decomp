#ifndef GAME_FLOW_CARD_CHECK_PAGES_PRIVATE_H
#define GAME_FLOW_CARD_CHECK_PAGES_PRIVATE_H
#include "game/types/size_t.h"
/* Private layouts and declarations shared by the scene-update and page TUs. */

void *operator new(size_t size);
void operator delete(void *p) throw();

#include "game/types/Vec2.h"

struct Sprite {
    int id;
    int prio;
    int i8;
    float x, y;
    float sx, sy;
};

struct TextMgr {
    float x, y;
    char pad08[0x10];
    int visible;
    int pad_01C;
    unsigned int color;
    char pad24[0x22C - 0x24];
    float scale;
    TextMgr();
    ~TextMgr() {}
};

#include "game/types/PlayerData.h"

struct InputPlayer {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual float Stick();
    virtual float v5();
    virtual void v6();
    virtual void v7();
    virtual unsigned int Held(int mask);
};

#include "game/types/InputState.h"

struct ResCtrl {
    int resId;
    int pad_004, mode, pad_00C;
    unsigned char flag, pad11[3];
    float x, y, z, width, height, pad_028, scaleX, scaleY;
    unsigned int colors[4];
    bool flipX;
    bool flipY;
    char pad46[2];
    int tail[4];
    ResCtrl();
    ~ResCtrl() {}
    void Show(float px, float py, float pz) {
        flag = 1;
        x = px;
        y = py;
        z = pz;
    }
};

class clIndicator {
public:
    char pad[0x20];
    clIndicator(int a, int b, int c, int d, int e);
    ~clIndicator();
};

extern "C" {
extern PlayerData g_playerData;
extern InputState *g_pInputState;
void *GetInputManager(void);
InputPlayer *InputMgr_GetPlayer(void *mgr, int idx);
int ItemUnlock_Get(int group, int slot);
void SpriteAnim_SetFlag(Sprite *s, int flag);
const char *Item_GetLocalizedName(int item);
const char *Item_GetLocalizedVariantText(int item, int kind);
void SetRumbleOutput(int a, int b);
void SetRumbleMode(int a, int b, int c);
void UiSE_SelectChange(void);
void UiSE_Decide2(void);
void UiSE_CursorMove(void);
void FlowTimer_Set(float b);
void FlowTimer_UpdateDigits(void);
void SpritePairOwner_Draw(clIndicator *ind);
void SpritePairOwner_Tick(clIndicator *ind);
void SpritePairOwner_SetFrontPos(clIndicator *ind, float x, float y);
void SpritePairOwner_SetBackPos(clIndicator *ind, float x, float y);
void SpritePairOwner_SetFrontHandlePos(clIndicator *ind, float x, float y);
void SpritePairOwner_SetBackHandlePos(clIndicator *ind, float x, float y);
int PlayerData_ResolveUnlockedIdByIndex(PlayerData *pd, int idx);
int Item_GetDescriptorField0(int item, int a);
int Item_GetDescriptorFieldC(int item);
void ReleaseResource(int id);
void PreloadResource(int id);
void SetSyncTarget(int target);
void InitBGM(void);
void SetupBgSprites(int on);
void FlowGuide_Open(int id);
void FlowGuide_SetText(int id);
void InitRumbleController(int on);
void SpriteAnim_Draw(Sprite *s);
void Sprite_SetAnimTime(Sprite *s, float t);
int Sprite_AdvanceAnim(Sprite *s, float dt);
void *TextRenderer_GetInstance(void);
void TextRenderer_Draw(void *list, TextMgr *tm, int prio);
void TexMgr_SetPos(TextMgr *tm, float x, float y);
void TextDraw_ReleaseLargeGlyphs(TextMgr *tm);
void TextDraw_ReleaseNormalGlyphs(TextMgr *tm);
void TexMgr_ApplyAlign(TextMgr *tm);
void TexMgr_SetTexture(TextMgr *tm, const char *fmt, ...);
const char *GetTextureByIdAndLang(int id, int lang);
int isJapanese(void);
extern unsigned char lbl_806D12E4[4];
unsigned char PlayerData_AllCupsCleared3rd(PlayerData *pd, int cc);
int PlayerData_GetCupRank(PlayerData *pd, int cc, int cup);
void SpriteHandle_DrawOnce(ResCtrl *ctrl, int layer);
int SpriteHandle_CreateDefault(ResCtrl *ctrl, int layer);
void SpriteHandle_Destroy(int h);
void SpriteHandle_SetActiveFlag(int h, int flag);
void SpritePairOwner_SetFrontHandleActive(clIndicator *ind, int on);
void SpritePairOwner_SetBackHandleActive(clIndicator *ind, int on);
void SpriteHandle_DrawAllLayersThunk2(void);
void SprSlot_ClearAll(void);
void SpriteHandle_RecomputeCull(int h);
void SpriteHandle_SetPos(int h, float x, float y);
void SpriteGroup_CreateOrInit(Sprite ***slot, const int *ids, int flag, float x, float y);
void SpriteAnimHandle_Destroy(Sprite **h, int flag);
void SpriteAnimParamBlock_SetAnimParamCached(Sprite **h, int oldParam, int newParam);
}


#include "game/FlowCardCheckUnlock_private.h"



extern "C" const Vec2 lbl_806DB780;
extern "C" const float lbl_806DB7A0;
extern "C" const float lbl_806DB7AC;
extern "C" const char lbl_806DB7F8[4];
extern "C" const char lbl_806DB818[5];
extern "C" {
void ResCtrl_Clear(ResCtrl *ctrl);
void SpriteAnimParamBlock_Reload(Sprite **group, int id);
void SpritePairOwner_Reset(clIndicator *ind);
void SpritePairOwner_FadeIn(clIndicator *ind);
void TexMgr_SetTextureW(TextMgr *text, const void *data, ...);
void TexMgr_SetScale(TextMgr *text, float sx, float sy);
int GetCoinMilage(void *pd);
const char *get_title_name_global(void *mgr);
extern void *lbl_806D10A0;
extern const char lbl_806DB824[1];
extern const char lbl_806DB82C[1];
extern const char lbl_806DB850[4];
extern const char lbl_806DB87C[4];
extern const float lbl_806DB828;
extern const float lbl_806DB830;
extern const float lbl_806DB834;
extern const float lbl_806DB838;
extern const float lbl_806DB83C;
extern const float lbl_806DB840;
extern const float lbl_806DB844;
extern const float lbl_806DB848;
extern const float lbl_806DB84C;
extern const float lbl_806DB854;
extern const float lbl_806DB858;
extern const float lbl_806DB85C;
extern const float lbl_806DB860;
extern const float lbl_806DB864;
extern const float lbl_806DB868;
extern const float lbl_806DB86C;
extern const float lbl_806DB870;
extern const float lbl_806DB874;
extern const float lbl_806DB878;
extern const float lbl_806DB880;
extern const float lbl_806DB884;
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
    Sprite **grp[3];
    TextMgr *text[7];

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
    Sprite **grp[9];
    TextMgr *text[4];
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
    Sprite **grp[11];
    TextMgr *text[8];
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
    clIndicator *indicator;
    Sprite **grp[7];
    TextMgr *text[8];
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
    unsigned char datePage, dateMode, leverLatched;
    int flashTimer;
    clIndicator *indicator;
    Sprite **grp[6];
    TextMgr *text[12];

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
