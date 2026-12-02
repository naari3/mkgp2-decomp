#ifndef MENU_MODE_LANE_PRIVATE_H
#define MENU_MODE_LANE_PRIVATE_H
#include "game/types/size_t.h"
#include "game/types/PlayerData.h"
#include "game/InputJumpMode.h"
void *operator new(size_t);
void operator delete(void *) throw();
#include "game/types/SceneBase.h"
struct MenuModeBase : SceneBase {
    virtual void _key();
    int cup, course, variant, round, startAnim, timer, itemCount, randomItem;
    int role, modeFlag, items[3], character, kart, mode, roundIndex, cc, gate;
    int jumpMode;
    int selection;
    MenuModeBase();
    ~MenuModeBase();
};
struct MenuWidget {
    char pad[0x3c]; float x, y;
    MenuWidget(int);
    void SetPosition(float a, float b) { x=a; y=b; }
};
struct MenuScene : MenuModeBase {
    virtual void _key();
    ~MenuScene();
    int state, state2;
    MenuWidget *widgets[3];
    MenuScene();
};
struct GameModeBase {
    void *vt;
    GameModeBase();
    ~GameModeBase();
};
struct MenuDisplay {
    char opaque[0x1c];
    MenuDisplay(int);
};
struct MenuMode : GameModeBase {
    MenuMode();
    MenuModeBase *scene;
    int cup, course, variant, round, startAnim, timer, itemCount, randomItem;
    int role, modeFlag, character, kart, menuId, mode, roundIndex, gate, selection;
    MenuDisplay *display;
};
extern "C" {
extern int g_cupId, g_localPcbRole, g_characterId, g_gameMode, g_roundIndex;
extern int g_ccClass, g_kartVariant, g_humanPlayerCount;
extern unsigned char g_rendererGateFlag, g_lakituStartAnimDone, g_namCamFlag;
extern unsigned char g_ezTopFirstCreate, g_ezTopUseMenuSystem, lbl_806D1290;
extern unsigned char g_roundItemChoices[3];
extern int g_itemChoiceMode;
extern volatile int lbl_806D12C0;
extern int DebugOverlay_RaceConfig_data_804E53B0[3];
extern char __RTTI__16clEzTopInterface[8], lbl_806D0054[8];
extern PlayerData g_playerData;
extern void *__vt__14clEzTopForText[], *__vt__16clEzTopInterface[], *__vt__16clSceneInterface[], *__vt__7clEzTop[];
extern const float lbl_806DA690, lbl_806DA694, lbl_806DA698, lbl_806DA69C;
void fn_8023E808(MenuWidget *, int);
void JobRunner_Destroy(); void CupRoundTable_Destroy();
void fn_801F6494(); int GetTableVariant();
SceneBase *clMnSystem_Create();
MenuModeBase *__dynamic_cast(SceneBase *, int, char *, char *, int);
void CupRoundTable_GetInstance(); void JobRunner_GetInstance();
void CreditHud_Draw(MenuDisplay *); void CreditHud_Update(MenuDisplay *);
void CreditHud_dtor(MenuDisplay *, int);
void SetTimerModeEnabled(int); void SetCourseParams(int,int,int,int);
int VSMode_SeedRandomItemSequence(int,int,int);
int GetDisplayBufferIndex();
int RaceSlot_InitSlot(int, int, int, int, int);
int RaceSlot_SetItemSlotByte(int, int, unsigned char);
void SetKartVariant(int); void fn_801DC870(int);
void SpriteHandle_ResetAll(); void clRom_PurgeAll();
void MemoryManager_TimedFree(void *);
void __dt__11clJobRunnerFv(void *, int);
}
#endif
