#include "game/FlowScene.h"
#include "game/singleton.h"
#include "game/types/clSceneInterface.h"
#include "game/types/reg_args.h"

struct clRsContinue00 : clSceneInterface {
    virtual ~clRsContinue00();
    virtual void Destroy();
    virtual void Update();
    virtual void Draw();
    VHolder<FlowSceneList> list;
    int result;
    unsigned char missing;
    unsigned char align11[3];
    clRsContinue00();
};

struct SceneRoleResult { unsigned char pad00[0x24]; int value; };
struct ItemDisplay;
struct RankLog;
extern "C" {
extern unsigned char lbl_806D0988[8], lbl_806D0980[8];
extern RankLog *g_rankLog;
extern unsigned char g_continueChosen;
SceneRoleResult *__dynamic_cast(void *, int, void *, void *, int);
ItemDisplay *ItemDisplay_GetOrCreate();
void ItemDisplay_Hide(ItemDisplay *);
void TitleStats_ResetRaceStagingState(RankLog *);
void RankLog_Reset(RankLog *);
void HSD_StateInvalidate(unsigned int);
void ItemDisplay_Start(ItemDisplay *, int);
void CardSession_AbortForService();
void CardSession_Start(int);
extern int g_gameMode;
void SetSyncTarget(int);
void PcbRole_PromoteToClientConfirmed(REG_ARGS1(int arg));
void PCBComm_PromoteToClientConfirmed();
clMnTaskInterface *clRsContinueTaskBT_Create(int);
clMnTaskInterface *clRsContinueTask_Create(int);
}
static inline RankLog *RoleRankLog() { return SINGLETON_INSTANCE(g_rankLog); }

/* Deferred generation: reverse target address order. */
clRsContinue00::clRsContinue00() : list(new clMnTaskManager), result(0), missing(0)
{
    ItemDisplay_Start(ItemDisplay_GetOrCreate(), 0x1ADC);
    InputState *in = GetInput();
    in->enabled = 1;
    in->held = 0;
    in->edge = 0;
    CardSession_AbortForService();
    CardSession_Start(0);
    if (g_gameMode == 2) {
        SetSyncTarget(0x31);
        PcbRole_PromoteToClientConfirmed(REG_ARGS1(0)); /* the callee only returns its argument, and the result is dropped */
        PCBComm_PromoteToClientConfirmed();
        FlowSceneList *target = list.p;
        MnTaskManager_Add(target, clRsContinueTaskBT_Create(0), 0x28);
    } else {
        FlowSceneList *target = list.p;
        MnTaskManager_Add(target, clRsContinueTask_Create(0), 0x28);
    }
}

clRsContinue00::~clRsContinue00() {
    MnTaskManager_KillAll(list.p);
    ItemDisplay_Hide(ItemDisplay_GetOrCreate());
}
extern "C" clRsContinue00 *clRsContinue00_Create() { return new clRsContinue00; }
void clRsContinue00::Destroy() { delete this; }
void clRsContinue00::Update() {
    if (!done) {
        clMnTaskInterface *task = MnTaskManager_Find(list.p, 0);
        if (task) {
            result = __dynamic_cast(task, 0, lbl_806D0988, lbl_806D0980, 0)->value;
        } else {
            ItemDisplay_Hide(ItemDisplay_GetOrCreate());
            missing = 1;
        }
        if (list.p->entries.count <= 0) {
            done = 1;
            ItemDisplay_Hide(ItemDisplay_GetOrCreate());
            RankLog *log = RoleRankLog();
            if (log) {
                if (g_continueChosen == 1) {
                    TitleStats_ResetRaceStagingState(log);
                } else {
                    RankLog_Reset(log);
                }
            }
        }
        list.p->Update();
    }
}

void clRsContinue00::Draw() {
    if (!done) {
        list.p->Draw();
        HSD_StateInvalidate(~0U);
    }
}
