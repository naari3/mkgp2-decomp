#ifndef GAME_TYPES_CLMNCARDT01_H
#define GAME_TYPES_CLMNCARDT01_H
#include "game/types/clMnCardClasses.h"
#include "game/singleton.h"
#include "game/types/clTimerDisp.h"

struct CoinCounter {
    char body[0x10];
    CoinCounter(int slot);
};

struct CoinWindow {
    char body[0x68];
    CoinWindow();
};

#include "game/types/SpritePairOwner.h"

struct ChoicePanel;

extern "C" {
extern InputState *g_pInputState;
extern clTimerDisp *g_flowCardFader;
extern int lbl_803BFF40[];
extern const char *g_noCardWarningText[][3];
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
void clTimerDisp_SetTime(clTimerDisp *wnd, float t);
void ChoicePanel_dtor(ChoicePanel *p, int flag);
void CoinCounter_dtor(CoinCounter *p, int flag);
void CreditHud_SetActiveSlot(int mode);

void SpritePairOwner_dtor(SpritePairOwner *p, int flag);
void FlowPanel_Destroy(CoinWindow *p, int flag);
void SpritePairOwner_Reset(SpritePairOwner *p);
void SpritePairOwner_SetFrontPos(SpritePairOwner *p, float a, float b);
void SpritePairOwner_SetFrontHandlePos(SpritePairOwner *p, float a, float b);
void SpritePairOwner_SetBackPos(SpritePairOwner *p, float a, float b);
void SpritePairOwner_SetBackHandlePos(SpritePairOwner *p, float a, float b);
void SpritePairOwner_Tick(SpritePairOwner *p);
void SpritePairOwner_FadeIn(SpritePairOwner *p);
}

struct CoinWindowHolder {
    CoinWindow *p;
    CoinWindowHolder(CoinWindow *q) : p(q) {}
    ~CoinWindowHolder() throw() { FlowPanel_Destroy(p, 1); }
};

#include "game/types/CoinPromptHolder.h"

#include "game/types/ChoicePanel.h"

static inline clTimerDisp *ItemMsg_Get() {
    return g_flowCardFader ? g_flowCardFader : (g_flowCardFader = new clTimerDisp);
}


struct clMnCardT01 : clMnCardT0Interface {
    int kind;
    unsigned char creditOnly; char pad2D[3];
    int retries;
    TextManager *texts;
    int coins;
    unsigned char creditOnlyShown; char pad3D[3];
    int lightTimer;
    CoinCounter *counter;
    ChoicePanel *detail;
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
