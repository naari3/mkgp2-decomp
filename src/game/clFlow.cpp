/*
 * 0x801B7B04..0x801BA1A4: clFlow, the menu flow, and clFlowProcess, the base
 * of the menu steps. One TU (the data puts the course tables, clFlow's table,
 * the jump tables and clFlowProcess's table in that order). -inline deferred,
 * so the functions are in reverse address order. The middle is the old
 * fn_801B7EF8.c patchwork (tools/merge_tus.py; names suffixed _pN, mapped back
 * in tools/extab_user_renames.json); the clFlow members still read the object
 * through their part's view type.
 */
#include "game/types/c_region.h"
C_REGION_BEGIN
/* 18 TUs merged by tools/merge_tus.py, .text 0x801b7ef8..0x801ba034.
 * Each section is the preprocessed original TU with its names suffixed _pN
 * (tools/extab_user_renames.json maps the symbols back). */
/* ==== .bss pool: countdown sprites, used through the section anchor by fn_801B7EF8 and fn_801B9928 ==== */
/* defined in C++ mode: a C++ TU lays .bss out in definition order, a C TU in first-use order */
#include "game/types/size_t.h"
C_REGION_END
#pragma cplusplus on
#include "game/types/Sprite.h"
extern "C" {
Sprite *lbl_80679280[3];
Sprite *lbl_8067928C[4];
unsigned short *lbl_8067929C[5];
}
#pragma cplusplus reset
C_REGION_BEGIN


#pragma cplusplus off
/* .sdata: reset to -1 when the flow ends (clFlow::~clFlow). */
int lbl_806CFD60 = -1;
#include "game/types/CupCourseEntry.h"
#include "game/types/CourseSelectEntry.h"
CupCourseEntry GetCourseSelectEntry_data_8049A248[9][8] = {
    { { 0, 0, 0 }, { 1, 0, 0 }, { 0, 0, 0 }, { 1, 0, 0 }, { 0, 0, 1 }, { 1, 0, 1 }, { 0, 0, 0 }, { 1, 0, 0 } },
    { { 0, 0, 0 }, { 1, 0, 0 }, { 0, 1, 0 }, { 1, 2, 0 }, { 0, 0, 1 }, { 1, 1, 1 }, { 0, 2, 0 }, { 1, 2, 0 } },
    { { 0, 0, 0 }, { 1, 0, 0 }, { 0, 0, 0 }, { 1, 0, 0 }, { 0, 0, 1 }, { 1, 0, 1 }, { 0, 0, 0 }, { 1, 0, 0 } },
    { { 0, 0, 0 }, { 1, 0, 0 }, { 0, 1, 0 }, { 1, 1, 0 }, { 0, 1, 1 }, { 1, 1, 1 }, { 0, 2, 0 }, { 1, 2, 0 } },
    { { 0, 0, 0 }, { 1, 0, 0 }, { 0, 1, 0 }, { 1, 1, 0 }, { 0, 1, 1 }, { 1, 1, 1 }, { 0, 2, 0 }, { 1, 2, 0 } },
    { { 0, 0, 0 }, { 1, 0, 0 }, { 0, 1, 0 }, { 1, 1, 0 }, { 0, 1, 1 }, { 1, 1, 1 }, { 0, 2, 0 }, { 1, 2, 0 } },
    { { 0, 0, 0 }, { 1, 0, 0 }, { 0, 1, 0 }, { 1, 1, 0 }, { 0, 1, 1 }, { 1, 1, 1 }, { 0, 2, 0 }, { 1, 2, 0 } },
    { { 0, 0, 0 }, { 1, 0, 0 }, { 0, 1, 0 }, { 1, 1, 0 }, { 0, 2, 1 }, { 1, 2, 1 }, { 0, 3, 0 }, { 1, 3, 0 } },
    { { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 } },
};

CourseSelectEntry GetCourseSelectEntry_data_8049A5A8[16] = {
    { 7, 0, 0, 0x1B4F, 0x1B4F, 0x1729 },
    { 7, 1, 0, 0x1B4F, 0x1B4F, 0x1729 },
    { 1, 0, 0, 0x1B4F, 0x1B4F, 0x172A },
    { 1, 1, 0, 0x1B4F, 0x1B4F, 0x172A },
    { 8, 0, 0, 0x1B4F, 0x1B4F, 0x172B },
    { 8, 1, 0, 0x1B4F, 0x1B4F, 0x172B },
    { 2, 0, 0, 0x1B4F, 0x1B4F, 0x172C },
    { 2, 1, 0, 0x1B4F, 0x1B4F, 0x172C },
    { 3, 0, 0, 0x1B4F, 0x1B4F, 0x172D },
    { 3, 1, 0, 0x1B4F, 0x1B4F, 0x172D },
    { 4, 0, 0, 0x1B4F, 0x1B4F, 0x172E },
    { 4, 1, 0, 0x1B4F, 0x1B4F, 0x172E },
    { 5, 0, 0, 0x1B4F, 0x1B4F, 0x172F },
    { 5, 1, 0, 0x1B4F, 0x1B4F, 0x172F },
    { 6, 0, 0, 0x1B4F, 0x1B4F, 0x1730 },
    { 6, 1, 0, 0x1B4F, 0x1B4F, 0x1730 }
};
#pragma cplusplus reset


#pragma cplusplus on
#include "game/types/clJobRunner.h"
#define CLFLOWPROCESS_PURE
#include "game/types/clFlowProcess.h"
/* The menu flow: owns the current menu scene (child) and the countdown,
 * coin and fade sprites shared by the menu screens. */
class clFlow : public clJobRunner {
public:
    clFlow();
    virtual int Update();
    virtual void Draw();
    virtual ~clFlow();
    unsigned char finished;
    void *child;
};
#pragma cplusplus reset


#pragma cplusplus on
clFlowProcess::clFlowProcess() {}
clFlowProcess::~clFlowProcess() {}
extern "C" clFlow *fn_801BA110(void) {
    return new clFlow;
}
#pragma cplusplus reset

#pragma exceptions off
#pragma cplusplus off
#include "game/types/CourseSelectEntry.h"

#include "game/types/CupCourseEntry.h"

extern CourseSelectEntry GetCourseSelectEntry_data_8049A5A8[];
extern CupCourseEntry GetCourseSelectEntry_data_8049A248[][8];
extern int g_roundIndex;
extern int g_cupId;

CupCourseEntry *fn_801BA060(int round) {
    int cup;

    if (round == -1) {
        round = g_roundIndex;
    }
    if (g_cupId == 7) {
        cup = 0;
    } else if (g_cupId == 1) {
        cup = 1;
    } else if (g_cupId == 8) {
        cup = 2;
    } else if (g_cupId == 2) {
        cup = 3;
    } else if (g_cupId == 3) {
        cup = 4;
    } else if (g_cupId == 4) {
        cup = 5;
    } else if (g_cupId == 5) {
        cup = 6;
    } else if (g_cupId == 6) {
        cup = 7;
    } else {
        cup = 0;
    }
    return &GetCourseSelectEntry_data_8049A248[cup][round];
}

CourseSelectEntry *GetCourseSelectEntry(int idx) {
    if (idx < 0) {
        idx = 0;
    }
    if (idx > 15) {
        idx = 15;
    }
    return &GetCourseSelectEntry_data_8049A5A8[idx];
}


#pragma cplusplus reset
#pragma exceptions reset

/* ==== game/fn_801B9928.cpp (0x801b9928) ==== */
#pragma exceptions on
#pragma use_lmw_stmw on
C_REGION_END
#pragma cplusplus on
void *operator new(size_t);
void operator delete(void *) throw();
struct SceneBase {
virtual ~SceneBase() {}
virtual void Destroy();
virtual void Update();
virtual void Draw();
bool done;
SceneBase() : done(false) {}
};
struct MenuModeBase : SceneBase {
virtual void _key();
int cup, course, variant, round, startAnim, timer, itemCount, randomItem;
int role, modeFlag, items[3], character, kart, mode, roundIndex, cc, gate;
void *input;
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
extern "C"{
extern int g_cupId, g_localPcbRole, g_characterId, g_gameMode, g_roundIndex;
extern int g_ccClass, g_kartVariant, g_humanPlayerCount;
extern unsigned char g_rendererGateFlag, g_lakituStartAnimDone, g_namCamFlag;
extern unsigned char lbl_806D0050, lbl_806D0051, lbl_806D1290;
extern unsigned char lbl_806D1264[3];
extern int lbl_806CF110;
extern volatile int lbl_806D12C0;
extern int lbl_804E53B0[3];
extern char lbl_806D005C[8], lbl_806D0054[8];
extern char g_playerData[0x2000];
extern void *lbl_804E5444[], *lbl_804E549C[], *lbl_803FE0C8[], *lbl_804E54D8[];
extern const float lbl_806DA690, lbl_806DA694, lbl_806DA698, lbl_806DA69C;
void fn_8023E808(MenuWidget *, int);
void fn_80209FA4(); void fn_801F9888();
void InputCmd_SetGlobalConfig(void *); void *InputCmd_GetGlobalConfig();
void fn_801F6494(); int fn_801DC868();
SceneBase *fn_8020CEAC();
MenuModeBase *fn_80271340(SceneBase *, int, char *, char *, int);
void fn_801F98CC(); void fn_80209FE8();
void fn_80218B5C(MenuDisplay *); void fn_80218B80(MenuDisplay *);
void fn_80218D98(MenuDisplay *, int);
void SetTimerModeEnabled(int); void SetCourseParams(int,int,int,int);
int VSMode_SeedRandomItemSequence(int,int,int);
int GetDisplayBufferIndex();
int RaceSlot_InitSlot(int, int, int, int, int);
int RaceSlot_SetItemSlotByte(int, int, unsigned char);
void SetKartVariant(int); void fn_801DC870(int);
void fn_80121210(); void clRom_PurgeAll();
void MemoryManager_TimedFree(void *);
void dtor_8002CDF4(void *, int);
}
#include "game/FlowScene.h"
struct CourseClassTask { char data[0x58]; CourseClassTask(); };
struct CourseCupTask { char data[0x158]; CourseCupTask(); };
struct CourseRoundTask { char data[0x16C]; CourseRoundTask(); };
struct CourseFrameTask { char data[0x1D8]; CourseFrameTask(); };
struct CourseEntryTask { char data[0x14]; CourseEntryTask(); };

extern "C"{
extern "C" { extern Sprite *lbl_80679280[3]; extern Sprite *lbl_8067928C[4]; extern unsigned short *lbl_8067929C[5]; }
/* fakematch: the same-type casts keep fn_801B9928's register order (plain
 * lbl_80679280[i] swaps r4/r5 in the sprite setup). */
#define lbl_80679280_p17 ((Sprite **)lbl_80679280)
#define lbl_8067928C_p17 ((Sprite **)lbl_8067928C)
#define lbl_8067929C ((short **)lbl_8067929C)
extern void *lbl_8049A734[];
extern unsigned char lbl_806D17F0, lbl_806D17F1, lbl_806D17F2, lbl_806D17F3, lbl_806D17F4;
extern int lbl_806CFD60, lbl_806D1804, lbl_806D1808, lbl_806D1810;
extern Sprite *lbl_806D17F8, *lbl_806D17FC, *lbl_806D1800, *lbl_806D180C;
extern unsigned char lbl_806D1818_p17, lbl_806D1819, lbl_806D184F, lbl_806D1850, lbl_806D1858;
extern Sprite *lbl_806D1820;
extern float lbl_806D1854, lbl_806D1848;
extern unsigned char lbl_806D184C_p17, lbl_806D184D_p17;
extern Sprite *lbl_806D1840, *lbl_806D1844;
extern const float lbl_806D9890_p17, lbl_806D98B8_p17, lbl_806D98E0_p17, lbl_806D9948, lbl_806D994C, lbl_806D9950;
extern const float lbl_806D9954, lbl_806D9958, lbl_806D995C, lbl_806D991C;
void fn_8002CFB8(int,int,int,int);
void fn_801DAE54(); void fn_80121210(); void clRom_PurgeAll();
void ProcessSystemTick(int); void PcbSlot_ResetScratchAreas(); void CommBroadcast_ClearTable(); void SyncSlot_Reset();
void PreloadResource(int); int SetScreenBrightness(float);
short *fn_801A0310_p17(Sprite *, short);
void *StrPcb_GetInstance(); void StrPcb_ForceRun_Neutral(void *); void StrPcb_ResetCommands_Neutral(void *, int);
int CountPeersWithRole(int); void SetLocalPcbRole(int); void SetTimerModeEnabled(int);
unsigned char fn_801D5A68(void *);
void fn_801B7CD0(int);
char *fn_801DAEC0_p17();
}
extern "C"void Sprite_CreateWithParams(Sprite *, int, int, float, float, float, float, float, float);
inline Sprite::Sprite(int a, int b, float x, float y) {
float scale = lbl_806D98E0_p17;
float zero = lbl_806D9890_p17;
Sprite_CreateWithParams(this, a, b, x, y, scale, scale, zero, zero);
}
inline void CourseSetFlag(char *flag) { *flag = 1; }
struct CourseInputImpl {
void *vt; unsigned char enabled, flag5, flag6; int fields[8];
};
extern "C"{ extern void *lbl_803FDF28[], *lbl_803FDF40[]; void *Alloc_p17(unsigned long); }
inline void CourseEnsureInput() {
if (((g_pInputState) == 0 ? 0 : (g_pInputState)) == 0) {
CourseInputImpl *p = (CourseInputImpl *)Alloc_p17(0x28);
if (p) {
p->vt = lbl_803FDF28;
g_pInputState = (InputState *)p;
p->vt = lbl_803FDF40;
p->enabled=0; p->flag5=1; p->flag6=1;
p->fields[0]=0; p->fields[1]=0; p->fields[2]=0; p->fields[3]=0;
p->fields[4]=0; p->fields[5]=0; p->fields[6]=0; p->fields[7]=0;
}
}
StrPcb_ForceRun_Neutral(StrPcb_GetInstance());
StrPcb_ResetCommands_Neutral(StrPcb_GetInstance(), 1);
}
clFlow::clFlow() {
fn_8002CFB8(0,0,0,0);
delete (VObject *)g_pInputState;
g_pInputState=0;
fn_801DAE54(); fn_80121210(); clRom_PurgeAll(); ProcessSystemTick(0);
PcbSlot_ResetScratchAreas(); CommBroadcast_ClearTable(); SyncSlot_Reset();
PreloadResource(0x186E); PreloadResource(0x186F); PreloadResource(0x1870); PreloadResource(0x1871);
PreloadResource(0x1872); PreloadResource(0x1873); PreloadResource(0x1874); PreloadResource(0x1875);
ProcessSystemTick(0);
finished=0; lbl_806D17F3=1; lbl_806D17F4=0; lbl_806CFD60=-1;
lbl_806D17F8=0; lbl_806D17FC=0; lbl_806D1800=0; lbl_806D1804=0;
lbl_806D1808=0; lbl_806D180C=0; lbl_806D1810=0;
lbl_806D1818_p17=0; lbl_806D1819=0; lbl_806D1820=0;
lbl_806D184F=0; lbl_806D1850=0; lbl_806D1854=lbl_806D9890_p17; lbl_806D1858=0;
SetScreenBrightness(lbl_806D98B8_p17);
lbl_80679280_p17[0]=new Sprite(0xA2,1,0);
lbl_80679280_p17[1]=new Sprite(0xA1,1,0);
lbl_80679280_p17[2]=new Sprite(0xA0,1,0);
lbl_8067929C[0]=fn_801A0310_p17(lbl_80679280_p17[0],0x1842);
lbl_8067929C[1]=fn_801A0310_p17(lbl_80679280_p17[0],0x1843);
lbl_8067929C[2]=fn_801A0310_p17(lbl_80679280_p17[1],0x1842);
lbl_8067929C[4]=fn_801A0310_p17(lbl_80679280_p17[2],0x184C);
lbl_8067928C_p17[0]=new Sprite(0xA6,1,0);
lbl_8067928C_p17[1]=new Sprite(0xA5,1,0);
lbl_8067928C_p17[2]=new Sprite(0xA4,1,0);
lbl_8067928C_p17[3]=new Sprite(0xA3,1,0);
{Sprite *s;
s=lbl_80679280_p17[0]; s->SetPos(lbl_806D9948,lbl_806D994C);
s=lbl_80679280_p17[1]; s->SetPos(lbl_806D9948,lbl_806D994C);
s=lbl_80679280_p17[2]; s->SetPos(lbl_806D9948,lbl_806D994C);
s=lbl_8067928C_p17[0]; s->SetPos(lbl_806D9948,lbl_806D9950);
s=lbl_8067928C_p17[1]; s->SetPos(lbl_806D9948,lbl_806D9950);
s=lbl_8067928C_p17[2]; s->SetPos(lbl_806D9948,lbl_806D9950);
s=lbl_8067928C_p17[3]; s->SetPos(lbl_806D9948,lbl_806D9950);
}
lbl_806D1840=new Sprite(0x74,1,lbl_806D9954,lbl_806D9958);
lbl_806D1844=new Sprite(0x4A,1,lbl_806D995C,lbl_806D991C);
lbl_806D1848=lbl_806D9890_p17; lbl_806D184C_p17=0; lbl_806D184D_p17=9;
ProcessSystemTick(0);
if (lbl_806D17F0) {
if (lbl_806D17F1) {
CourseEnsureInput();
if (CountPeersWithRole(-1)==1) { SetLocalPcbRole(0); g_gameMode=0; SetTimerModeEnabled(0); }
child=new CourseClassTask;
} else if (g_gameMode==2) {
CourseEnsureInput(); g_gameMode=0;
child=new CourseClassTask;
} else if (lbl_806D17F2) {
CourseEnsureInput();
if (fn_801D5A68(g_playerData)) child=new CourseCupTask;
else child=new CourseRoundTask;
} else {
CourseEnsureInput(); child=new CourseFrameTask;
}
} else child=new CourseEntryTask;
lbl_806D17F0=0; lbl_806D17F1=0; lbl_806D17F2=0;
fn_801B7CD0(0);
CourseSetFlag(fn_801DAEC0_p17());
CourseSetFlag(fn_801DAEC0_p17()+0x12);
}
#pragma cplusplus reset
C_REGION_BEGIN
#pragma use_lmw_stmw reset
#pragma exceptions reset
C_REGION_END


/* ==== game/fn_801B9740.cpp (0x801b9740) ==== */
#pragma exceptions on
#pragma use_lmw_stmw on
C_REGION_END
#pragma cplusplus on
extern "C"{
extern void *lbl_8049A734[];
extern unsigned char lbl_806D17F4;
extern unsigned char lbl_806D17F3;
extern int lbl_806CFD60;
extern Sprite *lbl_806D1820;
extern Sprite *lbl_806D17F8;
extern Sprite *lbl_806D17FC;
extern Sprite *lbl_806D1800;
extern Sprite *lbl_806D180C;
extern Sprite *lbl_806D1840;
extern Sprite *lbl_806D1844;
extern Sprite *lbl_80679280[3];
extern Sprite *lbl_8067928C[4];
extern "C" InputState *g_pInputState;
void fn_80120A08(int id);
unsigned char fn_8019083C(int arg);
void fn_801909A4(int arg);
void fn_801908F0(void);
void fn_801B7CD0(int arg);
void fn_801DAE54(void);
void fn_80121210(void);
void clRom_PurgeAll(void);
}
clFlow::~clFlow() {
fn_80120A08(0x186E);
fn_80120A08(0x186F);
fn_80120A08(0x1870);
fn_80120A08(0x1871);
fn_80120A08(0x1872);
fn_80120A08(0x1873);
fn_80120A08(0x1874);
fn_80120A08(0x1875);
if (lbl_806D17F4) {
if (fn_8019083C(1)) {
fn_801909A4(1);
}
fn_801908F0();
lbl_806D17F4 = 0;
}
fn_801B7CD0(-1);
delete lbl_806D1820;
delete lbl_806D17F8;
delete lbl_806D17FC;
delete lbl_806D1800;
delete lbl_806D180C;
lbl_806D1820 = 0;
lbl_806CFD60 = -1;
lbl_806D17F8 = 0;
lbl_806D17FC = 0;
lbl_806D1800 = 0;
lbl_806D180C = 0;
lbl_806D17F3 = 0;
delete lbl_806D1840;
delete lbl_806D1844;
lbl_806D1840 = 0;
lbl_806D1844 = 0;
for (int i = 0; i < 3; i++) {
delete lbl_80679280[i];
lbl_80679280[i] = 0;
}
for (int j = 0; j < 4; j++) {
delete lbl_8067928C[j];
lbl_8067928C[j] = 0;
}
delete (VObject *)g_pInputState;
g_pInputState = 0;
fn_801DAE54();
fn_80121210();
clRom_PurgeAll();
}
#pragma cplusplus reset
C_REGION_BEGIN
#pragma use_lmw_stmw reset
#pragma exceptions reset


/* ==== game/MenuScene_Dispatch.cpp (0x801b8ec0) ==== */
#pragma exceptions on
#pragma use_lmw_stmw off
C_REGION_END
#pragma cplusplus on
#include "game/FlowScene.h"
struct SpritePairOwner_p15 {
Sprite *sprites[2];
int handles[2];
int resources[2];
float alpha, speed;
SpritePairOwner_p15(int back, int front, int backHandle, int frontHandle, int layer);
~SpritePairOwner_p15();
void Tick();
void Reset();
};
extern "C"{
void SpriteHandle_SetActiveFlag(int, int);
void fn_8011F804(int, float, float);
void fn_801A0004(struct Sprite *);
unsigned char Sprite_AdvanceAnim(struct Sprite *, float);
void SpriteHandle_SetCornerAlpha(int, int);
void SpriteHandle_RecomputeCull(int);
void SpriteHandle_Destroy(int);
void fn_8019FF6C(struct Sprite *, int);
void fn_80121E10(ResCtrl *);
int SpriteHandle_CreateDefault(ResCtrl *, int);
extern const float lbl_806DB9D8, lbl_806DB9DC, lbl_806DB9E0, lbl_806DB9E4;
}
struct MenuChildView {
virtual ~MenuChildView();
virtual int Update();
virtual void Draw();
};
struct MenuOwnerView {
void *vtable;
unsigned char finished;
unsigned char padding[3];
MenuChildView *child;
};
extern "C"{
extern Sprite *lbl_806D17F8, *lbl_806D17FC, *lbl_806D1800, *lbl_806D180C;
extern Sprite *lbl_806D1820, *lbl_806D1840, *lbl_806D1844;
extern Sprite *lbl_80679280[3], *lbl_8067928C[4];
extern unsigned char lbl_806D184F, lbl_806D1850;
extern signed char lbl_806D1858_p15, lbl_806D181C, lbl_806D181D, lbl_806D184D;
extern float lbl_806D1854, lbl_806D1848;
void fn_801A1174(int, int, int, int, int);
void fn_801A10DC(float, float);
void fn_801A1128(float, float);
void fn_801A0FD4(float, float, float, float);
void fn_801A0DF0();
void fn_8011FA98();
}
struct MenuEntryScene : MenuChildView { char state[0x14 - 4]; MenuEntryScene(); };
struct MenuTitleScene : MenuChildView { char state[0x20 - 4]; MenuTitleScene(); };
struct MenuAttractScene : MenuChildView { char state[0x38 - 4]; MenuAttractScene(); };
struct MenuUnknown8020E0E0Scene : MenuChildView { char state[0x28 - 4]; MenuUnknown8020E0E0Scene(); };
struct MenuUnknown8020D850Scene : MenuChildView { char state[0x38 - 4]; MenuUnknown8020D850Scene(); };
struct MenuCardScene : MenuChildView { char state[0x2c - 4]; MenuCardScene(); };
struct MenuClassScene : MenuChildView { char state[0x58 - 4]; MenuClassScene(); };
struct MenuFrameSelectionScene : MenuChildView { char state[0x1d8 - 4]; MenuFrameSelectionScene(); };
struct MenuKartScene : MenuChildView { char state[0xdc - 4]; MenuKartScene(); };
struct MenuFigureScene : MenuChildView { char state[0xb0 - 4]; MenuFigureScene(); };
struct MenuCupScene : MenuChildView { char state[0x158 - 4]; MenuCupScene(); };
struct MenuRoundScene : MenuChildView { char state[0x16c - 4]; MenuRoundScene(); };
struct MenuCourseScene : MenuChildView { char state[0x160 - 4]; MenuCourseScene(); };
struct MenuItemSelectScene : MenuChildView { char state[0xec - 4]; MenuItemSelectScene(); };
struct MenuItemScene : MenuChildView { char state[0x34 - 4]; MenuItemScene(); };
struct MenuGpPleaseScene : MenuChildView { char state[0x1c - 4]; MenuGpPleaseScene(); };
struct MenuTaPleaseScene : MenuChildView { char state[0x3c - 4]; MenuTaPleaseScene(); };
struct Menuranking_displayScene : MenuChildView { char state[0x3c - 4]; Menuranking_displayScene(); };
extern "C"{
void CGameCoin_ProcessInput(InputState *);
void fn_801A1280(); void fn_8020F290(); void *fn_801DAEC0(); void fn_801DABFC(void *);
void GXDrawDone(); void fn_80121210(); void clRom_PurgeAll();
void Sprite_SetupAnim(struct Sprite *, int, int, int);
void Sprite_SetAnimParam_p15(Sprite *, int, short);
void fn_801A0550(struct Sprite *); void Sprite_Destroy(struct Sprite *, int);
int fn_801B7EF8();
int CreditMgr_GetCoinsPerCredit(int);
extern int lbl_806CFD60, lbl_806D1804, lbl_806D1808, lbl_806D1810, lbl_806D1814, lbl_806D1824;
extern signed char lbl_806D1818, lbl_806D184C;
extern unsigned char lbl_806D1819;
extern short lbl_806D181A;
extern short *lbl_806D1828, *lbl_806D182C, *lbl_806D1830, *lbl_806D1834;
extern const float lbl_806D9890_p15, lbl_806D98E0_p15, lbl_806D98E8, lbl_806D98EC, lbl_806D98F8, lbl_806D98FC;
extern const float lbl_806D9924, lbl_806D9928, lbl_806D992C, lbl_806D9930, lbl_806D9934;
extern const double lbl_806D9938, lbl_806D9940;
}

#pragma fp_contract off

int clFlow::Update() {
MenuOwnerView *self = (MenuOwnerView *)this;
if (self->finished) return 4;
if (GetInput()) CGameCoin_ProcessInput(GetInput());
fn_801A1280();
fn_8020F290();
fn_801DABFC(fn_801DAEC0());
int next = -1;
if (self->child) next = self->child->Update();
if (next != -1) {
GXDrawDone();
delete self->child;
self->child = 0;
fn_80121210();
clRom_PurgeAll();
switch (next) {
case 2:
self->child = new MenuEntryScene;
break;
case 7:
self->child = new MenuTitleScene;
break;
case 6:
self->child = new MenuAttractScene;
break;
case 49:
self->child = new MenuUnknown8020E0E0Scene;
break;
case 48:
self->child = new MenuUnknown8020D850Scene;
break;
case 9:
self->child = new MenuCardScene;
break;
case 11:
self->child = new MenuClassScene;
break;
case 13:
self->child = new MenuFrameSelectionScene;
break;
case 15:
self->child = new MenuKartScene;
break;
case 19:
self->child = new MenuFigureScene;
break;
case 21:
self->child = new MenuCupScene;
break;
case 27:
self->child = new MenuRoundScene;
break;
case 23:
self->child = new MenuCourseScene;
break;
case 25:
self->child = new MenuCourseScene;
break;
case 34:
self->child = new MenuItemSelectScene;
break;
case 33:
self->child = new MenuItemScene;
break;
case 37:
self->child = new MenuGpPleaseScene;
break;
case 38:
self->child = new MenuTaPleaseScene;
break;
case 39:
self->child = new Menuranking_displayScene;
break;
case 42: self->finished = 1; break;
case 0: case 1: default: break;
}
}
if (lbl_806CFD60 != -1) {
if (lbl_806D17F8) Sprite_AdvanceAnim(lbl_806D17F8, lbl_806D9924);
if (lbl_806D17FC) {
if (lbl_806CFD60 == 0) {
if (!Sprite_AdvanceAnim(lbl_806D17FC, lbl_806D9924)) {
Sprite_SetupAnim(lbl_806D17FC, 0x4C, 1, 0);
fn_8019FF6C(lbl_806D17FC, 1);
++lbl_806CFD60;
}
} else if (lbl_806CFD60 == 1) Sprite_AdvanceAnim(lbl_806D17FC, lbl_806D9924);
}
}
if (lbl_806D1800) {
unsigned char active = Sprite_AdvanceAnim(lbl_806D1800, lbl_806D9924);
if (lbl_806D1808 == 0 && !active) {
Sprite_SetupAnim(lbl_806D1800, 0x1DD, 0, 0);
Sprite_SetAnimParam_p15(lbl_806D1800, 0x1AD4, (short)lbl_806D1804);
fn_801A0550(lbl_806D1800);
Sprite *sprite = lbl_806D1800;
sprite->x = lbl_806D98F8;
sprite->y = lbl_806D98FC;
fn_8019FF6C(lbl_806D1800, 1);
++lbl_806D1808;
}
if (lbl_806D1808 == 2 && !active) {
Sprite_Destroy(lbl_806D1800, 1);
lbl_806D1800 = 0;
lbl_806D1808 = 0;
}
}
if (lbl_806D180C) {
unsigned char active = Sprite_AdvanceAnim(lbl_806D180C, lbl_806D9924);
if (lbl_806D1818 == 0 && !active) {
if (lbl_806D1814 == 13) {
Sprite_SetupAnim(lbl_806D180C, 0x167, 1, 0);
Sprite_SetAnimParam_p15(lbl_806D180C, 0x1D3E, lbl_806D181A);
}
if (lbl_806D1814 == 21) {
if (lbl_806D1819) Sprite_SetupAnim(lbl_806D180C, 0x18E, 1, 0);
else Sprite_SetupAnim(lbl_806D180C, 0x184, 1, 0);
}
fn_8019FF6C(lbl_806D180C, 1);
++lbl_806D1818;
}
if (lbl_806D1818 == 2) {
++lbl_806D1810;
if (lbl_806D1814 == 13 && !active) {
Sprite_SetupAnim(lbl_806D180C, 0x150, 1, 0);
Sprite *sprite = lbl_806D180C;
sprite->x = lbl_806D98E8;
sprite->y = lbl_806D9928;
fn_8019FF6C(lbl_806D180C, 1);
}
if (lbl_806D1814 == 21) {
int frame = lbl_806D1810;
float scale;
float y;
y = lbl_806D98EC + lbl_806D9930 * (float)frame;
scale = lbl_806D992C * (float)frame;
lbl_806D180C->y = y;
lbl_806D180C->scaleY = lbl_806D98E0_p15 + scale;
if (lbl_806D1810 >= 10) ++lbl_806D1818;
}
if (lbl_806D1814 == 27) {
lbl_806D180C->scaleY = lbl_806D9934 * (float)lbl_806D1810;
if (lbl_806D1810 >= 10) ++lbl_806D1818;
}
}
if (lbl_806D1818 == 4 && !active) {
Sprite_Destroy(lbl_806D180C, 1);
lbl_806D180C = 0;
lbl_806D1810 = 0;
lbl_806D1818 = 0;
}
}
fn_801B7EF8();
if (lbl_806D1820) {
int coins = CreditMgr_GetCoinCount(0, lbl_806D1824);
int cost = CreditMgr_GetCoinsPerCredit(lbl_806D1824);
int coinTens = coins / 10;
int coinUnits = coins % 10;
int costTens = cost / 10;
int costUnits = cost % 10;
if (cost != -1) {
if (coinTens != 0) {
*lbl_806D1828 = 0x1D63 + coinTens;
*lbl_806D182C = 0x1D63 + coinUnits;
} else {
*lbl_806D1828 = -1;
*lbl_806D182C = 0x1D63 + coinUnits;
}
if (costTens != 0) {
*lbl_806D1830 = 0x1D63 + costTens;
*lbl_806D1834 = 0x1D63 + costUnits;
} else {
*lbl_806D1830 = 0x1D63 + costUnits;
*lbl_806D1834 = -1;
}
}
}
if (lbl_806D184C > 0) {
lbl_806D1848 += 0.125;
if (lbl_806D1848 >= 1.0f) {
lbl_806D1848 = 1.0f;
lbl_806D184C = 0;
}
}
if (lbl_806D184C < 0) {
lbl_806D1848 -= 0.08333333333333333;
if (lbl_806D1848 <= 0.0f) {
lbl_806D1848 = 0.0f;
lbl_806D184C = 0;
}
}
if (lbl_806D1848 > lbl_806D9890_p15) {
if (lbl_806D1840) Sprite_AdvanceAnim(lbl_806D1840, lbl_806D9924);
if (lbl_806D1844) Sprite_AdvanceAnim(lbl_806D1844, lbl_806D9924);
}
if (lbl_806D184F) {
if (lbl_806D1858_p15 < 5) ++lbl_806D1858_p15;
}
if (lbl_806D1850) {
if (lbl_806D1858_p15 > 0) --lbl_806D1858_p15;
if (lbl_806D1858_p15 == 0) lbl_806D1850 = 0;
}
return -2;
}
#pragma cplusplus reset
C_REGION_BEGIN
#pragma use_lmw_stmw reset
#pragma exceptions reset


/* ==== game/fn_801B8BD8.cpp (0x801b8bd8) ==== */
#pragma exceptions on
#pragma use_lmw_stmw off
C_REGION_END
#pragma cplusplus on
#include "game/FlowScene.h"
struct SpritePairOwner_p14 {
Sprite *sprites[2];
int handles[2];
int resources[2];
float alpha, speed;
SpritePairOwner_p14(int back, int front, int backHandle, int frontHandle, int layer);
~SpritePairOwner_p14();
void Tick();
void Reset();
};
extern "C"{
void SpriteHandle_SetActiveFlag(int, int);
void fn_8011F804(int, float, float);
void fn_801A0004(struct Sprite *);
unsigned char Sprite_AdvanceAnim(struct Sprite *, float);
void SpriteHandle_SetCornerAlpha(int, int);
void SpriteHandle_RecomputeCull(int);
void SpriteHandle_Destroy(int);
void fn_8019FF6C(struct Sprite *, int);
void fn_80121E10(ResCtrl *);
int SpriteHandle_CreateDefault(ResCtrl *, int);
extern const float lbl_806DB9D8, lbl_806DB9DC, lbl_806DB9E0, lbl_806DB9E4;
}
extern "C"{
extern Sprite *lbl_806D17F8, *lbl_806D17FC, *lbl_806D1800, *lbl_806D180C;
extern Sprite *lbl_806D1820, *lbl_806D1840, *lbl_806D1844;
extern Sprite *lbl_80679280[3], *lbl_8067928C[4];
extern unsigned char lbl_806D184F, lbl_806D1850;
extern signed char lbl_806D1858_p14, lbl_806D181C, lbl_806D181D, lbl_806D184D;
extern float lbl_806D1854, lbl_806D1848;
void fn_801A1174(int, int, int, int, int);
void fn_801A10DC(float, float);
void fn_801A1128(float, float);
void fn_801A0FD4(float, float, float, float);
void fn_801A0DF0();
void fn_8011FA98();
}
extern "C"const float lbl_806D9890_p14;
void clFlow::Draw() {
MenuOwnerView *self = (MenuOwnerView *)this;
if (lbl_806D17F8) fn_801A0004(lbl_806D17F8);
if (lbl_806D17FC) fn_801A0004(lbl_806D17FC);
if (lbl_806D1800) fn_801A0004(lbl_806D1800);
if (lbl_806D180C) fn_801A0004(lbl_806D180C);
if (self->child) self->child->Draw();
if (lbl_806D184F || lbl_806D1850) {
fn_801A1174(2, 6, 0, 0, 0);
fn_801A10DC(640.0f, 480.0f);
fn_801A1128(320.0f, 240.0f);
fn_801A0FD4(255.0f, 255.0f, 255.0f, (float)(255 - lbl_806D1858_p14 * 25));
fn_801A0DF0();
fn_801A1174(0x1B12, 6, 0, 0, 0);
fn_801A1128(320.0f, 374.0f + lbl_806D1854);
fn_801A0DF0();
fn_801A1174(0x1B13, 6, 0, 0, 0);
fn_801A1128(320.0f, 366.0f + lbl_806D1854);
fn_801A0DF0();
}
if (lbl_806D181D != -1 && lbl_8067928C[lbl_806D181D]) fn_801A0004(lbl_8067928C[lbl_806D181D]);
if (lbl_806D181C != -1 && lbl_80679280[lbl_806D181C]) fn_801A0004(lbl_80679280[lbl_806D181C]);
if (lbl_806D1820) fn_801A0004(lbl_806D1820);
if (lbl_806D1848 > lbl_806D9890_p14) {
if (lbl_806D1840) { lbl_806D1840->alpha = lbl_806D1848; fn_801A0004(lbl_806D1840); }
if (lbl_806D1844) { lbl_806D1844->alpha = lbl_806D1848; fn_801A0004(lbl_806D1844); }
if (lbl_806D184D == 0) fn_801A1174(0x1875, 5, 0, 0, 0);
else fn_801A1174(0x1875, 5, 0, 0, 0);
fn_801A1128(244.0f, 450.0f);
fn_801A0FD4(1.0f, 1.0f, 1.0f, lbl_806D1848);
fn_801A0DF0();
if (lbl_806D184D == 0) fn_801A1174(0x1874, 5, 0, 0, 0);
else fn_801A1174(0x1874, 5, 0, 0, 0);
fn_801A1128(400.0f, 450.0f);
fn_801A0FD4(1.0f, 1.0f, 1.0f, lbl_806D1848);
fn_801A0DF0();
}
fn_8011FA98();
}
#pragma cplusplus reset
C_REGION_BEGIN
#pragma use_lmw_stmw reset
#pragma exceptions reset


/* ==== game/SetupBgSprites.cpp (0x801b8a80) ==== */
#pragma exceptions on
#pragma use_lmw_stmw off
C_REGION_END
#pragma cplusplus on
extern "C"{
extern int g_gameMode;
extern int lbl_806CFD60;
extern Sprite *lbl_806D17F8;
extern Sprite *lbl_806D17FC;
void Sprite_Destroy(struct Sprite *, int);
}
extern "C"int SetupBgSprites(unsigned char enable) {
if (lbl_806CFD60 >= 0 && enable == 1) {
return 0;
}
if (lbl_806CFD60 == -1 && enable == 0) {
return 0;
}
if (enable) {
lbl_806CFD60 = 0;
switch (g_gameMode) {
case 1:
lbl_806D17F8 = new Sprite(0x199, 1, 0);
break;
case 2:
lbl_806D17F8 = new Sprite(0x198, 1, 0);
break;
case 0:
default:
lbl_806D17F8 = new Sprite(0x197, 1, 0);
break;
}
lbl_806D17FC = new Sprite(0x4B, 1, 0);
} else {
Sprite_Destroy(lbl_806D17F8, 1);
Sprite_Destroy(lbl_806D17FC, 1);
lbl_806CFD60 = -1;
lbl_806D17F8 = 0;
lbl_806D17FC = 0;
}
return 1;
}
#pragma cplusplus reset
C_REGION_BEGIN
#pragma use_lmw_stmw reset
#pragma exceptions reset


/* ==== game/fn_801B89C8.c (0x801b89c8) ==== */
#pragma exceptions on
#pragma use_lmw_stmw off
#pragma cplusplus off
extern struct Sprite *lbl_806D17F8;
extern struct Sprite *lbl_806D17FC;
extern int g_gameMode;
void Sprite_SetupAnim(struct Sprite *, int, int, int);
int fn_801B89C8(unsigned char flag) {
void *sprite = lbl_806D17FC;
if (sprite == 0) {
return 0;
}
if (flag) {
Sprite_SetupAnim(sprite, 0x1E2, 1, 0);
} else {
switch (g_gameMode) {
case 1:
Sprite_SetupAnim(lbl_806D17F8, 0x199, 1, 0);
break;
case 2:
Sprite_SetupAnim(lbl_806D17F8, 0x198, 1, 0);
break;
case 0:
default:
Sprite_SetupAnim(lbl_806D17F8, 0x197, 1, 0);
break;
}
}
return 1;
}
#pragma cplusplus reset
#pragma use_lmw_stmw reset
#pragma exceptions reset


/* ==== game/fn_801B8918.cpp (0x801b8918) ==== */
#pragma exceptions on
#pragma use_lmw_stmw off
C_REGION_END
#pragma cplusplus on
extern "C"{
extern Sprite *lbl_806D1800;
extern int lbl_806D1804;
extern int lbl_806D1808;
extern unsigned char lbl_806D17F3;
extern const float lbl_806D98F8;
extern const float lbl_806D98FC;
void Sprite_SetAnimParam_p11(void *sprite, int id, short value);
void fn_801A0550(struct Sprite *);
void Sprite_Destroy(struct Sprite *, int);
}
static inline void SpriteObj_SetPos(Sprite *sprite, float x, float y) {
sprite->x = x;
sprite->y = y;
}
extern "C"int fn_801B8918(int value) {
if (!lbl_806D17F3) {
return 0;
}
Sprite_Destroy(lbl_806D1800, 1);
lbl_806D1804 = value;
lbl_806D1800 = new Sprite(0xC8, 0, 0);
Sprite_SetAnimParam_p11(lbl_806D1800, 0x1AD4, value);
fn_801A0550(lbl_806D1800);
SpriteObj_SetPos(lbl_806D1800, lbl_806D98F8, lbl_806D98FC);
lbl_806D1808 = 0;
return 1;
}
#pragma cplusplus reset
C_REGION_BEGIN
#pragma use_lmw_stmw reset
#pragma exceptions reset


/* ==== game/fn_801B8874.c (0x801b8874) ==== */
#pragma exceptions on
#pragma use_lmw_stmw off
#pragma cplusplus off
extern struct Sprite *lbl_806D1800;
extern int lbl_806D1804;
extern int lbl_806D1808;
extern unsigned char lbl_806D17F3;
void Sprite_SetupAnim(struct Sprite *, int, int, int);
extern void Sprite_SetAnimParam_p10(void *sprite, int id, int value);
void fn_801A0550(struct Sprite *);
void fn_8019FF6C(struct Sprite *, int);
void Sprite_Destroy(struct Sprite *, int);
extern void *Alloc(int size);
extern const float lbl_806D98F8;
extern const float lbl_806D98FC;
static inline void SpriteObj_SetPos_p10(struct Sprite *sprite, float x, float y) {
sprite->x = x;
sprite->y = y;
}
extern void Sprite_InitWithAnim(void *sprite, int anim, int loop, int arg);
int fn_801B8874(int value) {
struct Sprite *sprite = lbl_806D1800;
if (sprite == 0) {
return 0;
}
if (lbl_806D1808 != 1) {
return 0;
}
lbl_806D1804 = value;
Sprite_SetupAnim(sprite, 0x1DD, 0, 0);
Sprite_SetAnimParam_p10(lbl_806D1800, 0x1AD4, (short)value);
fn_801A0550(lbl_806D1800);
SpriteObj_SetPos_p10(lbl_806D1800, lbl_806D98F8, lbl_806D98FC);
fn_8019FF6C(lbl_806D1800, 1);
return 1;
}
#pragma cplusplus reset
#pragma use_lmw_stmw reset
#pragma exceptions reset


/* ==== game/fn_801B87D8.c (0x801b87d8) ==== */
#pragma exceptions on
#pragma use_lmw_stmw off
#pragma cplusplus off
extern struct Sprite *lbl_806D1800;
extern int lbl_806D1804;
extern int lbl_806D1808;
extern unsigned char lbl_806D17F3;
void Sprite_SetupAnim(struct Sprite *, int, int, int);
extern void Sprite_SetAnimParam_p9(void *sprite, int id, int value);
void fn_801A0550(struct Sprite *);
void fn_8019FF6C(struct Sprite *, int);
void Sprite_Destroy(struct Sprite *, int);
extern void *Alloc(int size);
extern const float lbl_806D98F8;
extern const float lbl_806D98FC;
static inline void SpriteObj_SetPos_p9(struct Sprite *sprite, float x, float y) {
sprite->x = x;
sprite->y = y;
}
extern void Sprite_InitWithAnim(void *sprite, int anim, int loop, int arg);
int fn_801B87D8(void) {
struct Sprite *sprite = lbl_806D1800;
if (sprite == 0) {
return 0;
}
if (lbl_806D1808 != 1) {
return 0;
}
Sprite_SetupAnim(sprite, 0xC7, 0, 0);
Sprite_SetAnimParam_p9(lbl_806D1800, 0x1AD4, (short)lbl_806D1804);
fn_801A0550(lbl_806D1800);
SpriteObj_SetPos_p9(lbl_806D1800, lbl_806D98F8, lbl_806D98FC);
fn_8019FF6C(lbl_806D1800, 0);
lbl_806D1808 = 2;
return 1;
}
#pragma cplusplus reset
#pragma use_lmw_stmw reset
#pragma exceptions reset


/* ==== game/fn_801B87B0.c (0x801b87b0) ==== */
#pragma exceptions on
#pragma use_lmw_stmw off
#pragma cplusplus off
extern struct Sprite *lbl_806D1800;
extern int lbl_806D1808;
int fn_801B87B0(void) {
if (lbl_806D1800 != 0) {
return 1;
}
return lbl_806D1808 != 0;
}
#pragma cplusplus reset
#pragma use_lmw_stmw reset
#pragma exceptions reset


/* ==== game/fn_801B85DC.cpp (0x801b85dc) ==== */
#pragma exceptions on
#pragma use_lmw_stmw off
C_REGION_END
#pragma cplusplus on
extern "C"{
extern Sprite *lbl_806D180C;
extern int lbl_806D1810;
extern int lbl_806D1814;
extern unsigned char lbl_806D1818_p7;
extern unsigned char lbl_806D1819;
extern short lbl_806D181A;
void Sprite_SetAnimParam_p7(Sprite *sprite, short id, short value);
void fn_8019FF6C(struct Sprite *, int);
int fn_801B85DC(int kind, unsigned char alt, short param);
}
int fn_801B85DC(int kind, unsigned char alt, short param)
{
if (lbl_806D180C != 0) {
return 0;
}
lbl_806D1810 = 0;
lbl_806D1814 = kind;
lbl_806D1819 = alt;
lbl_806D181A = param;
if (kind == 0x1B) {
if (alt) {
lbl_806D180C = new Sprite(0x18E, 1, 0);
} else {
lbl_806D180C = new Sprite(0x184, 1, 0);
}
lbl_806D180C->SetPos(320.0f, 210.0f);
lbl_806D180C->SetScaleY(0.0f);
fn_8019FF6C(lbl_806D180C, 1);
lbl_806D1818_p7 = 2;
return 1;
}
if (kind == 0xD) {
Sprite *s = new Sprite(0x1C, 1, 0);
lbl_806D180C = s;
Sprite_SetAnimParam_p7(s, 0x1D3E, param);
lbl_806D180C->SetPos(320.0f, 348.0f);
}
if (kind == 0x15) {
if (alt) {
lbl_806D180C = new Sprite(0x18E, 1, 0);
} else {
lbl_806D180C = new Sprite(0x184, 1, 0);
}
lbl_806D180C->SetPos(320.0f, 191.0f);
}
lbl_806D1818_p7 = 0;
return 1;
}
#pragma cplusplus reset
C_REGION_BEGIN
#pragma use_lmw_stmw reset
#pragma exceptions reset


/* ==== game/fn_801B8540.c (0x801b8540) ==== */
#pragma exceptions on
#pragma use_lmw_stmw off
#pragma cplusplus off
extern struct Sprite *lbl_806D180C;
extern int lbl_806D1810;
extern int lbl_806D1814;
extern signed char lbl_806D1818;
void Sprite_SetupAnim(struct Sprite *, int, int, int);
extern void Sprite_SetAnimParam_p6(void *sprite, int id, int value);
void fn_801A0550(struct Sprite *);
int fn_801B8540(int value) {
void *sprite = lbl_806D180C;
if (sprite == 0) {
return 0;
}
if (lbl_806D1818 != 1) {
return 0;
}
lbl_806D1810 = 0;
lbl_806D1818 = 2;
if (lbl_806D1814 == 0xD) {
Sprite_SetupAnim(sprite, 0x1A, 0, 0);
Sprite_SetAnimParam_p6(lbl_806D180C, 0x1D3E, value);
fn_801A0550(lbl_806D180C);
}
return 1;
}
#pragma cplusplus reset
#pragma use_lmw_stmw reset
#pragma exceptions reset


/* ==== game/fn_801B84B4.c (0x801b84b4) ==== */
#pragma exceptions on
#pragma use_lmw_stmw off
#pragma cplusplus off
extern struct Sprite *lbl_806D180C;
extern signed char lbl_806D1818;
extern unsigned char lbl_806D1819;
void Sprite_SetupAnim(struct Sprite *, int, int, int);
extern void Sprite_SetAnimParam_p5(void *sprite, int id, int value);
void fn_801A0550(struct Sprite *);
void fn_8019FF6C(struct Sprite *, int);
int fn_801B84B4(int value) {
void *sprite = lbl_806D180C;
if (sprite == 0) {
return 0;
}
if (lbl_806D1818 != 1) {
return 0;
}
Sprite_SetupAnim(sprite, 0x167, 0, 0);
Sprite_SetAnimParam_p5(lbl_806D180C, 0x1D3E, value);
fn_801A0550(lbl_806D180C);
fn_8019FF6C(lbl_806D180C, 1);
return 1;
}
#pragma cplusplus reset
#pragma use_lmw_stmw reset
#pragma exceptions reset


/* ==== game/fn_801B8434.c (0x801b8434) ==== */
#pragma exceptions on
#pragma use_lmw_stmw off
#pragma cplusplus off
extern struct Sprite *lbl_806D180C;
extern signed char lbl_806D1818;
extern unsigned char lbl_806D1819;
void Sprite_SetupAnim(struct Sprite *, int, int, int);
extern void Sprite_SetAnimParam_p4(void *sprite, int id, int value);
void fn_801A0550(struct Sprite *);
void fn_8019FF6C(struct Sprite *, int);
int fn_801B8434(void) {
void *sprite = lbl_806D180C;
if (sprite == 0) {
return 0;
}
if (lbl_806D1818 != 3) {
return 0;
}
if (lbl_806D1819) {
Sprite_SetupAnim(sprite, 0x39, 1, 0);
} else {
Sprite_SetupAnim(sprite, 0x37, 1, 0);
}
lbl_806D1818 = 4;
return 1;
}
#pragma cplusplus reset
#pragma use_lmw_stmw reset
#pragma exceptions reset


/* ==== game/fn_801B8398.c (0x801b8398) ==== */
#pragma exceptions on
#pragma use_lmw_stmw off
#pragma cplusplus off
extern struct Sprite *lbl_806D180C;
extern signed char lbl_806D1818;
extern unsigned char lbl_806D1819;
void Sprite_SetupAnim(struct Sprite *, int, int, int);
extern void Sprite_SetAnimParam_p3(void *sprite, int id, int value);
void fn_801A0550(struct Sprite *);
void fn_8019FF6C(struct Sprite *, int);
int fn_801B8398(int value) {
void *sprite = lbl_806D180C;
if (sprite == 0) {
return 0;
}
if (lbl_806D1818 <= 1) {
Sprite_SetupAnim(sprite, 0x1B, 0, 0);
Sprite_SetAnimParam_p3(lbl_806D180C, 0x1D3E, value);
fn_801A0550(lbl_806D180C);
} else {
Sprite_SetupAnim(sprite, 0x13, 1, 0);
}
lbl_806D1818 = 4;
return 1;
}
#pragma cplusplus reset
#pragma use_lmw_stmw reset
#pragma exceptions reset


/* ==== game/InitBGM.c (0x801b833c) ==== */
#pragma exceptions on
#pragma use_lmw_stmw off
#pragma cplusplus off
extern unsigned char lbl_806D17F4;
extern void fn_801908F0(void);
extern void ClSound_PlayBgmStream(int stream, int flag);
extern unsigned char fn_801932F8(void);
extern void clStream_setVolume(int stream, unsigned char vol);

#pragma exceptions on

int InitBGM(void) {
if (lbl_806D17F4 != 0) {
return 0;
}
fn_801908F0();
ClSound_PlayBgmStream(1, 0);
clStream_setVolume(1, fn_801932F8());
lbl_806D17F4 = 1;
return 1;
}

#pragma exceptions reset
#pragma cplusplus reset
#pragma use_lmw_stmw reset
#pragma exceptions reset


/* ==== game/SetScreenBrightness.c (0x801b8154) ==== */
#pragma exceptions on
#pragma use_lmw_stmw off
#pragma cplusplus off
extern float lbl_806D9890, lbl_806D98B0, lbl_806D98B4, lbl_806D98B8, lbl_806D9898_p1, lbl_806D98BC, lbl_806D98C0, lbl_806D98C4, lbl_806D98C8, lbl_806D98CC, lbl_806D98D0, lbl_806D98D4, lbl_806D98D8, lbl_806D98DC, lbl_806D98E0, lbl_806D98E4;
extern signed char SetScreenBrightness_bss_806D184E, lbl_806D181C, lbl_806D181D, lbl_806D181E;
extern float lbl_806D1838, lbl_806D183C;
extern void SoundMgr_Play(int);

#pragma exceptions on

int SetScreenBrightness(float value) {
unsigned char crossed;
if (lbl_806D98B0 <= value) return 0;
if (value < 0.0f || lbl_806D98B4 < value) SetScreenBrightness_bss_806D184E = 6;
if (value < 0.0f) {
lbl_806D181C = -1;
lbl_806D181D = -1;
lbl_806D181E = -1;
lbl_806D1838 = lbl_806D98B8;
lbl_806D183C = lbl_806D98B8;
return 1;
}
crossed = 0;
switch (SetScreenBrightness_bss_806D184E) {
case 6:
if (lbl_806D9898_p1 >= value && value >= lbl_806D98BC) crossed = 1;
break;
case 5:
if (lbl_806D98C0 >= value && value >= lbl_806D98C4) crossed = 1;
break;
case 4:
if (lbl_806D98C8 >= value && value >= lbl_806D98CC) crossed = 1;
break;
case 3:
if (lbl_806D98D0 >= value && value >= lbl_806D98D4) crossed = 1;
break;
case 2:
if (lbl_806D98D8 >= value && value >= lbl_806D98DC) crossed = 1;
break;
case 1:
if (lbl_806D98E0 >= value && value >= lbl_806D98E4) crossed = 1;
break;
}
if (crossed) {
SoundMgr_Play(3);
--SetScreenBrightness_bss_806D184E;
}
lbl_806D183C = value;
return 1;
}

#pragma exceptions reset
#pragma cplusplus reset
#pragma use_lmw_stmw reset
#pragma exceptions reset


/* ==== game/fn_801B7EF8.c (0x801b7ef8) ==== */
#pragma exceptions on
#pragma use_lmw_stmw off
#pragma cplusplus off
typedef struct CountdownSprites {
void *digits[3];
void *transitions[4];
unsigned short *glyphs[5];
} CountdownSprites;
extern const float lbl_806D9898;
extern const double lbl_806D98A0;
extern signed char lbl_806D181C, lbl_806D181D, lbl_806D181E;
extern float lbl_806D1838, lbl_806D183C;
extern double modf(double, double *);
extern void Sprite_SetAnimTime(void *, float);

#pragma exceptions on

int fn_801B7EF8(void) {
double integral;
double phase;
int digit;
if (lbl_806D183C < 0.0f) return 0;
if (lbl_806D1838 != lbl_806D183C) {
digit = (int)lbl_806D183C;
if ((float)digit >= 10.0f) {
lbl_806D181C = 0;
*lbl_8067929C[1] = 0x1842 + digit / 10;
*lbl_8067929C[0] = 0x1842 + digit % 10;
} else if ((float)digit >= lbl_806D9898) {
lbl_806D181C = 1;
*lbl_8067929C[2] = 0x1842 + digit % 10;
} else {
lbl_806D181C = 2;
*lbl_8067929C[4] = 0x184C + digit % 10;
}
phase = modf(lbl_806D183C, &integral);
if ((signed char)integral != lbl_806D181E) {
if ((signed char)integral >= 6) {
if (lbl_806D181E < -1) lbl_806D181D = 0;
else lbl_806D181D = 1;
} else {
if (lbl_806D181E >= 6) lbl_806D181D = 2;
else lbl_806D181D = 3;
}
lbl_806D181E = (signed char)integral;
}
phase = lbl_806D98A0 - phase;
Sprite_SetAnimTime(lbl_80679280[lbl_806D181C], (float)phase);
Sprite_SetAnimTime(lbl_8067928C[lbl_806D181D], (float)phase);
lbl_806D1838 = lbl_806D183C;
}
return 1;
}

#pragma exceptions reset
#pragma cplusplus reset
#pragma use_lmw_stmw reset
#pragma exceptions reset


C_REGION_END

#pragma use_lmw_stmw on
#include "game/SpritePairOwner.h"

extern "C" {
extern Sprite *lbl_806D1820;
extern int lbl_806D1824;
extern short *lbl_806D1828, *lbl_806D182C, *lbl_806D1830, *lbl_806D1834;
extern const float lbl_806D9888, lbl_806D988C;
int CreditMgr_GetCoinCount(int, int);
int CreditMgr_GetCoinsPerCredit(int);
short *fn_801A0310(Sprite *, int);
void Sprite_SetAnimParam(Sprite *, int, int);
void Sprite_Destroy(struct Sprite *, int);
}

static inline void SetPosition(Sprite *sprite, float x, float y) {
    sprite->x = x;
    sprite->y = y;
}

extern "C" void fn_801B7CD0(int player) {
    if (player != -1 && lbl_806D1820 != 0) return;
    if (player == -1 && lbl_806D1820 == 0) return;
    if (player != -1) {
        int coins = CreditMgr_GetCoinCount(0, player);
        int cost = CreditMgr_GetCoinsPerCredit(player);
        lbl_806D1824 = player;
        int coinsTens = coins / 10;
        int coinsUnits = coins % 10;
        int costTens = cost / 10;
        int costUnits = cost % 10;
        lbl_806D1820 = new Sprite(0x17E, 1, 0);
        lbl_806D1828 = fn_801A0310(lbl_806D1820, 0x1D63);
        lbl_806D182C = fn_801A0310(lbl_806D1820, 0x1D64);
        lbl_806D1830 = fn_801A0310(lbl_806D1820, 0x1D65);
        lbl_806D1834 = fn_801A0310(lbl_806D1820, 0x1D66);
        SetPosition(lbl_806D1820, lbl_806D9888, lbl_806D988C);
        fn_8019FF6C(lbl_806D1820, 1);
        lbl_806D1820->layer = 7;
        if (cost != -1) {
            if (coinsTens != 0) {
                *lbl_806D1828 = coinsTens + 0x1D63;
                *lbl_806D182C = coinsUnits + 0x1D63;
            } else {
                *lbl_806D1828 = -1;
                *lbl_806D182C = coinsUnits + 0x1D63;
            }
            if (costTens != 0) {
                *lbl_806D1830 = costTens + 0x1D63;
                *lbl_806D1834 = costUnits + 0x1D63;
            } else {
                *lbl_806D1830 = costUnits + 0x1D63;
                *lbl_806D1834 = -1;
            }
        } else {
            Sprite_SetAnimParam(lbl_806D1820, 0x1D62, 0x1D6D);
            *lbl_806D1828 = -1;
            *lbl_806D182C = -1;
            *lbl_806D1830 = -1;
            *lbl_806D1834 = -1;
        }
    } else {
        Sprite_Destroy(lbl_806D1820, 1);
        lbl_806D1820 = 0;
    }
}
#pragma use_lmw_stmw reset

#pragma cplusplus off
extern void SoundMgr_Play(int);

void fn_801B7CAC(void) {
    SoundMgr_Play(5);
}

#pragma cplusplus reset

#pragma cplusplus off
extern void SoundMgr_Play(int);

#pragma exceptions on
void PlayCursorMoveSE(void) {
    SoundMgr_Play(6);
}
#pragma exceptions reset

#pragma cplusplus reset

#pragma cplusplus off
extern void SoundMgr_Play(int);

void fn_801B7C64(void) {
    SoundMgr_Play(8);
}

#pragma cplusplus reset

#pragma cplusplus off
extern void SoundMgr_Play(int);

void fn_801B7C40(void) {
    SoundMgr_Play(9);
}

#pragma cplusplus reset

#pragma cplusplus off
extern void SoundMgr_Play(int);

void fn_801B7C1C(void) {
    SoundMgr_Play(8);
}

#pragma cplusplus reset

#pragma cplusplus off
/* Plays the course-name voice for a course index. */
void SoundMgr_Play(int id);
int isJapanese(void);

void fn_801B7B64(unsigned int course) {
    int id;

    switch (course) {
    case 1:
        id = 0xEC;
        break;
    case 2:
        id = 0x101;
        break;
    case 3:
        id = 0x116;
        break;
    case 4:
        id = 0x12B;
        break;
    case 5:
        id = 0x141;
        break;
    case 6:
        id = 0x156;
        break;
    case 7:
        id = 0x16B;
        break;
    case 8:
        id = 0x180;
        break;
    case 9:
        id = 0x195;
        break;
    case 10:
        if (isJapanese() == 0) {
            id = 0x1AA;
        } else {
            id = 0x1BF;
        }
        break;
    case 11:
        id = 0x1C0;
        break;
    case 12:
        id = 0x1D5;
        break;
    case 0:
    default:
        id = 0xD7;
        break;
    }
    SoundMgr_Play(id);
}

#pragma cplusplus reset

#pragma exceptions off
#pragma cplusplus off
extern unsigned char lbl_806D184F;
extern unsigned char lbl_806D1850;
extern float lbl_806D1854;
extern unsigned char lbl_806D1858;

void StartScreenFade(float duration) {
    if (lbl_806D184F == 0) {
        lbl_806D184F = 1;
        lbl_806D1850 = 0;
        lbl_806D1854 = duration;
    }
}

void fn_801B7B04(unsigned char reset) {
    if (reset) {
        lbl_806D184F = 0;
        lbl_806D1850 = 0;
        lbl_806D1858 = 0;
        return;
    }
    if (lbl_806D184F == 1) {
        lbl_806D184F = 0;
        lbl_806D1850 = 1;
    }
}


#pragma cplusplus reset
#pragma exceptions reset
