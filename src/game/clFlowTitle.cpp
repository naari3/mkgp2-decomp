#include "game/types/clFlowProcess.h"
#include "game/singleton.h"

#include "game/types/InputState.h"

class SceneChild {
public:
    virtual void v8();
    virtual void vC();
    virtual ~SceneChild();
};

class InputOwner { public: virtual ~InputOwner(); };

extern "C" {
extern InputState *g_pInputState;
extern void *lbl_803FDF28[];
extern void *lbl_803FDF40[];
extern unsigned char g_flowTitleActive;
void *Alloc(unsigned long size);
void MemoryManager_TimedFree(void *p);
void RaceFlow_ResetState_FullColdInit(void);
void RaceSlot_ResetAll(void);
void *StrPcb_GetInstance(void);
void StrPcb_ForceRun_Neutral(void *pcb);
void StrPcb_ResetCommands_Neutral(void *pcb, int arg);
void SpriteHandle_ResetAll(void);
}

static inline InputState *input_state() {
    return SINGLETON_INSTANCE(g_pInputState);
}

static inline void CreateInputState() {
    InputState *p = (InputState *)Alloc(0x28);
    if (p != 0) {
        p->__vt__9clCGameKP = lbl_803FDF28;
        g_pInputState = p;
        p->__vt__9clCGameKP = lbl_803FDF40;
        p->enabled = 0;
        p->flag5 = 1;
        p->flag6 = 1;
        p->words08[0] = 0;
        p->words08[1] = 0;
        p->words08[2] = 0;
        p->dir = 0;
        p->held = 0;
        p->edge = 0;
        p->words20[0] = 0;
        p->words20[1] = 0;
    }
}

extern "C" {
extern unsigned char g_noCreditAtTitle;
extern unsigned char g_flowTitleActive;
extern unsigned char g_playConfirmed;
extern unsigned char g_continueChosen;
extern unsigned char lbl_806D17F1;
extern unsigned char lbl_806D17F2;
int CreditMgr_GetCreditCount(int arg);
void PlayerData_ResetForFlow(void);
void SetCardVolumeFlagByte(int arg);
void SetLocalPcbRole(int role);
void SetSyncTarget(int target);
void *StrPcb_GetInstance(void);
void StrPcb_ResetCommands_NeutralDefault(void *pcb);
void StrPcb_ResetCommands_Zero(void *pcb, int arg);
int clAttract_Create(void);
}

class clFlowTitle : public clFlowProcess {
public:
    clFlowTitle();
    virtual ~clFlowTitle();
    virtual int Update();
    virtual void Draw();
    int timer;
    int next;
    char pad_C[4];
    SceneChild *child;
};

clFlowTitle::clFlowTitle() {
    g_flowTitleActive = 1;
    SetSyncTarget(2);
    child = (SceneChild *)clAttract_Create();
    next = -1;
    timer = 0xF;
    SetLocalPcbRole(0);
    g_playConfirmed = 0;
    PlayerData_ResetForFlow();
    SetCardVolumeFlagByte(0);
    g_continueChosen = 0;
    lbl_806D17F1 = 0;
    lbl_806D17F2 = 0;
    g_noCreditAtTitle = CreditMgr_GetCreditCount(0) <= 0;
    if (input_state()) {
        StrPcb_ResetCommands_Zero(StrPcb_GetInstance(), 1);
        StrPcb_ResetCommands_NeutralDefault(StrPcb_GetInstance());
    }
    delete (InputOwner *)g_pInputState;
    g_pInputState = 0;
}

clFlowTitle::~clFlowTitle() {
    if (child != 0) {
        delete child;
    }
    RaceFlow_ResetState_FullColdInit();
    RaceSlot_ResetAll();
    if (input_state() == 0) {
        CreateInputState();
    }
    StrPcb_ForceRun_Neutral(StrPcb_GetInstance());
    StrPcb_ResetCommands_Neutral(StrPcb_GetInstance(), 1);
    SpriteHandle_ResetAll();
    g_flowTitleActive = 0;
}

extern "C" int clFlowTitle_PollEntry(void *self);

int clFlowTitle::Update() {
    if (child != 0) {
        child->v8();
    }
    return clFlowTitle_PollEntry(this);
}

void clFlowTitle::Draw() {
    if (child != 0) {
        child->vC();
    }
}
