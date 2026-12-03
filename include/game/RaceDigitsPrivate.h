#ifndef GAME_RACE_DIGITS_PRIVATE_H
#define GAME_RACE_DIGITS_PRIVATE_H
#define GAME_FLOWFADERF_DEFAULT_CTOR_OUT_OF_LINE
#include "game/FlowScene.h"
extern "C" {
extern const float lbl_806DBF28, lbl_806DBF2C, lbl_806DBF30, lbl_806DBF34, lbl_806DBF3C;
extern int g_gameMode, g_countdownPhase;
extern int RaceDigits_data_806D0860[1];
extern float g_recDigitOffsets[3][10][2];
#include "game/types/DigitPosition.h"
extern DigitPosition g_recDigitPanelPositions[2][10];
#include "game/types/DigitMap.h"
extern const DigitMap RaceDigits_rodata_803EF800;
void PreloadResource(int);
void *SpriteHandle_CreateDefault(ResCtrl *, int);
void SpriteHandle_Destroy(void *);
void SpriteHandle_SetActiveFlag(void *, int);
void SpriteHandle_RecomputeCull(void *);
void SpriteLayer_SetResource(void *, int);
void SpriteHandle_SetPos(void *, float, float);
void SpriteHandle_SetScale(void *, float, float);
void ResCtrl_Clear(ResCtrl *);
unsigned char IsRaceStarted();
int RecTime_GetDigit(int, float);
}
struct DigitPanel {
    int layer;
    void *sprites[10];
    int state;
    unsigned char variant;
    VHolder<clFloatCounter> slide;
    VHolder<clIntCounter> reveal;
    clFloatCounter *tweens;
    float offset, scale, number;
    DigitPosition position;
    DigitPanel(int);
    ~DigitPanel() {
        for(int i=0;i<10;i++) SpriteHandle_Destroy(sprites[i]);
        delete[] tweens;
    }
    void SetPos(const DigitPosition &v) { float a=v.x; float b=v.y; position.x=a; position.y=b; }
    void Update();
};
struct DigitOwner {
    DigitPanel *p;
    DigitOwner() : p(0) {}
    DigitOwner(DigitPanel *q) : p(q) {}
    ~DigitOwner() throw() { delete p; }
    void Reset(DigitPanel *q) throw() { if(p!=q) { delete p; p=q; } }
};
struct DigitNode { DigitNode *prev,*next; int value; };
struct DigitIter { DigitNode *node; DigitIter() {} DigitIter(DigitNode *p):node(p) {} };
struct DigitListBase {
    int count;
    DigitNode *last,*first;
    DigitListBase();
    DigitNode *End() { return (DigitNode *)&last; }
    DigitIter Erase(const DigitIter &, const DigitIter &);
    ~DigitListBase() { Erase(DigitIter(End()->next),DigitIter(End())); }
};
struct DigitListMid : DigitListBase {
    DigitListMid() { Init(5,RaceDigits_data_806D0860); }
    ~DigitListMid() {}
    void Init(int,const int *);
};
struct DigitList : DigitListMid {
    ~DigitList() {}
};
struct DigitHudBase {
    virtual void Key();
    virtual ~DigitHudBase();
    int id;
    DigitHudBase():id(-1) {}
};
struct DigitHud : DigitHudBase {
    int layer;
    void *sprites[4];
    int state, mode;
    float offset,scale;
    VHolder<clFloatCounter> slide;
    int field30;
    DigitList list;
    DigitOwner main, others[5];
    DigitHud(int,int);
    virtual void Key();
};
#endif
