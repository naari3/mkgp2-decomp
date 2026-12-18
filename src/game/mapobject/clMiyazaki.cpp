/* Original console TU: 0x8017CE1C..0x8017FF10.
 * Deferred generation uses reverse source order. The namespaces retain the
 * existing external type views; per-TU ABI bridges keep the public symbols.
 * clMiyazaki owns its compiler-emitted vtable, base list and RTTI records.
 */
#include "game/FlowScene.h"
#include "game/types/PlayerData.h"
#include "game/mapobject/mapobject17b_debug_private.h"
#include "dolphin/dvd.h"

#include "game/types/Vec3f.h"
#define strlen MiyazakiStringLength
#include "game/miyazakiconsole/miyazakiconsole.h"
#undef strlen
#include "game/miyazakiconsole/fn_8017EC90_private.h"

#include "game/miyazakiconsole/console_update_private.h"
#include "game/types/clJobRunner.h"
#include "game/types/clSceneInterface.h"
/* The menu input singleton is only constructed here: its destructors and
 * tables are clMenuInput.cpp's (no weak copies in this unit). */
#define CLMENUINPUT_DTOR_DEFINED
#define TESINGLETON_DTOR_SPECIALIZED
#include "game/types/clMenuInput.h"

/* The console's zero data (.sbss 0x806D15F8..0x806D1650, .bss
 * 0x80677D00..0x80677D18), in address order. */
int g_miyazakiExitRequest;
/* The scene the debug menu started, 0 while the menu shows. */
clSceneInterface *g_miyazakiScene;
int g_miyazakiCloseHoldFrames;
int g_miyazakiFxCount;
int g_miyazakiFxBank;
unsigned char g_miyazakiSoundParamLine;
int g_miyazakiVoiceCharacter;
unsigned int g_miyazakiViewerMode;
MapDebugCamera *g_miyazakiViewerCamera;
float g_miyazakiViewerRoll;
clNormal3D *g_miyazakiViewerModel;
float lbl_806D1624;
int g_miyazakiViewerTool;
int g_miyazakiViewerPopupKind;
int g_miyazakiViewerFilter;
int g_miyazakiAccelHeldFrames;
int g_miyazakiBrakeHeldFrames;
clPathNode *g_miyazakiPathHead;
clPathNode *g_miyazakiPathCurrent;
int g_miyazakiDemoMenuLevel;
int g_miyazakiDemoSelection;
Vec3f g_miyazakiViewerEye;
Vec3f g_miyazakiViewerDir;

struct clMiyazaki : clJobRunner {
    int unused;
    inline clMiyazaki(const char *);
    virtual int Update();
    virtual void Draw();
    virtual ~clMiyazaki();
    void PrintPool(const char *format);
};
namespace create_view {
struct ConsoleDisplay {
    unsigned char active;
    void Enable() { active=1; }
};
extern "C++" {
extern const char lbl_80376220[];
extern int g_dbgMenuX, g_dbgMenuY;
void DbgConsole_Init();
Menu *DbgMenu_Push(const char *);
void DbgMenu_SetCallback(Menu *, void *);
void DbgMenu_AddItem(Menu *, const char *);
void clMiyazaki_MenuCallback();
ConsoleDisplay *PcbLink_GetInstance();
}

}
extern "C++" clMiyazaki *clMiyazaki_Create() {
    const char *s=create_view::lbl_80376220;
    return new clMiyazaki(s);
}
clMiyazaki::clMiyazaki(const char *s) {
        using namespace create_view;
        g_miyazakiExitRequest=0;
        g_miyazakiScene=0;
        g_miyazakiCloseHoldFrames=0;
        create_view::DbgConsole_Init();
        create_view::g_dbgMenuX=0;
        create_view::g_dbgMenuY=5;
        Menu *menu=create_view::DbgMenu_Push(s+0xb68);
        create_view::DbgMenu_SetCallback(menu,(void *)create_view::clMiyazaki_MenuCallback);
        create_view::DbgMenu_AddItem(menu,s+0xb74);
        create_view::DbgMenu_AddItem(menu,s+0xb84);
        create_view::DbgMenu_AddItem(menu,s+0xb94);
        create_view::DbgMenu_AddItem(menu,s+0x7d0);
        create_view::DbgMenu_AddItem(menu,s+0xba8);
        create_view::DbgMenu_AddItem(menu,"Exit");
        if (GetInput()==0) new clMenuInput;
        if (GetInput()!=0) {
            InputState *in=GetInput();
            in->enabled=1;
            in->held=0;
            in->edge=0;
        }
        create_view::PcbLink_GetInstance()->Enable();
    }

namespace view11 {
extern "C++" {
extern char __vt__10clMiyazaki[];
void PcbLink_Destroy(void);
void DbgMenu_CloseAll(void);
void DbgConsole_Free(void);

void MemoryManager_TimedFree(void *p);
}

}
clMiyazaki::~clMiyazaki() {
    using namespace view11;
    view11::PcbLink_Destroy();
    if (g_miyazakiScene != 0) {
        g_miyazakiScene->Destroy();
        g_miyazakiScene = 0;
    }
    view11::DbgMenu_CloseAll();
    view11::DbgConsole_Free();
    delete teSingleton<clMenuInput>::ms_instance;
    teSingleton<clMenuInput>::ms_instance = 0;
}

namespace view10 {

extern "C++" {
void DbgConsole_Clear();
void CGameCoin_ProcessInput(InputState *);
void *GetInputManager();
clInputInterface *InputMgr_GetPlayer(void *, int);
extern unsigned char g_dbgMenuActive;
void clMnLabelManager_Free();
void clMnLabelManager_Update();
void *PcbLink_GetInstance();
void StatusOutput_Update(void *);
void clCSSceneAttract_DebugPrint();
void DbgMenu_Update();
}

}
int clMiyazaki::Update() {
 using namespace view10;

    view10::DbgConsole_Clear();
    if (GetInput() != 0) view10::CGameCoin_ProcessInput(GetInput());
    if (g_miyazakiScene != 0) {
        unsigned char close = 0;
        if (view10::InputMgr_GetPlayer(view10::GetInputManager(), 0)->IsHeld(0x400)) {
            if (++g_miyazakiCloseHoldFrames >= 60) close = 1;
        } else {
            g_miyazakiCloseHoldFrames = 0;
        }
        if (g_miyazakiScene->done != 0 || close) {
            g_miyazakiScene->Destroy();
            g_miyazakiScene = 0;
            view10::clMnLabelManager_Free();
            if (view10::g_dbgMenuActive != 1) view10::g_dbgMenuActive = 1;
        } else {
            view10::clMnLabelManager_Update();
            g_miyazakiScene->Update();
            view10::StatusOutput_Update(view10::PcbLink_GetInstance());
        }
        view10::clCSSceneAttract_DebugPrint();
    } else {
        view10::DbgMenu_Update();
    }
    if (g_miyazakiExitRequest != 0) {
        switch (g_miyazakiExitRequest) {
        case 1:
            return -4;
        }
    }
    return -2;
}
namespace view9 {
extern "C++" {
void clMnLabelManager_Draw(void);
void SpriteHandle_DrawAllLayersThunk2(void);
void DbgMenu_DrawAll(void);
void DbgConsole_Flush(void);
void HSD_StateInvalidate(int);
}

}
void clMiyazaki::Draw() {
 using namespace view9;

    if (g_miyazakiScene != 0) {
        view9::clMnLabelManager_Draw();
        g_miyazakiScene->Draw();
    }
    view9::SpriteHandle_DrawAllLayersThunk2();
    view9::DbgMenu_DrawAll();
    if (g_miyazakiScene == 0) {
        view9::DbgConsole_Flush();
    }
    HSD_StateInvalidate(0x7F);
}
namespace view8 {
extern "C++" {
extern const char lbl_80376220[];
extern "C" const char *g_miyazakiSoundBankNames[9];
extern unsigned char g_miyazakiSoundVolume, g_miyazakiViewerDrawNormals, lbl_806CFB85;
extern unsigned short g_miyazakiSoundPitch;
extern int g_characterId;
extern PlayerData g_playerData;
int sprintf(char *, const char *, ...);
char *strstr(const char *,const char *);
Menu *DbgMenu_OpenPopup(const char *,unsigned char);
Menu *DbgMenu_Push(const char *);
void DbgMenu_AddItem(Menu *,const char *);
void Clear__4MenuFv(Menu *);
void DbgMenu_SetCallback(Menu *,void *);
void MiyazakiConsole_OnNumberMenu();
void MiyazakiConsole_FxPlayerMenu();
void MapDebug_OnFileMenu();
void MiyazakiConsole_OnCharacterMenu();
void MiyazakiConsole_OpenVoicePlayer(unsigned int);
void DMAChannelManager_Init();
void PlayerData_Reset(void *,int);
}
/* Plain static helpers defined further down, each next to the handler it
 * installs: the deferred compile generates them there (their strings land
 * in the pool at that point) and still inlines them here. */
static void OpenCharacterConsole(const char *s,unsigned int sub,Menu *&m);
/* The three sub-menu builders are inline helpers with their own Menu*
 * locals: as caller locals (one shared `menu`) the allocator numbered them
 * below the loop temps and swapped r29/r30/r31 (regfix diag, 11-09). */
static void CreateNumberMenu(const char *name);
static void AddFxIdItem(Menu *menu,char *title,unsigned int id);
static inline void CreateBankMenu(const char *name) {
    Menu *m=DbgMenu_OpenPopup(name,1);
    if (m!=0) {
        for (int i=0;i<9;i++) DbgMenu_AddItem(m,g_miyazakiSoundBankNames[i]);
    }
}
static inline void AddSoundKinds(Menu *m,const char *s) {
    DbgMenu_AddItem(m,"MARIO");
    DbgMenu_AddItem(m,"LUIGI");
    DbgMenu_AddItem(m,"WARIO");
    DbgMenu_AddItem(m,"PEACH");
    DbgMenu_AddItem(m,"KOOPA");
    DbgMenu_AddItem(m,"KINOPIO");
    DbgMenu_AddItem(m,"DONKEY");
    DbgMenu_AddItem(m,"YOSHI");
    DbgMenu_AddItem(m,"PACMAN");
    DbgMenu_AddItem(m,s+0xb50);
    DbgMenu_AddItem(m,"MONSTER");
}
static inline void CreateSoundKindMenu(const char *s) {
    Menu *m=DbgMenu_OpenPopup(s+0xb40,1);
    if (m!=0) AddSoundKinds(m,s);
}
static inline bool ListStreamFiles(Menu *&m,const char *s) {
    m=DbgMenu_Push(s+0x7d0);
    if (m==0) return false;
    DbgMenu_SetCallback(m,(void *)MapDebug_OnFileMenu);
    Clear__4MenuFv(m);
    DVDDir dir;
    DVDDirEntry entry;
    if (DVDOpenDir("/",&dir)!=1) return true;
    while (DVDReadDir(&dir,&entry)!=0) {
        if (entry.isDir==0) {
            int filter=g_miyazakiViewerFilter;
            if (filter!=0) {
                if (filter<=26) {
                    signed char upper=(signed char)(filter+64);
                    signed char lower=(signed char)(filter+96);
                    signed char first=entry.name[0];
                    if (first!=upper && first!=lower) continue;
                } else if (filter<=36) {
                    if (entry.name[0]!=(signed char)(filter+21)) continue;
                }
            }
            if (strstr(entry.name,".dat")!=0) DbgMenu_AddItem(m,entry.name);
        }
    }
    DVDCloseDir(&dir);
    return true;
}
extern "C++" int clMiyazaki_MenuCallback(unsigned int msg,void *,int cursor,int,unsigned int sub) {
    const char *s=lbl_80376220;
    unsigned int id;
    Menu *menu;
    switch(msg) {
    case 0:
        switch(sub) {
        case 1:
            switch(cursor) {
            case 0: {
                CreateBankMenu(s+0x5d8);
                break;
            }
            case 1: {
                CreateSoundKindMenu(s);
                break;
            }
            case 2: {
                CreateNumberMenu(s+0x978);
                break;
            }
            case 3: {
                Menu *m=DbgMenu_OpenPopup(s+0xb5c,1);
                if (m!=0) {
                    DbgMenu_AddItem(m,"Front");
                    DbgMenu_AddItem(m,"Top");
                }
                break;
            }
            case 4: {
                CreateSoundKindMenu(s);
                break;
            }
            default: g_miyazakiExitRequest=1; break;
            }
            break;
        }
        return 0;
    case 11:
        g_miyazakiExitRequest=1;
        return 0;
    case 1:
        switch(cursor) {
        case 0:
            if (sub<9) {
                char title[48];
                g_miyazakiFxBank=sub;
                g_miyazakiFxCount=0;
                sprintf(title,s+0xb30,g_miyazakiSoundBankNames[sub]);
                menu=DbgMenu_Push(title);
                DbgMenu_SetCallback(menu,(void *)MiyazakiConsole_FxPlayerMenu);
                if (menu!=0) {
                    const unsigned int *range=(const unsigned int *)(s+0x4c8);
                    for (id=range[g_miyazakiFxBank*2];id<=range[g_miyazakiFxBank*2+1];id++) {
                        AddFxIdItem(menu,title,id);
                        g_miyazakiFxCount++;
                    }
                }
                g_miyazakiSoundVolume=0x7f;
                g_miyazakiSoundPitch=0x2000;
                g_miyazakiSoundParamLine=0;
            }
            break;
        case 1:
            MiyazakiConsole_OpenVoicePlayer(sub);
            break;
        case 3:
            g_miyazakiViewerMode=sub;
            lbl_806D1624=1.0f;
            g_miyazakiViewerDrawNormals=1;
            g_miyazakiViewerTool=0;
            lbl_806CFB85=1;
            g_miyazakiViewerFilter=0;
            g_miyazakiAccelHeldFrames=0;
            g_miyazakiBrakeHeldFrames=0;
            {
                Menu *streamMenu;
                if (ListStreamFiles(streamMenu,s)) DMAChannelManager_Init();
            }
            break;
        case 4:
            OpenCharacterConsole(s,sub,menu);
            break;
        }
        return 0;
    case 3: return 0;
    case 4: return 0;
    case 2: return 0;
    }
    return 0;
}

}

namespace view7 {
extern "C++" int MiyazakiConsole_VoicePlayerMenu(int, void *, int, int, unsigned int);
extern "C++" {
extern unsigned int g_miyazakiFxHandle;
extern unsigned char g_miyazakiSoundVolume;
extern unsigned short g_miyazakiSoundPitch;
extern int g_dbgMenuX, g_dbgMenuY;
extern Menu *g_dbgMenuTop;
void ClSound_Stop(unsigned int);
void SoundMgr_Play(unsigned int);
void ClSound_SetVolume(unsigned int, unsigned char);
void ClSound_SetPitch(unsigned int, unsigned short);
unsigned char ClSound_GetDefaultVolume(int);
void DbgMenu_Pop();
void ClSound_StopAll();
void DbgConsole_Printf(int, int, const char *, ...);
}
// Console parameter tables and menu labels share the original section base.
// Integer sound ID tables and float curves are data, with no layout fillers.

extern "C++" const ConsoleParameters lbl_80376220 = {
    {96, 255, 0, 200, 64, 0, 0, 96, 255, 0, 96, 255, 0, 96, 255, 0, 96, 255, 0, 96, 255, 0, 96, 255, 0, 96, 255, 0, 96, 255, 0, 96, 255, 0, 96, 255, 0, 96, 255, 0, 96, 255},
    {
        1.0f, 0.699999988079071f, 0.8999999761581421f, 0.0f, 0.0f, 500.0f, 66.66667175292969f,
        1000.0f, 66.66667175292969f, 2000.0f, 66.66667175292969f, 3000.0f, 66.66667175292969f, 4000.0f,
        66.66667175292969f, 5000.0f, 66.66667175292969f, 0.0f, 0.0f, 500.0f, 66.66667175292969f,
        1000.0f, 66.66667175292969f, 2000.0f, 66.66667175292969f, 3000.0f, 66.66667175292969f, 4000.0f,
        66.66667175292969f, 5000.0f, 66.66667175292969f, 0.0f, 0.0f, 500.0f, 66.66667175292969f,
        1000.0f, 66.66667175292969f, 2000.0f, 66.66667175292969f, 3000.0f, 66.66667175292969f, 4000.0f,
        66.66667175292969f, 5000.0f, 66.66667175292969f, 0.0f, 0.0f, 500.0f, 66.66667175292969f,
        1000.0f, 66.66667175292969f, 2000.0f, 66.66667175292969f, 3000.0f, 66.66667175292969f, 4000.0f,
        66.66667175292969f, 5000.0f, 66.66667175292969f, 0.0f, 0.0f, 500.0f, 66.66667175292969f,
        1000.0f, 66.66667175292969f, 2000.0f, 66.66667175292969f, 3000.0f, 66.66667175292969f, 4000.0f,
        66.66667175292969f, 5000.0f, 66.66667175292969f, 0.0f, 0.0f, 500.0f, 66.66667175292969f,
        1000.0f, 66.66667175292969f, 2000.0f, 66.66667175292969f, 3000.0f, 66.66667175292969f, 4000.0f,
        66.66667175292969f, 5000.0f, 66.66667175292969f, 0.0f, 0.0f, 500.0f, 66.66667175292969f,
        1000.0f, 66.66667175292969f, 2000.0f, 66.66667175292969f, 3000.0f, 66.66667175292969f, 4000.0f,
        66.66667175292969f, 5000.0f, 66.66667175292969f, 0.0f, 0.0f, 500.0f, 66.66667175292969f,
        1000.0f, 66.66667175292969f, 2000.0f, 66.66667175292969f, 3000.0f, 66.66667175292969f, 4000.0f,
        66.66667175292969f, 5000.0f, 66.66667175292969f, 0.0f, 0.0f, 500.0f, 66.66667175292969f,
        1000.0f, 66.66667175292969f, 2000.0f, 66.66667175292969f, 3000.0f, 66.66667175292969f, 4000.0f,
        66.66667175292969f, 5000.0f, 66.66667175292969f, 0.0f, 0.0f, 500.0f, 66.66667175292969f,
        1000.0f, 66.66667175292969f, 2000.0f, 66.66667175292969f, 3000.0f, 66.66667175292969f, 4000.0f,
        66.66667175292969f, 5000.0f, 66.66667175292969f, 0.0f, 0.0f, 500.0f, 66.66667175292969f,
        1000.0f, 66.66667175292969f, 2000.0f, 66.66667175292969f, 3000.0f, 66.66667175292969f, 4000.0f,
        66.66667175292969f, 5000.0f, 66.66667175292969f, 0.0f, 0.0f, 500.0f, 66.66667175292969f,
        1000.0f, 66.66667175292969f, 2000.0f, 66.66667175292969f, 3000.0f, 66.66667175292969f, 4000.0f,
        66.66667175292969f, 5000.0f, 66.66667175292969f, 0.0f, 0.0f, 500.0f, 83.33333587646484f,
        1000.0f, 83.33333587646484f, 2000.0f, 83.33333587646484f, 3000.0f, 83.33333587646484f, 4000.0f,
        83.33333587646484f, 5000.0f, 83.33333587646484f, 0.0f, 0.0f, 500.0f, 83.33333587646484f,
        1000.0f, 83.33333587646484f, 2000.0f, 83.33333587646484f, 3000.0f, 83.33333587646484f, 4000.0f,
        83.33333587646484f, 5000.0f, 83.33333587646484f, 0.0f, 0.0f, 500.0f, 83.33333587646484f,
        1000.0f, 83.33333587646484f, 2000.0f, 83.33333587646484f, 3000.0f, 83.33333587646484f, 4000.0f,
        83.33333587646484f, 5000.0f, 83.33333587646484f, 0.0f, 0.0f, 500.0f, 83.33333587646484f,
        1000.0f, 83.33333587646484f, 2000.0f, 83.33333587646484f, 3000.0f, 83.33333587646484f, 4000.0f,
        83.33333587646484f, 5000.0f, 83.33333587646484f, 0.0f, 0.0f, 500.0f, 83.33333587646484f,
        1000.0f, 83.33333587646484f, 2000.0f, 83.33333587646484f, 3000.0f, 83.33333587646484f, 4000.0f,
        83.33333587646484f, 5000.0f, 83.33333587646484f, 0.0f, 0.0f, 500.0f, 83.33333587646484f,
        1000.0f, 83.33333587646484f, 2000.0f, 83.33333587646484f, 3000.0f, 83.33333587646484f, 4000.0f,
        83.33333587646484f, 5000.0f, 83.33333587646484f,
    }
};
extern "C++" const char lbl_803766C4[10] = "SOUNDTEST";
extern "C++" const char lbl_803766D0[10] = "CHARACTOR";
extern "C++" const char lbl_803766DC[10] = "MINI GAME";
static const unsigned int consoleData_4C8[18] = {0, 0, 1, 24, 28, 33, 36, 58, 69, 79, 80, 107, 115, 126, 128, 203, 213, 214};
extern "C++" const char lbl_80376730[10] = "JUMPDRIFT";
extern "C++" const char lbl_8037673C[10] = "WHEELSPIN";
extern "C++" const char lbl_80376748[10] = "STARTDASH";
extern "C++" const char lbl_80376754[12] = "ITEMRECEIVE";
extern "C++" const char lbl_80376760[9] = "DAMAGE01";
extern "C++" const char lbl_8037676C[9] = "DAMAGE02";
extern "C++" const char lbl_80376778[9] = "DAMAGE03";
extern "C++" const char lbl_80376784[9] = "DAMAGE04";
extern "C++" const char lbl_80376790[9] = "DAMAGE05";
/* Console menu tables (.data 0x80491768); the short names live in .sdata2. */
extern "C" const char lbl_806D8ED0[];
extern "C" const char lbl_806D8ED8[];
extern "C" const char lbl_806D8EE0[];
extern "C" const char lbl_806D8EE4[];
extern "C" const char lbl_806D8EEC[];
extern "C" const char lbl_806D8EF4[];
extern "C" const char lbl_806D8EFC[];
extern "C" const char lbl_806D8F04[];
extern "C" const char lbl_806D8F0C[];
extern "C" const char lbl_806D8F14[];
extern "C" const char lbl_806D8F1C[];
extern "C" const char lbl_806D8F24[];
extern "C" const char lbl_806D8F2C[];
extern "C" const char lbl_806D8F34[];
extern "C" const char lbl_806D8F38[];
extern "C" const char lbl_806D8F40[];
extern "C" const char lbl_806D8F48[];
extern "C" const char lbl_806D8F50[];
extern "C" const char lbl_806D8F58[];
extern "C" const char lbl_806D8F60[];
extern "C" const char lbl_806D8F68[];
extern "C" const char lbl_806D8F70[];
extern "C" const char lbl_806D8F78[];
extern "C" const char lbl_806D8F80[];
extern "C" const char lbl_806D8F88[];
extern "C" const char lbl_806D8F90[];
extern "C" const char lbl_806D8F98[];
extern "C" const char lbl_806D8FA0[];
extern "C" const char lbl_806D8FA8[];
extern "C" const char lbl_806D8FB0[];
extern "C" const char lbl_806D8FB8[];
extern "C" const char lbl_806D8FC0[];
extern "C" const char lbl_806D8FC8[];
extern "C" const char lbl_806D8FD0[];
extern "C" const char lbl_806D8FD8[];
extern "C" const char lbl_806D8FE0[];
extern "C" const char lbl_806D8FE8[];
extern "C" const char lbl_806D8FF0[];
extern "C" const char lbl_806D8FF8[];
extern "C" const char lbl_806D9000[];
extern "C" const char lbl_806D9008[];
extern "C" const char lbl_806D9010[];
extern "C" const char lbl_806D9018[];
extern "C" const char lbl_806D9020[];
extern "C" const char lbl_806D9028[];
extern "C" const char lbl_806D9030[];
extern "C" const char lbl_806D9038[];
extern "C" const char lbl_806D9040[];
extern "C" const char lbl_806D9048[];
extern "C" const char lbl_806D9050[];
extern "C" const char lbl_806D9058[];
extern "C" const char lbl_806D9060[];
extern "C" const char lbl_806D9068[];
extern "C" const char lbl_806D9070[];
extern "C" const char lbl_806D9078[];
extern "C" const char *g_miyazakiSoundBankNames[9] = {
    lbl_803766C4,
    lbl_806D8ED0,
    lbl_806D8ED8,
    lbl_806D8EE0,
    lbl_806D8EE4,
    lbl_803766D0,
    lbl_806D8EEC,
    lbl_806D8EF4,
    lbl_803766DC,
};
extern "C" const char *g_miyazakiVoiceMenuItems[21] = {
    lbl_806D8EFC,
    lbl_806D8F04,
    lbl_80376730,
    lbl_806D8F0C,
    lbl_8037673C,
    lbl_806D8F14,
    lbl_80376748,
    lbl_806D8F1C,
    lbl_806D8F24,
    lbl_80376754,
    lbl_806D8F2C,
    lbl_806D8F34,
    lbl_80376760,
    lbl_8037676C,
    lbl_80376778,
    lbl_80376784,
    lbl_80376790,
    lbl_806D8F38,
    lbl_806D8F40,
    lbl_806D8F48,
    lbl_806D8F50,
};
extern "C" const char *g_miyazakiFileFilters[37] = {
    lbl_806D8F58,
    lbl_806D8F60,
    lbl_806D8F68,
    lbl_806D8F70,
    lbl_806D8F78,
    lbl_806D8F80,
    lbl_806D8F88,
    lbl_806D8F90,
    lbl_806D8F98,
    lbl_806D8FA0,
    lbl_806D8FA8,
    lbl_806D8FB0,
    lbl_806D8FB8,
    lbl_806D8FC0,
    lbl_806D8FC8,
    lbl_806D8FD0,
    lbl_806D8FD8,
    lbl_806D8FE0,
    lbl_806D8FE8,
    lbl_806D8FF0,
    lbl_806D8FF8,
    lbl_806D9000,
    lbl_806D9008,
    lbl_806D9010,
    lbl_806D9018,
    lbl_806D9020,
    lbl_806D9028,
    lbl_806D9030,
    lbl_806D9038,
    lbl_806D9040,
    lbl_806D9048,
    lbl_806D9050,
    lbl_806D9058,
    lbl_806D9060,
    lbl_806D9068,
    lbl_806D9070,
    lbl_806D9078,
};
static const unsigned int consoleData_57C[13] = {215, 236, 257, 278, 299, 321, 342, 363, 384, 405, 426, 448, 469};
static inline int MenuBottom(Menu *m) {
    if (m==0) return 0;
    if (m->count<9) return m->count+3;
    return 12;
}
static inline void SoundMenuDraw() {
    DbgConsole_Printf(g_dbgMenuX+15,g_dbgMenuY+2,"+--------------------+");
    DbgConsole_Printf(g_dbgMenuX+15,g_dbgMenuY+3,"|                    |");
    DbgConsole_Printf(g_dbgMenuX+15,g_dbgMenuY+4,"|                    |");
    DbgConsole_Printf(g_dbgMenuX+15,g_dbgMenuY+5,"+--------------------+");
    DbgConsole_Printf(g_dbgMenuX+16,g_dbgMenuY+3," Volume:%d",g_miyazakiSoundVolume);
    DbgConsole_Printf(g_dbgMenuX+16,g_dbgMenuY+4," Pitch :%d",g_miyazakiSoundPitch);
    {
        int line=g_miyazakiSoundParamLine;
        int y=g_dbgMenuY;
        int x=g_dbgMenuX;
        DbgConsole_Printf(x+16,line+(y+3),">");
    }
    {
        Menu *m=g_dbgMenuTop;
        int x=g_dbgMenuX;
        int y=g_dbgMenuY;
        int bottom=MenuBottom(m);
        DbgConsole_Printf(x,y+bottom,"Accel  : Play");
    }
    {
        Menu *m=g_dbgMenuTop;
        int x=g_dbgMenuX;
        int y=g_dbgMenuY;
        int bottom=MenuBottom(m);
        DbgConsole_Printf(x,y+bottom+1,"Handle : Change Parameter");
    }
}

/* ---- MiyazakiConsole_OpenVoicePlayer: voice player menu (was miyazakiconsole/fn_8017EFFC.cpp) ---- */
extern "C++" {
extern "C" const char *g_miyazakiVoiceMenuItems[21];
int sprintf(char *, const char *, ...);
Menu *DbgMenu_Push(const char *);
void DbgMenu_SetCallback(Menu *, void *);
void DbgMenu_AddItem(Menu *, const char *);
}

/* ---- MiyazakiConsole_FxPlayerMenu: FX player menu (was miyazakiconsole/fn_8017F1E8.cpp) ---- */
}
namespace view8 {
/* Defined next to the effect player's handler: "ID:%03d" sits in the pool
 * between the voice player's strings and the menu callback's. */
static void AddFxIdItem(Menu *menu,char *title,unsigned int id) {
    sprintf(title,"ID:%03d",id);
    DbgMenu_AddItem(menu,title);
}
}
namespace view7 {
extern "C++" int MiyazakiConsole_FxPlayerMenu(int msg, void *, int arg, int, unsigned int sub) {
    arg += consoleData_4C8[g_miyazakiFxBank*2];
    switch (msg) {
    case 0:
        switch (sub) {
        case 9:
            if (g_miyazakiFxHandle != 0xffffffff) {
                ClSound_Stop(g_miyazakiFxHandle);
                g_miyazakiFxHandle=-1;
            }
            SoundMgr_Play(arg);
            ClSound_SetVolume(arg,g_miyazakiSoundVolume);
            ClSound_SetPitch(arg,g_miyazakiSoundPitch);
            g_miyazakiFxHandle=arg;
            break;
        case 1:
            if (++g_miyazakiSoundParamLine > 1) g_miyazakiSoundParamLine=0;
            break;
        case 11:
            DbgMenu_Pop();
            break;
        case 5:
            switch(g_miyazakiSoundParamLine) {
            case 0: g_miyazakiSoundVolume=(g_miyazakiSoundVolume-1)&0x7f; break;
            case 1: g_miyazakiSoundPitch=(g_miyazakiSoundPitch-0x40)&0xff; break;
            }
            break;
        case 6:
            switch(g_miyazakiSoundParamLine) {
            case 0: g_miyazakiSoundVolume=(g_miyazakiSoundVolume+1)&0x7f; break;
            case 1: g_miyazakiSoundPitch=(g_miyazakiSoundPitch+0x40)&0xff; break;
            }
            break;
        case 7:
        case 8:
            if (g_miyazakiFxHandle != 0xffffffff) {
                ClSound_Stop(g_miyazakiFxHandle);
                g_miyazakiFxHandle=-1;
            }
            g_miyazakiSoundVolume=0x7f;
            g_miyazakiSoundPitch=0x2000;
            break;
        }
        return 0;
    case 1: return 0;
    case 3: return 0;
    case 4:
        SoundMenuDraw();
        return 0;
    case 2:
        ClSound_StopAll();
        g_miyazakiFxHandle=-1;
        return 0;
    }
    return 0;
}

extern "C++" void MiyazakiConsole_OpenVoicePlayer(unsigned int kind) {
    char title[64];
    g_miyazakiVoiceCharacter = kind;
    switch(kind) {
    case 0: sprintf(title, "Voice player : MARIO"); break;
    case 1: sprintf(title, "Voice player : LUIGI"); break;
    case 2: sprintf(title, "Voice player : WARIO"); break;
    case 3: sprintf(title, "Voice player : PEACH"); break;
    case 4: sprintf(title, "Voice player : KOOPA"); break;
    case 5: sprintf(title, "Voice player : KINOPIO"); break;
    case 6: sprintf(title, "Voice player : DONKEY"); break;
    case 7: sprintf(title, "Voice player : YOSHI"); break;
    case 8: sprintf(title, "Voice player : PACMAN"); break;
    case 9: sprintf(title, "Voice player : MSPACMAN"); break;
    case 10: sprintf(title, "Voice player : MONSTER"); break;
    case 11: sprintf(title, "Voice player : WALUIGI"); break;
    case 12: sprintf(title, "Voice player : MAMETCH"); break;
    }
    Menu *menu = DbgMenu_Push(title);
    DbgMenu_SetCallback(menu, (void *)MiyazakiConsole_VoicePlayerMenu);
    for (unsigned int i=0; i<21; i++) DbgMenu_AddItem(menu, g_miyazakiVoiceMenuItems[i]);
    if (g_miyazakiVoiceCharacter==4) DbgMenu_AddItem(menu, "LAUGHING");
    g_miyazakiSoundVolume = (ClSound_GetDefaultVolume(consoleData_57C[g_miyazakiVoiceCharacter]) >> 1) & 0x7f;
    g_miyazakiSoundPitch = 0x2000;
    g_miyazakiSoundParamLine = 0;
}

extern "C++" int MiyazakiConsole_VoicePlayerMenu(int msg, void *, int arg, int, unsigned int sub) {
    switch (msg) {
    case 0:
        switch (sub) {
        case 9:
            if (g_miyazakiFxHandle != 0xffffffff) {
                ClSound_Stop(g_miyazakiFxHandle);
                g_miyazakiFxHandle=-1;
            }
            arg += consoleData_57C[g_miyazakiVoiceCharacter];
            SoundMgr_Play(arg);
            g_miyazakiFxHandle=arg;
            ClSound_SetVolume(arg,g_miyazakiSoundVolume);
            ClSound_SetPitch(g_miyazakiFxHandle,g_miyazakiSoundPitch);
            break;
        case 1:
            if (++g_miyazakiSoundParamLine > 1) g_miyazakiSoundParamLine=0;
            break;
        case 11:
            DbgMenu_Pop();
            break;
        case 5:
            switch(g_miyazakiSoundParamLine) {
            case 0: g_miyazakiSoundVolume=(g_miyazakiSoundVolume-1)&0x7f; break;
            case 1: g_miyazakiSoundPitch=(g_miyazakiSoundPitch-0x40)&0xff; break;
            }
            break;
        case 6:
            switch(g_miyazakiSoundParamLine) {
            case 0: g_miyazakiSoundVolume=(g_miyazakiSoundVolume+1)&0x7f; break;
            case 1: g_miyazakiSoundPitch=(g_miyazakiSoundPitch+0x40)&0xff; break;
            }
            break;
        case 7:
        case 8:
            if (g_miyazakiFxHandle != 0xffffffff) {
                ClSound_Stop(g_miyazakiFxHandle);
                g_miyazakiFxHandle=-1;
            }
            g_miyazakiSoundVolume=(ClSound_GetDefaultVolume(arg+consoleData_57C[g_miyazakiVoiceCharacter])>>1)&0x7f;
            g_miyazakiSoundPitch=0x2000;
            break;
        }
        return 0;
    case 1: return 0;
    case 3: return 0;
    case 4:
        SoundMenuDraw();
        return 0;
    case 2:
        ClSound_StopAll();
        g_miyazakiFxHandle=-1;
        return 0;
    }
    return 0;
}

}

namespace view8 {
/* Defined next to the number menu's handler: its string sits in the pool
 * between the handler's and the voice player's. */
static void CreateNumberMenu(const char *name) {
    Menu *m=DbgMenu_Push(name);
    DbgMenu_SetCallback(m,(void *)MiyazakiConsole_OnNumberMenu);
    char text[16];
    for (int i=0;i<21;i++) {
        sprintf(text,"ID:%02d",i);
        DbgMenu_AddItem(m,text);
    }
}
}
namespace view6 {
extern "C++" {
typedef struct Node {
    char pad[0x38];
    unsigned int idx;
} Node;

extern unsigned int g_miyazakiStreamHandle;
extern unsigned char g_miyazakiSoundVolume;
extern Node *g_dbgMenuTop;
extern int g_dbgMenuX, g_dbgMenuY;
extern const char lbl_80376B88[];
extern void clStream_stop(int);
extern void clStream_StopAll(void);
extern void ClSound_PlayBgmStream(int slot, int id);
extern void clStream_setVolume(int slot, int vol);
extern void DbgMenu_Pop(void);
extern void DbgConsole_Printf(int, int, const char *, ...);

int MiyazakiConsole_OnNumberMenu(int msg, int a1, int arg, int a3, int sub) {
    int ofs;
    Node *node;
    int x;
    int y;
    switch (msg) {
    case 0:
        switch (sub) {
        case 9:
            if (g_miyazakiStreamHandle != 0xFFFFFFFF) {
                clStream_stop(g_miyazakiStreamHandle);
                g_miyazakiStreamHandle = -1;
            }
            ClSound_PlayBgmStream(arg, 0);
            clStream_setVolume(arg, g_miyazakiSoundVolume);
            g_miyazakiStreamHandle = arg;
            break;
        case 10:
            break;
        case 11:
            DbgMenu_Pop();
            break;
        }
        return 0;
    case 1:
        return 0;
    case 3:
        return 0;
    case 4:
        node = g_dbgMenuTop;
        x = g_dbgMenuX;
        y = g_dbgMenuY;
        if (node == 0) {
            ofs = 0;
        } else if (node->idx < 9) {
            ofs = node->idx + 3;
        } else {
            ofs = 12;
        }
        DbgConsole_Printf(x, y + ofs, lbl_80376B88, ofs);
        return 0;
    case 2:
        clStream_StopAll();
        g_miyazakiStreamHandle = -1;
        return 0;
    }
    return 0;
}

}

}

#include "game/types/clCamera.h"

namespace view5 {

extern "C++" {
extern clCamera *g_miyazakiViewerCamera;
extern int g_miyazakiViewerDrawId;
extern float lbl_806CFB80;
extern unsigned char g_miyazakiViewerDrawNormals;
extern const char lbl_80376B78[];
void GXDrawDone(void);
void SetCourseScene3D(clCamera *scene);
void TransparentDraw_RemoveByOwner(int owner);
void clNormal3D_SetFlags(clNormal3D *obj, unsigned int flags, int arg);
int SceneDrawList_RegisterArchive(void *archive, int layer);
void HSD_CObjSetEyePosition(HSDObj *cobj, Vec3f *pos);
void HSD_CObjSetInterest(HSDObj *cobj, Vec3f *pos);
void HSD_CObjSetRoll(HSDObj *cobj, float roll);
void *Archive_GetCurrent(void *archive);
const char *HSD_ArchiveGetPublicName(void *archive, int index);
void DebugPrintf(const char *fmt, ...);
}

static inline void RemoveNode(clPathNode *n) {
    clPathNode *p;
    clPathNode *q;
    if (n == 0) {
        return;
    }
    p = g_miyazakiPathHead;
    if (n == p) {
        g_miyazakiPathHead = n->next;
        delete n;
        g_miyazakiPathCurrent = g_miyazakiPathHead;
        return;
    }
    for (; (q = p->next) != 0; p = q) {
        if (q == n) {
            clPathNode *next = q->next;
            delete q;
            p->next = next;
            g_miyazakiPathCurrent = p;
            return;
        }
    }
}

extern "C++" void MiyazakiConsole_LoadCamera(const char *name) {
    GXDrawDone();
    while (g_miyazakiPathCurrent != 0) {
        RemoveNode(g_miyazakiPathCurrent);
    }
    if (g_miyazakiViewerCamera != 0) {
        delete g_miyazakiViewerCamera;
        g_miyazakiViewerCamera = 0;
    }
    SetCourseScene3D(0);
    if (g_miyazakiViewerModel != 0) {
        delete g_miyazakiViewerModel;
        g_miyazakiViewerModel = 0;
    }
    if (g_miyazakiViewerDrawId >= 0) {
        TransparentDraw_RemoveByOwner(g_miyazakiViewerDrawId);
        g_miyazakiViewerDrawId = -1;
    }
    if (name == 0) {
        return;
    }
    g_miyazakiViewerCamera = new clCamera(name);
    g_miyazakiViewerModel = new clNormal3D(name, 0);
    clNormal3D_SetFlags(g_miyazakiViewerModel, 0x40000000, 0);
    if (g_miyazakiViewerCamera == 0 || g_miyazakiViewerModel == 0) {
        return;
    }
    clNormal3D_SetScale(g_miyazakiViewerModel, 0.0f, 0, 1.0f, 0.0f, 0.0f);
    SetCourseScene3D(g_miyazakiViewerCamera);
    g_miyazakiViewerDrawId = SceneDrawList_RegisterArchive(g_miyazakiViewerModel->archive, 4);
    if (g_miyazakiViewerMode == 1) {
        g_miyazakiViewerEye.x = 0.0f;
        g_miyazakiViewerDir.x = 0.0f;
        g_miyazakiViewerEye.y = 500.0f;
        g_miyazakiViewerEye.z = 0.0f;
        g_miyazakiViewerDir.y = -1.0f;
        g_miyazakiViewerDir.z = 0.0f;
        g_miyazakiViewerRoll = 1.570796f;
    } else {
        g_miyazakiViewerEye.x = 0.0f;
        g_miyazakiViewerEye.y = 0.0f;
        g_miyazakiViewerEye.z = 200.0f;
        g_miyazakiViewerDir.x = 0.0f;
        g_miyazakiViewerDir.y = 0.0f;
        g_miyazakiViewerDir.z = -1.0f;
        g_miyazakiViewerRoll = 0.0f;
    }
    HSDObj *cobj = g_miyazakiViewerCamera->cobj;
    if (cobj != 0) {
        Vec3f at;
        at.x = 200.0f * g_miyazakiViewerDir.x + g_miyazakiViewerEye.x;
        at.y = 200.0f * g_miyazakiViewerDir.y + g_miyazakiViewerEye.y;
        at.z = 200.0f * g_miyazakiViewerDir.z + g_miyazakiViewerEye.z;
        HSD_CObjSetEyePosition(cobj, &g_miyazakiViewerEye);
        HSD_CObjSetInterest(cobj, &at);
        HSD_CObjSetRoll(cobj, g_miyazakiViewerRoll);
    }
    lbl_806D1624 = 0.0f;
    lbl_806CFB80 = 1.0f;
    g_miyazakiViewerDrawNormals = 1;
    if (g_miyazakiViewerModel->archive != 0) {
        void *arc = Archive_GetCurrent(g_miyazakiViewerModel->archive);
        DebugPrintf(lbl_80376B78, name);
        for (int i = 0;; i++) {
            const char *s = HSD_ArchiveGetPublicName(arc, i);
            if (s == 0) {
                break;
            }
            DebugPrintf(" %s\n", s);
        }
        DebugPrintf("\n");
    }
}

}

void clPathNode::Append(clPathNode *n) {
    if (next == 0) {
        next = n;
    } else {
        next->Append(n);
    }
}

namespace view3 {

extern "C++" {
}

extern "C++" int MiyazakiConsole_AddPathNode(void) {
    clPathNode *n = new clPathNode;
    if (n != 0) {
        if (g_miyazakiPathHead == 0) {
            g_miyazakiPathHead = n;
        } else {
            g_miyazakiPathHead->Append(n);
        }
        g_miyazakiPathCurrent = n;
        return 1;
    }
    return 0;
}

}

namespace view2 {

static inline void MapDebugEditOrPrint(const char *base, clInputInterface *input, unsigned char left) {
    Vec3f *point;
    clPathNode *sel;
    clPathNode *node;
    int i;
    if (left) {
        if (g_miyazakiPathHead) {
                DebugPrintf(base + 0x8C0);
                DebugPrintf(base + 0x8F8);
                node = g_miyazakiPathHead;
                while (node) {
                    DebugPrintf("  {\n");
                    for (i = 0, point = node->points; i < 4; i++, point++) {
                        DebugPrintf(base + 0x91C, point->x, point->y, point->z);
                    }
                    DebugPrintf(base + 0x934);
                    DebugPrintf("  },\n");
                    node = node->next;
                }
                DebugPrintf("};\n");
                DebugPrintf(base + 0x8C0);
        }
    } else {
            sel = g_miyazakiPathCurrent;
            if (input->IsPressed(2)) {
                if (sel) {
                    sel->index++;
                    if (sel->index > 3) sel->index = 0;
                    g_miyazakiViewerEye.x = sel->points[sel->index].x;
                    g_miyazakiViewerEye.z = sel->points[sel->index].z;
                }
            } else if (input->IsHeld(1)) {
                if (sel) {
                    float axis = input->GetSteering();
                    if (axis > 0.2f || axis < (-0.2f)) {
                        sel->points[sel->index].x += 0.5f * (20.0f * axis);
                    }
                    axis = input->GetDefaultFloat();
                    if (axis > 0.2f || axis < (-0.2f)) {
                        sel->points[sel->index].z -= 0.5f * (20.0f * axis);
                    }
                }
            } else MapDebugMoveCamera(input);
    }
}

extern "C++" void MapDebug_UpdateEdit() {
    const char *base = lbl_80376220;
    if (g_miyazakiViewerCamera == 0 || g_miyazakiViewerModel == 0) return;
    unsigned char right;
    unsigned char left;
    right = 0;
    left = 0;
    clInputInterface *input = InputMgr_GetPlayer(GetInputManager(), 0);
    if (input->GetAccelerator() > 0.2f) {
        if (g_miyazakiAccelHeldFrames == 0) right = 1;
        g_miyazakiAccelHeldFrames++;
    } else g_miyazakiAccelHeldFrames = 0;
    if (input->GetBrake() > 0.2f) {
        if (g_miyazakiBrakeHeldFrames == 0) left = 1;
        g_miyazakiBrakeHeldFrames++;
    } else g_miyazakiBrakeHeldFrames = 0;
    if (g_miyazakiViewerTool == 0) return;
    if (g_miyazakiViewerTool == 1) {
        if (input->IsPressed(8)) g_miyazakiViewerDrawNormals = !g_miyazakiViewerDrawNormals;
        MapDebugMoveCamera(input);
        float amount = input->GetAccelerator();
        if (amount > 0.2f) {
            Vec3f delta;
            delta.x = g_miyazakiViewerDir.x * amount;
            delta.y = g_miyazakiViewerDir.y * amount;
            delta.z = g_miyazakiViewerDir.z * amount;
            g_miyazakiViewerEye.x += 20.0f * delta.x;
            g_miyazakiViewerEye.y += 20.0f * delta.y;
            g_miyazakiViewerEye.z += 20.0f * delta.z;
        }
        amount = input->GetBrake();
        if (amount > 0.2f) {
            Vec3f delta;
            delta.x = g_miyazakiViewerDir.x * amount;
            delta.y = g_miyazakiViewerDir.y * amount;
            delta.z = g_miyazakiViewerDir.z * amount;
            g_miyazakiViewerEye.x -= 20.0f * delta.x;
            g_miyazakiViewerEye.y -= 20.0f * delta.y;
            g_miyazakiViewerEye.z -= 20.0f * delta.z;
        }
    } else if (g_miyazakiViewerTool == 2) {
        if (input->IsPressed(8)) {
            if (MiyazakiConsole_AddPathNode()) {
                clPathNode *node = g_miyazakiPathCurrent;
                node->points[0].x = g_miyazakiViewerEye.x;
                node->points[0].z = g_miyazakiViewerEye.z;
                node->points[1].x = g_miyazakiViewerEye.x;
                node->points[1].z = g_miyazakiViewerEye.z;
                node->points[2].x = g_miyazakiViewerEye.x;
                node->points[2].z = g_miyazakiViewerEye.z;
                node->points[3].x = g_miyazakiViewerEye.x;
                node->points[3].z = g_miyazakiViewerEye.z;
            }
        } else if (input->IsPressed(4)) {
            MapDebugRemoveNode(g_miyazakiPathCurrent);
            MapDebugSelectStart();
        } else if (right) {
            if (g_miyazakiPathCurrent) {
                if (g_miyazakiPathCurrent->next == 0) g_miyazakiPathCurrent = g_miyazakiPathHead;
                else g_miyazakiPathCurrent = g_miyazakiPathCurrent->next;
            }
            MapDebugSelectStart();
        } else {
            MapDebugEditOrPrint(base, input, left);
        }
    }
    void *camera = g_miyazakiViewerCamera->cobj;
    if (camera) {
        Vec3f interest;
        interest.x = 200.0f * g_miyazakiViewerDir.x + g_miyazakiViewerEye.x;
        interest.y = 200.0f * g_miyazakiViewerDir.y + g_miyazakiViewerEye.y;
        interest.z = 200.0f * g_miyazakiViewerDir.z + g_miyazakiViewerEye.z;
        HSD_CObjSetEyePosition(camera, &g_miyazakiViewerEye);
        HSD_CObjSetInterest(camera, &interest);
    }
}

}

namespace view1 {
unsigned long strlen(const char *);
char *strstr(const char *, const char *);
char *strchr(const char *, int);
int strcmp(const char *, const char *);
void *memcpy(void *, const void *, unsigned long);

extern "C++" {
char *strstr(const char *, const char *);
extern "C" const char *g_miyazakiFileFilters[37];
extern void *g_dbgMenuTop;
extern int g_miyazakiViewerDrawId;
void *Archive_GetCurrent(void *);
const char *HSD_ArchiveGetPublicName(void *, int);
void HSD_JObjClearFlagsAll(HSD_JObj *, unsigned int);
void HSD_JObjSetFlagsAll(HSD_JObj *, unsigned int);
void *DbgMenu_OpenPopup(const char *, int);
void *DbgMenu_Push(const char *);
void DbgMenu_AddItem(void *, const char *);
void Clear__4MenuFv(void *);
void DbgMenu_SetCallback(void *, int (*)(int,int,unsigned int,int,unsigned int));
void DbgMenu_Pop();
void MiyazakiConsole_LoadCamera(const char *);
void MapDebug_UpdateEdit();
void OverlayText(int,int,int,const char *,...);
void DbgConsole_Printf(int,int,const char *,...);
void TransparentDraw_SortAndDispatch();
void CObj_DebugVizPathFlush(MapDebugCamera *);
void clNormal3D_Exec(clNormal3D *);
void Object_RenderJObjTree(clNormal3D *,int);
void GXDrawDone();
void Object_DtorWithGXSync(clNormal3D *,int);
void TransparentDraw_RemoveByOwner(int);
void SceneDrawList_Reset();
void SetCourseScene3D(int);
void DebugDraw_Quad(Vec3f *,Vec3f *,Vec3f *,Vec3f *,int,int,int,int,int);
void DebugDraw_Line(Vec3f *,Vec3f *,int,int,int,int,int);
void DebugDraw_Point(Vec3f *,int,int,int,int,int);
}

extern "C++" int MapDebug_OnFileMenu(int,int,unsigned int,int,unsigned int);

static inline void MapDebugListFiles(const char *base) {
                void *menu = g_dbgMenuTop;
                if (menu == 0) {
                    menu = DbgMenu_Push(base + 0x7D0);
                    if (menu == 0) return;
                    DbgMenu_SetCallback(menu, MapDebug_OnFileMenu);
                }
                Clear__4MenuFv(menu);
                DVDDir dir;
                DVDDirEntry entry;
                if (DVDOpenDir("/", &dir) != 1) return;
                while (DVDReadDir(&dir, &entry)) {
                    if (entry.isDir == 0) {
                        int filter = g_miyazakiViewerFilter;
            if (filter != 0) {
                if (filter <= 26) {
                    char upper = filter + 0x40;
                    char lower = filter + 0x60;
                    if (entry.name[0] != upper && entry.name[0] != lower) continue;
                } else if (filter <= 36) {
                    char digit = filter + 0x15;
                    if (entry.name[0] != digit) continue;
                }
            }
                        if (strstr(entry.name, ".dat")) DbgMenu_AddItem(menu, entry.name);
                    }
                }
                DVDCloseDir(&dir);
}

static inline unsigned char MapDebugFindFile(char *dst, unsigned int index) {
    DVDDir dir;
    DVDDirEntry entry;
    if (dst == 0) return 0;
    unsigned int count = 0;
    if (DVDOpenDir("/", &dir) != 1) return 0;
    while (DVDReadDir(&dir, &entry)) {
        if (entry.isDir == 0) {
            int filter = g_miyazakiViewerFilter;
            if (filter != 0) {
                if (filter <= 26) {
                    char upper = filter + 0x40;
                    char lower = filter + 0x60;
                    if (entry.name[0] != upper && entry.name[0] != lower) continue;
                } else if (filter <= 36) {
                    char digit = filter + 0x15;
                    if (entry.name[0] != digit) continue;
                }
            }
            if (strstr(entry.name, ".dat")) {
                if (count == index) {
                    strcpy(dst, entry.name);
                    DVDCloseDir(&dir);
                    return 1;
                }
                count++;
            }
        }
    }
    DVDCloseDir(&dir);
    return 0;
}

static inline void MapDebugDrawPath() {
                clPathNode *node = g_miyazakiPathHead;
                while (node) {
                    if (node == g_miyazakiPathCurrent) {
                        DebugDraw_Quad(&node->points[0],&node->points[1],&node->points[2],&node->points[3],255,255,255,63,1);
                        DebugDraw_Line(&node->points[0],&node->points[1],255,255,255,127,1);
                        DebugDraw_Line(&node->points[1],&node->points[2],255,255,255,127,1);
                        DebugDraw_Line(&node->points[2],&node->points[3],255,255,255,127,1);
                        DebugDraw_Line(&node->points[3],&node->points[0],255,255,255,127,1);
                        DebugDraw_Point(&node->points[node->index],255,0,0,255,1);
                    } else DebugDraw_Quad(&node->points[0],&node->points[1],&node->points[2],&node->points[3],255,255,255,63,1);
                    node = node->next;
                }
}

extern "C++" int MapDebug_OnFileMenu(int event, int unused, unsigned int item, int unused2, unsigned int selection) {
    const char *base = lbl_80376220;
    switch (event) {
    case 0:
        switch (selection) {
        case 9:
            if (lbl_806CFB85) {
                char filename[0x100];
                if (MapDebugFindFile(filename, item)) MiyazakiConsole_LoadCamera(filename);
            }
            break;
        case 11: DbgMenu_Pop(); break;
        case 3:
            if (g_miyazakiViewerModel && g_miyazakiViewerModel->archive) {
                void *archive = Archive_GetCurrent(g_miyazakiViewerModel->archive);
                void *menu = DbgMenu_OpenPopup(base + 0x798, 0);
                if (menu) {
                    g_miyazakiViewerPopupKind = 1;
                    for (int i = 0; ; i++) {
                        if (i == 0) DbgMenu_AddItem(menu, base + 0x7A8);
                        else {
                            const char *name = HSD_ArchiveGetPublicName(archive, i - 1);
                            if (name == 0) break;
                            if (strcmp(name, base + 0x7B4) != 0) DbgMenu_AddItem(menu, name);
                        }
                    }
                }
            }
            break;
        case 4: {
            void *menu = DbgMenu_OpenPopup(base + 0x7C0, 0);
            if (menu) {
                g_miyazakiViewerPopupKind = 2;
                for (int i = 0; i < 37; i++) DbgMenu_AddItem(menu, g_miyazakiFileFilters[i]);
            }
            break;
        }
        }
        return 0;
    case 1:
        switch (g_miyazakiViewerPopupKind) {
        case 1:
            if (g_miyazakiViewerModel && g_miyazakiViewerModel->archive) {
                void *archive = Archive_GetCurrent(g_miyazakiViewerModel->archive);
                if (selection == 0) {
                    for (int i = 1; ; i++) {
                        const char *name = HSD_ArchiveGetPublicName(archive, i - 1);
                        if (name == 0) break;
                        if (strcmp(name, base + 0x7B4) != 0)
                            HSD_JObjClearFlagsAll(ResolveJointByName(g_miyazakiViewerModel, name), 0x10);
                    }
                } else {
                    for (int i = 1; ; i++) {
                        const char *name = HSD_ArchiveGetPublicName(archive, i - 1);
                        if (name == 0) break;
                        if (strcmp(name, base + 0x7B4) != 0) {
                            if ((unsigned int)i == selection)
                                HSD_JObjClearFlagsAll(ResolveJointByName(g_miyazakiViewerModel, name), 0x10);
                            else HSD_JObjSetFlagsAll(ResolveJointByName(g_miyazakiViewerModel, name), 0x10);
                        }
                    }
                }
            }
            break;
        case 2:
            if (selection < 37) {
                g_miyazakiViewerFilter = selection;
                MapDebugListFiles(base);
            }
            break;
        }
        g_miyazakiViewerPopupKind = 0;
        return 0;
    case 3: MapDebug_UpdateEdit(); return 0;
    case 4:
        OverlayText(1,0,25,base + 0x7DC);
        switch (g_miyazakiViewerTool) {
        case 0:
            DbgConsole_Printf(0,26,base + 0x7F4);
            DbgConsole_Printf(0,27,base + 0x814);
            DbgConsole_Printf(0,28,base + 0x838);
            DbgConsole_Printf(0,29,base + 0x850);
            break;
        case 1:
            DbgConsole_Printf(0,0,base + 0x86C,g_miyazakiViewerEye.x,g_miyazakiViewerEye.z);
            DbgConsole_Printf(0,26,base + 0x87C);
            DbgConsole_Printf(0,27,base + 0x8A0);
            DbgConsole_Printf(0,28,base + 0x8B0);
            break;
        case 2:
            DbgConsole_Printf(0,0,base + 0x86C,g_miyazakiViewerEye.x,g_miyazakiViewerEye.z);
            break;
        }
        if (g_miyazakiViewerCamera && g_miyazakiViewerModel && g_miyazakiViewerCamera->Begin() == 1) {
            TransparentDraw_SortAndDispatch();
            CObj_DebugVizPathFlush(g_miyazakiViewerCamera);
            if (g_miyazakiViewerDrawNormals) clNormal3D_Exec(g_miyazakiViewerModel);
            Object_RenderJObjTree(g_miyazakiViewerModel, 7);
            if (g_miyazakiViewerTool == 2) {
                MapDebugDrawPath();
            }
            g_miyazakiViewerCamera->End();
        }
        return 0;
    case 2:
        GXDrawDone();
        while (g_miyazakiPathCurrent) MapDebugRemoveNode(g_miyazakiPathCurrent);
        if (g_miyazakiViewerModel) {
            delete g_miyazakiViewerModel;
            g_miyazakiViewerModel = 0;
        }
        if (g_miyazakiViewerDrawId >= 0) {
            TransparentDraw_RemoveByOwner(g_miyazakiViewerDrawId);
            g_miyazakiViewerDrawId = -1;
        }
        SceneDrawList_Reset();
        if (g_miyazakiViewerCamera) {
            delete g_miyazakiViewerCamera;
            g_miyazakiViewerCamera = 0;
        }
        SetCourseScene3D(0);
        if (lbl_806CFB85 == 0) {
            if (g_dbgMenuActive != 1) g_dbgMenuActive = 1;
            lbl_806CFB85 = 1;
        }
        return 0;
    }
    return 0;
}

}

namespace view0 {

extern "C++" {
extern unsigned char g_dbgMenuActive;
extern int g_characterId;
extern PlayerData g_playerData;
extern int g_cupId, g_longRoundFlag, g_courseVariantIdx;
extern const char lbl_80376220[];
void ItemUse_ResetAllKartUseSlots();
int RankSlot_AppendOrUpdate(unsigned char,int,int,void *,unsigned char,unsigned char,int,unsigned char,float,float,int);
clSceneInterface *clCSSceneAccolade_Create();
clSceneInterface *clCSSceneCardBrowse_Create();
clSceneInterface *clCSSceneAttract_Create();
clSceneInterface *clCSSceneGetTitle_Create();
clSceneInterface *clCSSceneNextRace_Create();
clSceneInterface *clCSSceneCourceAdj_Create();
clSceneInterface *clCSSceneEnding_Create(int);
clSceneInterface *clCSScenePlayDemo_Create(int,int);
clSceneInterface *clCSSceneTest_Create(int,int);
void clMnLabelManager_Load(int);
void clMnLabel_Add(int);
void *DbgMenu_OpenPopup(const char *,int);
void DbgMenu_AddItem(void *,const char *);
void DbgMenu_Pop();
void OperationClock_Commit();
void RaceFlow_ResetState_FullColdInit();
void SetReverseRoundFlag(int);
}

static inline void ClearScene() {
    if (g_miyazakiScene) {
        delete g_miyazakiScene;
        g_miyazakiScene = 0;
    }
    if (g_dbgMenuActive != 1) g_dbgMenuActive = 1;
}
static inline void SetScene(clSceneInterface *scene) {
    g_miyazakiScene = scene;
    if (g_dbgMenuActive != 0) g_dbgMenuActive = 0;
}

static inline void SelectCharacterMenu(const char *base) {
    void *menu = DbgMenu_OpenPopup(base + 0x6C8, 1);
    if (menu) {
        DbgMenu_AddItem(menu, "Stage1");
        DbgMenu_AddItem(menu, "Stage2");
        DbgMenu_AddItem(menu, "Stage3");
        DbgMenu_AddItem(menu, "Stage4");
        DbgMenu_AddItem(menu, "Stage5");
        DbgMenu_AddItem(menu, "Stage6");
        g_miyazakiDemoMenuLevel = 1;
    }
}

static inline int SelectSubmenu(int item, int selection, const char *base) {
    int mode;
    switch (item) {
    case 3: SetScene(clCSSceneEnding_Create(selection)); return 0;
    case 4:
        switch (g_miyazakiDemoMenuLevel) {
        case 0: {
            g_miyazakiDemoSelection = selection;
            void *menu = DbgMenu_OpenPopup(base + 0x688, 1);
            if (menu) {
                DbgMenu_AddItem(menu, "Play");
                DbgMenu_AddItem(menu, "Logging");
                g_miyazakiDemoMenuLevel = 1;
            }
            break;
        }
        case 1: {
            mode = selection == 1 ? 1 : 0;
            OperationClock_Commit();
            RaceFlow_ResetState_FullColdInit();
            SetScene(clCSScenePlayDemo_Create(g_miyazakiDemoSelection, mode));
            break;
        }
        }
        return 0;
    case 9:
    case 10:
        switch (g_miyazakiDemoMenuLevel) {
        case 0: {
            g_cupId = selection + 1;
            void *menu = DbgMenu_OpenPopup(base + 0x5D8, 1);
            if (menu) {
                DbgMenu_AddItem(menu, "Short");
                DbgMenu_AddItem(menu, "Long");
                g_miyazakiDemoMenuLevel = 1;
            }
            break;
        }
        case 1: {
            g_longRoundFlag = selection;
            void *menu = DbgMenu_OpenPopup(base + 0x694, 1);
            if (menu) {
                DbgMenu_AddItem(menu, "DAYTIME");
                DbgMenu_AddItem(menu, "EVENING");
                DbgMenu_AddItem(menu, "NIGHT");
                DbgMenu_AddItem(menu, base + 0x6A4);
                g_miyazakiDemoMenuLevel = 2;
            }
            break;
        }
        case 2: {
            g_courseVariantIdx = selection;
            void *menu = DbgMenu_OpenPopup(base + 0x6B0, 1);
            if (menu) {
                DbgMenu_AddItem(menu, base + 0x6BC);
                DbgMenu_AddItem(menu, "Reverse");
                g_miyazakiDemoMenuLevel = 3;
            }
            break;
        }
        case 3: SetReverseRoundFlag(selection); break;
        }
        return 0;
    case 11:
        switch (g_miyazakiDemoMenuLevel) {
        case 0:
            g_miyazakiDemoSelection = selection;
            switch (selection) {
            case 2: {
                void *menu = DbgMenu_OpenPopup(base + 0x6C8, 1);
                if (menu) {
                    DbgMenu_AddItem(menu, "Fail");
                    DbgMenu_AddItem(menu, base + 0x6D8);
                    DbgMenu_AddItem(menu, base + 0x6E8);
                    DbgMenu_AddItem(menu, base + 0x6F8);
                    DbgMenu_AddItem(menu, base + 0x708);
                    DbgMenu_AddItem(menu, base + 0x718);
                    DbgMenu_AddItem(menu, base + 0x728);
                    g_miyazakiDemoMenuLevel = 1;
                }
                break;
            }
            case 7: {
                SelectCharacterMenu(base);
                break;
            }
            default: SetScene(clCSSceneTest_Create(selection, selection)); break;
            }
            break;
        case 1:
            switch (g_miyazakiDemoSelection) {
            case 2:
            case 7: SetScene(clCSSceneTest_Create(g_miyazakiDemoSelection, selection)); break;
            }
            break;
        }
        return 0;
    }
    return 0;
}

}
namespace view8 {
/* Defined here, after the file menu handler: its strings sit in the pool
 * between MiyazakiConsole_OnCharacterMenu's and MapDebug_OnFileMenu's. */
static void OpenCharacterConsole(const char *s,unsigned int sub,Menu *&m) {
    g_characterId=sub;
    m=DbgMenu_Push("Console");
    DbgMenu_SetCallback(m,(void *)MiyazakiConsole_OnCharacterMenu);
    DbgMenu_AddItem(m,s+0x738);
    DbgMenu_AddItem(m,s+0x744);
    DbgMenu_AddItem(m,"Attract");
    DbgMenu_AddItem(m,"Ending");
    DbgMenu_AddItem(m,s+0x750);
    DbgMenu_AddItem(m,s+0x75c);
    DbgMenu_AddItem(m,s+0x768);
    DbgMenu_AddItem(m,s+0x774);
    DbgMenu_AddItem(m,"ItemSel");
    DbgMenu_AddItem(m,"TAWait");
    DbgMenu_AddItem(m,s+0x780);
    DbgMenu_AddItem(m,s+0x78c);
    PlayerData_Reset(&g_playerData,1);
}
}
namespace view0 {
extern "C++" int MiyazakiConsole_OnCharacterMenu(int event, int unused, int item, int unused2, int selection) {
    const char *base = lbl_80376220;
    switch (event) {
    case 0:
        switch (selection) {
        case 1: {
            ClearScene();
            int character = g_characterId;
            switch (item) {
            case 0:
                ItemUse_ResetAllKartUseSlots();
                for (int i = 0; i < 6; i++) {
                    if (i == 0) RankSlot_AppendOrUpdate(1,0,character,0,0,0,-1,1,0.0f,0.0f,-1);
                    else RankSlot_AppendOrUpdate(0,6,character,0,0,0,-1,1,0.0f,0.0f,-1);
                }
                SetScene(clCSSceneAccolade_Create());
                return 0;
            case 1:
                g_playerData.variant = character;
                SetScene(clCSSceneCardBrowse_Create()); return 0;
            case 2: SetScene(clCSSceneAttract_Create()); return 0;
            case 3: {
                void *menu = DbgMenu_OpenPopup(base + 0x5C8, 1);
                if (menu) {
                    DbgMenu_AddItem(menu, "type1");
                    DbgMenu_AddItem(menu, "type2");
                    DbgMenu_AddItem(menu, "type3");
                    DbgMenu_AddItem(menu, "type4");
                    DbgMenu_AddItem(menu, "type5");
                    DbgMenu_AddItem(menu, "type6");
                    g_miyazakiDemoMenuLevel = 0;
                }
                return 0;
            }
            case 4: {
                void *menu = DbgMenu_OpenPopup(base + 0x5D8, 1);
                if (menu) {
                    DbgMenu_AddItem(menu, "type1");
                    DbgMenu_AddItem(menu, "type2");
                    DbgMenu_AddItem(menu, "type3");
                    DbgMenu_AddItem(menu, "type4");
                    DbgMenu_AddItem(menu, "type5");
                    DbgMenu_AddItem(menu, "type6");
                    g_miyazakiDemoMenuLevel = 0;
                }
                return 0;
            }
            case 5: SetScene(clCSSceneGetTitle_Create()); return 0;
            case 6: SetScene(clCSSceneNextRace_Create()); return 0;
            case 7: SetScene(clCSSceneCourceAdj_Create()); return 0;
            case 8:
                clMnLabelManager_Load(0); clMnLabel_Add(0);
                if (g_dbgMenuActive != 0) g_dbgMenuActive = 0;
                return 0;
            case 9:
            case 10: {
                void *menu = DbgMenu_OpenPopup(base + 0x5E4, 1);
                if (menu) {
                    DbgMenu_AddItem(menu, "MR");
                    DbgMenu_AddItem(menu, "DK");
                    DbgMenu_AddItem(menu, "WC");
                    DbgMenu_AddItem(menu, "PC");
                    DbgMenu_AddItem(menu, "KP");
                    DbgMenu_AddItem(menu, "RB");
                    g_miyazakiDemoMenuLevel = 0;
                }
                return 0;
            }
            case 11: {
                void *menu = DbgMenu_OpenPopup(base + 0x5F4, 1);
                if (menu) {
                    DbgMenu_AddItem(menu, base + 0x604);
                    DbgMenu_AddItem(menu, base + 0x610);
                    DbgMenu_AddItem(menu, base + 0x61C);
                    DbgMenu_AddItem(menu, base + 0x630);
                    DbgMenu_AddItem(menu, base + 0x63C);
                    DbgMenu_AddItem(menu, base + 0x648);
                    DbgMenu_AddItem(menu, "Rank");
                    DbgMenu_AddItem(menu, base + 0x654);
                    DbgMenu_AddItem(menu, base + 0x664);
                    DbgMenu_AddItem(menu, base + 0x670);
                    DbgMenu_AddItem(menu, base + 0x67C);
                    DbgMenu_AddItem(menu, "Loop");
                    g_miyazakiDemoMenuLevel = 0;
                }
                return 0;
            }
            }
            return 0;
        }
        case 11: DbgMenu_Pop(); break;
        }
        return 0;
    case 1: return SelectSubmenu(item, selection, base);
    case 3: return 0;
    case 4: return 0;
    case 2: ClearScene(); return 0;
    }
    return 0;
}

}

extern "C" void OSReport(const char *, ...);
// fakematch: uncalled diagnostic member preserves the original pooled labels,
// as clLineManager::PrintLines; its code and exception entry are dead-stripped.
void clMiyazaki::PrintPool(const char *format) {
    OSReport(format, "Ending Select");
    OSReport(format, "Type Select");
    OSReport(format, "Stage Select");
    OSReport(format, "Parts Select");
    OSReport(format, "Result GP");
    OSReport(format, "Result TA");
    OSReport(format, "Result Challenge");
    OSReport(format, "SpriteTest");
    OSReport(format, "TitleTest");
    OSReport(format, "GetItemTest");
    OSReport(format, "NextChallenge");
    OSReport(format, "YNWindow");
    OSReport(format, "MsgWindow");
    OSReport(format, "TARanking");
    OSReport(format, "ModeSelect");
    OSReport(format, "TimeZone Select");
    OSReport(format, "MIDNIGHT");
    OSReport(format, "Dir Select");
    OSReport(format, "Straight");
    OSReport(format, "Select State");
    OSReport(format, "Success Cups:1");
    OSReport(format, "Success Cups:2");
    OSReport(format, "Success Cups:3");
    OSReport(format, "Success Cups:4");
    OSReport(format, "Success Cups:5");
    OSReport(format, "Success Cups:6");
    OSReport(format, "Accolade");
    OSReport(format, "CardBrowse");
    OSReport(format, "PlayDemo");
    OSReport(format, "GetTitle");
    OSReport(format, "NextRace");
    OSReport(format, "CourceAdj");
    OSReport(format, "BattleWait");
    OSReport(format, "PartsTest");
    OSReport(format, "Symbol Select");
    OSReport(format, "AllSymbol");
    OSReport(format, "scene_data");
    OSReport(format, "Filter Select");
    OSReport(format, "ModelViewer");
    OSReport(format, " START  : Switch Mode");
    OSReport(format, "  X     : Draw Symbol Select");
    OSReport(format, "  Y     : FileList Filter Select");
    OSReport(format, "  R     : Load Model ");
    OSReport(format, "  B     : Exit ModelViewer");
    OSReport(format, "  %4.4f %4.4f");
    OSReport(format, "  Y     : Animetion Enable/Disable");
    OSReport(format, "  AX/Y  : Move");
    OSReport(format, "  L/R   : Zoom");
    OSReport(format, "//=================================================\n");
    OSReport(format, "static const stAreaData Area[] = {\n");
    OSReport(format, "    { %ff, %ff, %ff },\n");
    OSReport(format, "    AREA_FLAG_EXACT, 0.0f, 0.0f\n");
    OSReport(format, "%s SymbolList\n");
    OSReport(format, "Accel  : Play");
    OSReport(format, "Stream player");
    OSReport(format, "+--------------------+");
    OSReport(format, "|                    |");
    OSReport(format, " Volume:%d");
    OSReport(format, " Pitch :%d");
    OSReport(format, "Handle : Change Parameter");
    OSReport(format, "Voice player : MARIO");
    OSReport(format, "Voice player : LUIGI");
    OSReport(format, "Voice player : WARIO");
    OSReport(format, "Voice player : PEACH");
    OSReport(format, "Voice player : KOOPA");
    OSReport(format, "Voice player : KINOPIO");
    OSReport(format, "Voice player : DONKEY");
    OSReport(format, "Voice player : YOSHI");
    OSReport(format, "Voice player : PACMAN");
    OSReport(format, "Voice player : MSPACMAN");
    OSReport(format, "Voice player : MONSTER");
    OSReport(format, "Voice player : WALUIGI");
    OSReport(format, "Voice player : MAMETCH");
    OSReport(format, "LAUGHING");
    OSReport(format, "FX player : %s");
    OSReport(format, "Chara Select");
    OSReport(format, "MSPACMAN");
    OSReport(format, "Camera Type");
    OSReport(format, "Main Menu");
    OSReport(format, "SoundTest:FX");
    OSReport(format, "SoundTest:Voice");
    OSReport(format, "SoundTest:Stream");
    OSReport(format, "ConsoleTest");
    OSReport(format, "teSingleton<clMenuInput>");
    OSReport(format, "clMenuInput");
    OSReport(format, "clSceneInterface");
}
