#ifndef NET_JOIN_PRIVATE_H
#define NET_JOIN_PRIVATE_H
#include "game/types/clButtonLamp.h"
/*
 * 0x802253EC..0x80226640: network single-play join scene (vtable
 * __vt__19clCSSceneNextRaceBT, base clSceneInterface __vt__16clSceneInterface). Scrolls a "waiting
 * for host" text, waits for the host PCB through a clCSPartsContPlayerBT and lets the
 * player open a coin popup (NetJoinPopup) while waiting.
 */

#include "game/FlowScene.h"

typedef long long OSTime;
extern "C" OSTime OSGetTime(void);
#define OS_BUS_CLOCK (*(unsigned long *)0x800000F8)
#define OS_TIMER_CLOCK (OS_BUS_CLOCK / 4)
#define OSTicksToMilliseconds(ticks) ((ticks) / (OS_TIMER_CLOCK / 1000))

#include "game/types/Sprite.h"

struct SpriteBox {
    int h;
    SpriteBox(ResCtrl *rc, int layer);
    ~SpriteBox();
    void Cull();
    void SetActive(int on);
    void SetAlpha(int a);
};

/* A TextManager (types/TextManager.h) under its own name: the inline
 * destructor's weak copy keeps this unit's function order. */
struct TextSprite {
    char pad000[8];
    float cursorX; /* TextManager.cursorX */
    char pad00C[0x18 - 0xC];
    int font;
    char pad01C[0x230 - 0x1C];
    TextSprite();
    ~TextSprite() {}
    TextManager *tm() { return (TextManager *)this; }
};

#include "game/types/SpritePairOwner.h"

#include "game/types/clCSPartsContPlayerBT.h"

#include "game/types/FlowPanel.h"

#include "game/types/ChoicePanel.h"

#include "game/types/clTimerDisp.h"


struct RankLog;

extern "C" {
extern clTimerDisp *g_flowCardFader;
extern RankLog *g_rankLog;
extern unsigned char g_continueChosen;
extern unsigned char lbl_806D17F1;
/* fn_80226640 sets this timeout to 1200 at startup. MWCC sees the
 * original const object here; the host declaration follows the C initializer. */
extern const int lbl_806D1A78;
extern int g_localPcbRole;
extern const float lbl_806DB358;
extern const float lbl_806DB35C;
extern const float lbl_806DB360;
extern const float lbl_806DB364;
extern const float lbl_806DB368;
extern const float lbl_806DB36C;
extern const float lbl_806DB370;
extern const float lbl_806DB374;
extern const float lbl_806DB378;
extern const float lbl_806DB37C;
extern const float lbl_806DB380;
extern const float lbl_806DB384;
extern const float lbl_806DB388;
extern const float lbl_806DB38C;
extern const float lbl_806DB390;
extern const float lbl_806DB394;
extern const float lbl_806DB398;
extern const float lbl_806DB39C;
extern const float lbl_806DB3A0;
extern const float lbl_806DB3A4;
extern const float lbl_806DB3A8;
extern const float lbl_806DB3AC;
extern const float lbl_806DB3B0;
extern const float lbl_806DB3B4;
extern const float lbl_806DB3B8;
extern const float lbl_806DB3C8;
void SetLocalPcbRole(int role);
void SetSyncTarget(int target);
float PcbSyncTable_LookupValueByState(int state);
void SetPcbScratchFlag_806d11a4(void);
unsigned char PCBComm_ConfirmHostBattle(void);
void PlayStats_IncSinglePlayJoin(void);
void FlowPanel_Draw(FlowPanel *p);
void FlowPanel_Update(FlowPanel *p, int pressed);
void FlowPanel_Destroy(FlowPanel *p, short flag);
void FlowPanel_Close(FlowPanel *p);
void FlowPanel_SetPos(FlowPanel *p, float x, float y);
void FlowPanel_SetLayer(FlowPanel *p, int v);
void clFlowKart_SetupTextLayout(FlowPanel *p, int layout);
void *TextRenderer_GetInstance(void);
void TextRenderer_Draw(void *a, TextManager *tm, int mode);
const char *GetTextureByIdAndLang(unsigned int id, int lang);
void SpritePairOwner_SetFrontPos(SpritePairOwner *p, float a, float b);
void SpritePairOwner_SetFrontHandlePos(SpritePairOwner *p, float a, float b);
void SpritePairOwner_SetBackPos(SpritePairOwner *p, float a, float b);
void SpritePairOwner_SetBackHandlePos(SpritePairOwner *p, float a, float b);
void SpritePairOwner_Reset(SpritePairOwner *p);
void SpritePairOwner_FadeIn(SpritePairOwner *p);
void clTimerDisp_SetTime(clTimerDisp *wnd, float t);
void UiSE_CountdownTick(int t);
void UiSE_Decide2(void);
void TitleStats_ResetRaceStagingState(RankLog *log);
void RankLog_OnRoundComplete(RankLog *log);
void ChoicePanel_dtor(ChoicePanel *p, int flag);
void ChoicePanel_Draw(ChoicePanel *p);
void ChoicePanel_Update(ChoicePanel *p, int dir, bool b);
void SpriteAnim_Draw(Sprite *spr);
unsigned char SpriteAnim_IsPlaying(Sprite *spr);
void Sprite_SetupAnim(Sprite *spr, int anim, int loop, int arg);
unsigned char Sprite_AdvanceAnim(Sprite *spr, float dt);
void ResCtrl_Clear(ResCtrl *rc);
int SpriteHandle_CreateDefault(ResCtrl *ctrl, int layer);
void SpriteHandle_Destroy(int sprite);
void SpriteHandle_SetActiveFlag(int sprite, int active);
void SpriteHandle_SetCornerAlpha(int sprite, int alpha);
void SpriteHandle_RecomputeCull(int sprite);
}

inline SpriteBox::SpriteBox(ResCtrl *rc, int layer) {
    h = SpriteHandle_CreateDefault(rc, layer);
}

inline SpriteBox::~SpriteBox() {
    if (h >= 0) {
        SpriteHandle_Destroy(h);
        h = -1;
    }
}

inline void SpriteBox::Cull() {
    if (h >= 0) {
        SpriteHandle_RecomputeCull(h);
    }
}

inline void SpriteBox::SetActive(int on) {
    if (h >= 0) {
        SpriteHandle_SetActiveFlag(h, on);
    }
}

inline void SpriteBox::SetAlpha(int a) {
    if (h >= 0) {
        SpriteHandle_SetCornerAlpha(h, a);
    }
}

static inline clTimerDisp *ItemMsg_Get() {
    return g_flowCardFader ? g_flowCardFader : (g_flowCardFader = new clTimerDisp);
}

static inline RankLog *GetRankLog() {
    return g_rankLog == 0 ? (RankLog *)0 : g_rankLog;
}

static inline void SetPcbMode(int mode) {
    clButtonLamp *m = PcbLink_GetInstance();
    m->mode[0] = mode;
}

static inline void SetPcbSub(int sub) {
    clButtonLamp *m = PcbLink_GetInstance();
    m->mode[1] = sub;
}

static inline void SetInput(unsigned char en) {
    InputState *in = GetInput();
    in->enabled = en;
    in->held = 0;
    in->edge = 0;
}

struct NetJoinPopup {
    int state;
    int timer;
    bool ok;
    ChoicePanel *popup;
    Sprite *spr;
    SpriteBox *boxes[3];
    NetJoinPopup();
    ~NetJoinPopup();
    void Draw();
    void Update();
};

#include "game/types/clSceneInterface.h"

struct clCSSceneNextRaceBT : clSceneInterface {
    int state;
    float time;
    int x10;
    int x14;
    int x18;
    unsigned char x1c;
    float scroll;
    unsigned char joined;
    float scrollMin;
    char pad2C[4];
    OSTime t0;
    unsigned char timing;
    int count;
    FlowSceneList *list;
    clCSPartsContPlayerBT *waiter;
    FlowPanel *panel;
    SpriteBox *box;
    TextSprite *text;
    SpritePairOwner *prompt;
    NetJoinPopup *popup;
    clCSSceneNextRaceBT();
    ~clCSSceneNextRaceBT();
    void Destroy();
    void Update();
    void Draw();
};


#endif
