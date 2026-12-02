#ifndef GAME_TYPES_CLMNCARDT01_H
#define GAME_TYPES_CLMNCARDT01_H
#include "game/types/clMnCardClasses.h"
#include "game/singleton.h"
#include "game/types/ItemMsgWnd.h"

struct CoinCounter {
    char body[0x10];
    CoinCounter(int slot);
};

struct CoinWindow {
    char body[0x68];
    CoinWindow();
};

#include "game/types/CoinPrompt.h"

struct CardChoicePanel;

extern "C" {
extern InputState *g_pInputState;
extern ItemMsgWnd *g_flowCardFader;
extern int lbl_803BFF40[];
extern const char *lbl_804EBF58[][3];
extern const float lbl_806DA800;
extern const float lbl_806DA820;
extern const float lbl_806DA824;
extern const float lbl_806DA828;
extern const float lbl_806DA82C;
extern const float lbl_806DA814;
extern const float lbl_806DA818;
extern const float lbl_806DA7EC;
extern const float lbl_806DA7E8;
extern const float lbl_806DA810;
extern const float lbl_806DA7E4;
int isJapanese(void);
void TexMgr_SetTexture(TextManager *tm, const char *fmt, ...);
void TexMgr_SetPos(TextManager *tm, float x, float y);
void clTimerDisp_SetTime(ItemMsgWnd *wnd, float t);
void ChoicePanel_dtor(CardChoicePanel *p, int flag);
void CoinCounter_dtor(CoinCounter *p, int flag);
void CreditHud_SetActiveSlot(int mode);

void SpritePairOwner_dtor(CoinPrompt *p, int flag);
void FlowPanel_Destroy(CoinWindow *p, int flag);
void SpritePairOwner_Reset(CoinPrompt *p);
void SpritePairOwner_SetFrontPos(CoinPrompt *p, float a, float b);
void SpritePairOwner_SetFrontHandlePos(CoinPrompt *p, float a, float b);
void SpritePairOwner_SetBackPos(CoinPrompt *p, float a, float b);
void SpritePairOwner_SetBackHandlePos(CoinPrompt *p, float a, float b);
void SpritePairOwner_Tick(CoinPrompt *p);
void SpritePairOwner_FadeIn(CoinPrompt *p);
}

struct CoinWindowHolder {
    CoinWindow *p;
    CoinWindowHolder(CoinWindow *q) : p(q) {}
    ~CoinWindowHolder() throw() { FlowPanel_Destroy(p, 1); }
};

#include "game/types/CoinPromptHolder.h"

struct CoinPopupDetail {
    ~CoinPopupDetail();
};

static inline ItemMsgWnd *ItemMsg_Get() {
    return g_flowCardFader ? g_flowCardFader : (g_flowCardFader = new ItemMsgWnd);
}


struct CardChoicePanel {
    char pad[0x10]; int state; int pad14; int result;
    float x, y, x2, y2;
    char pad2c[0x24]; char group50[0x10]; TextManager *center;
    char pad64[8]; float offset[8];
    CardChoicePanel(int, int, int);
};
struct clMnCardT01 : clMnCardT0Interface {
    int kind;
    unsigned char creditOnly; char pad2D[3];
    int retries;
    TextManager *texts;
    int coins;
    unsigned char creditOnlyShown; char pad3D[3];
    int lightTimer;
    CoinCounter *counter;
    CardChoicePanel *detail;
    CoinWindowHolder window;
    CoinPromptHolder prompt;
    clMnCardT01(int);
    virtual ~clMnCardT01();
    virtual void Finish();
    virtual void Update();
    virtual void Draw();
    void FadeIn();
    void FadeOut();
    void Select();
};
#endif
