#include "game/ItemDisplay.h"
#include "game/FlowScene.h"
#include "game/GameIds.h"
#include "game/singleton.h"
#include "game/types/clSceneInterface.h"
#include "game/types/reg_args.h"
#include "game/RankLog.h"
#include "game/clGame.h"

struct clRsContinue00 : clSceneInterface {
    virtual ~clRsContinue00();
    virtual void Destroy();
    virtual void Update();
    virtual void Draw();
    std::auto_ptr<FlowSceneList> list;
    int result;
    unsigned char missing;
    unsigned char align11[3];
    clRsContinue00();
};

struct ItemDisplay;
struct RankLog;
extern "C" {
extern RankLog *g_rankLog;
extern unsigned char g_continueChosen;


void HSD_StateInvalidate(unsigned int);

void CardSession_AbortForService();
void CardSession_Start(int);
void PcbRole_PromoteToClientConfirmed(REG_ARGS1(int arg));
void PCBComm_PromoteToClientConfirmed();
clMnTaskInterface *clRsContinueTaskBT_Create(int);
clMnTaskInterface *clRsContinueTask_Create(int);
}
static inline RankLog *RoleRankLog() { return SINGLETON_INSTANCE(g_rankLog); }

void clRsContinue00::Draw() {
    if (!done) {
        list->Draw();
        HSD_StateInvalidate(~0U);
    }
}

void clRsContinue00::Update() {
    if (!done) {
        clMnTaskInterface *task = MnTaskManager_Find(list.get(), 0);
        if (task) {
            result = dynamic_cast<clMnCardT0Interface *>(task)->cursor;
        } else {
            ItemDisplay_GetOrCreate()->Hide();
            missing = 1;
        }
        if (list->entries.count <= 0) {
            done = 1;
            ItemDisplay_GetOrCreate()->Hide();
            RankLog *log = RoleRankLog();
            if (log) {
                if (g_continueChosen == 1) {
                    TitleStats_ResetRaceStagingState(log);
                } else {
                    RankLog_Reset(log);
                }
            }
        }
        list->Update();
    }
}

void clRsContinue00::Destroy() { delete this; }
extern "C" clRsContinue00 *clRsContinue00_Create() { return new clRsContinue00; }
clRsContinue00::~clRsContinue00() {
    MnTaskManager_KillAll(list.get());
    ItemDisplay_GetOrCreate()->Hide();
}

clRsContinue00::clRsContinue00() : list(new clMnTaskManager), result(0), missing(0)
{
    ItemDisplay_GetOrCreate()->Start(0x1ADC);
    InputState *in = GetInput();
    in->enabled = 1;
    in->held = 0;
    in->edge = 0;
    CardSession_AbortForService();
    CardSession_Start(0);
    if (g_gameMode == GAMEMODE_VS) {
        SetSyncTarget(0x31);
        PcbRole_PromoteToClientConfirmed(REG_ARGS1(0)); /* the callee only returns its argument, and the result is dropped */
        PCBComm_PromoteToClientConfirmed();
        FlowSceneList *target = list.get();
        MnTaskManager_Add(target, clRsContinueTaskBT_Create(0), 0x28);
    } else {
        FlowSceneList *target = list.get();
        MnTaskManager_Add(target, clRsContinueTask_Create(0), 0x28);
    }
}
