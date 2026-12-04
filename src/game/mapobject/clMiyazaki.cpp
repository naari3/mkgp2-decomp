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

/* The scene the debug menu started, 0 while the menu shows. */
extern clSceneInterface *g_miyazakiScene;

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
extern const char lbl_806D923C[4];
extern void *lbl_803FDF28[], *lbl_803FDF40[];
extern int g_miyazakiExitRequest, g_miyazakiCloseHoldFrames, lbl_806D166C, lbl_806D1670;
void DbgConsole_Init();
Menu *DbgMenu_Push(const char *);
void DbgMenu_SetCallback(Menu *, void *);
void DbgMenu_AddItem(Menu *, const char *);
void clMiyazaki_MenuCallback();
ConsoleDisplay *PcbLink_GetInstance();
}
struct ConsoleInputData {
    void *vt;
    unsigned char enabled, flag5, flag6;
    int fields[8];
    ConsoleInputData() {
        vt=lbl_803FDF28;
        g_pInputState=(InputState *)this;
        vt=lbl_803FDF40;
        enabled=0;
        flag5=1;
        flag6=1;
        for (int i=0;i<8;i++) fields[i]=0;
    }
};

}
extern "C++" clMiyazaki *clMiyazaki_Create() {
    const char *s=create_view::lbl_80376220;
    return new clMiyazaki(s);
}
clMiyazaki::clMiyazaki(const char *s) {
        using namespace create_view;
        create_view::g_miyazakiExitRequest=0;
        g_miyazakiScene=0;
        create_view::g_miyazakiCloseHoldFrames=0;
        create_view::DbgConsole_Init();
        create_view::lbl_806D166C=0;
        create_view::lbl_806D1670=5;
        Menu *menu=create_view::DbgMenu_Push(s+0xb68);
        create_view::DbgMenu_SetCallback(menu,(void *)create_view::clMiyazaki_MenuCallback);
        create_view::DbgMenu_AddItem(menu,s+0xb74);
        create_view::DbgMenu_AddItem(menu,s+0xb84);
        create_view::DbgMenu_AddItem(menu,s+0xb94);
        create_view::DbgMenu_AddItem(menu,s+0x7d0);
        create_view::DbgMenu_AddItem(menu,s+0xba8);
        create_view::DbgMenu_AddItem(menu,create_view::lbl_806D923C);
        if (GetInput()==0) new ConsoleInputData;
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

struct VDel {
    virtual ~VDel();
};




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
    delete (view11::VDel *)g_pInputState;
    g_pInputState = 0;
}

namespace view10 {

extern "C++" {
void DbgConsole_Clear();
void CGameCoin_ProcessInput(InputState *);
void *GetInputManager();
clInputInterface *InputMgr_GetPlayer(void *, int);
extern int g_miyazakiCloseHoldFrames;
extern int g_miyazakiExitRequest;
extern unsigned char lbl_806CFBA1;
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
            if (++view10::g_miyazakiCloseHoldFrames >= 60) close = 1;
        } else {
            view10::g_miyazakiCloseHoldFrames = 0;
        }
        if (g_miyazakiScene->done != 0 || close) {
            g_miyazakiScene->Destroy();
            g_miyazakiScene = 0;
            view10::clMnLabelManager_Free();
            if (view10::lbl_806CFBA1 != 1) view10::lbl_806CFBA1 = 1;
        } else {
            view10::clMnLabelManager_Update();
            g_miyazakiScene->Update();
            view10::StatusOutput_Update(view10::PcbLink_GetInstance());
        }
        view10::clCSSceneAttract_DebugPrint();
    } else {
        view10::DbgMenu_Update();
    }
    if (view10::g_miyazakiExitRequest != 0) {
        switch (view10::g_miyazakiExitRequest) {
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
extern const char *g_miyazakiSoundBankNames[9];
extern const char lbl_806D91E0[8],lbl_806D91E8[8],lbl_806D91F0[8],lbl_806D91F8[8],lbl_806D9200[8],lbl_806D9208[8],lbl_806D9210[8],lbl_806D9218[8],lbl_806D9220[8],lbl_806D9228[8],lbl_806D9230[8],lbl_806D9238[4];
extern const char lbl_806D91CC[8],lbl_806D91D8[4],lbl_806D9154[8],lbl_806D915C[8],lbl_806D9164[8],lbl_806D916C[8],lbl_806D9174[8],lbl_806D917C[4],lbl_806D9180[4];
extern int g_miyazakiExitRequest,g_miyazakiFxBank,g_miyazakiFxCount,g_miyazakiViewerMode,g_miyazakiViewerTool,g_miyazakiViewerFilter,g_miyazakiAccelHeldFrames,g_miyazakiBrakeHeldFrames;
extern unsigned char g_miyazakiSoundVolume,g_miyazakiSoundParamLine,g_miyazakiViewerDrawNormals,lbl_806CFB85;
extern unsigned short g_miyazakiSoundPitch;
extern float lbl_806D1624;
extern const float lbl_806D91B0;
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
/* The three sub-menu builders are inline helpers with their own Menu*
 * locals: as caller locals (one shared `menu`) the allocator numbered them
 * below the loop temps and swapped r29/r30/r31 (regfix diag, 11-09). */
static inline void CreateNumberMenu(const char *name) {
    Menu *m=DbgMenu_Push(name);
    DbgMenu_SetCallback(m,(void *)MiyazakiConsole_OnNumberMenu);
    char text[16];
    for (int i=0;i<21;i++) {
        sprintf(text,lbl_806D91CC,i);
        DbgMenu_AddItem(m,text);
    }
}
static inline void CreateBankMenu(const char *name) {
    Menu *m=DbgMenu_OpenPopup(name,1);
    if (m!=0) {
        for (int i=0;i<9;i++) DbgMenu_AddItem(m,g_miyazakiSoundBankNames[i]);
    }
}
static inline void AddSoundKinds(Menu *m,const char *s) {
    DbgMenu_AddItem(m,lbl_806D91E0);
    DbgMenu_AddItem(m,lbl_806D91E8);
    DbgMenu_AddItem(m,lbl_806D91F0);
    DbgMenu_AddItem(m,lbl_806D91F8);
    DbgMenu_AddItem(m,lbl_806D9200);
    DbgMenu_AddItem(m,lbl_806D9208);
    DbgMenu_AddItem(m,lbl_806D9210);
    DbgMenu_AddItem(m,lbl_806D9218);
    DbgMenu_AddItem(m,lbl_806D9220);
    DbgMenu_AddItem(m,s+0xb50);
    DbgMenu_AddItem(m,lbl_806D9228);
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
    if (DVDOpenDir(lbl_806D917C,&dir)!=1) return true;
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
            if (strstr(entry.name,lbl_806D9180)!=0) DbgMenu_AddItem(m,entry.name);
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
                    DbgMenu_AddItem(m,lbl_806D9230);
                    DbgMenu_AddItem(m,lbl_806D9238);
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
                        sprintf(title,lbl_806D91D8,id);
                        DbgMenu_AddItem(menu,title);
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
            lbl_806D1624=lbl_806D91B0;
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
        case 4: {
            g_characterId=sub;
            Menu *m=DbgMenu_Push(lbl_806D9154);
            DbgMenu_SetCallback(m,(void *)MiyazakiConsole_OnCharacterMenu);
            DbgMenu_AddItem(m,s+0x738);
            DbgMenu_AddItem(m,s+0x744);
            DbgMenu_AddItem(m,lbl_806D915C);
            DbgMenu_AddItem(m,lbl_806D9164);
            DbgMenu_AddItem(m,s+0x750);
            DbgMenu_AddItem(m,s+0x75c);
            DbgMenu_AddItem(m,s+0x768);
            DbgMenu_AddItem(m,s+0x774);
            DbgMenu_AddItem(m,lbl_806D916C);
            DbgMenu_AddItem(m,lbl_806D9174);
            DbgMenu_AddItem(m,s+0x780);
            DbgMenu_AddItem(m,s+0x78c);
            PlayerData_Reset(&g_playerData,1);
            break;
        }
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
extern const char lbl_806D91D4[4];
extern unsigned int g_miyazakiFxHandle;
extern unsigned char g_miyazakiSoundVolume, g_miyazakiSoundParamLine;
extern unsigned short g_miyazakiSoundPitch;
extern int g_miyazakiVoiceCharacter, g_miyazakiFxBank;
extern int lbl_806D166C, lbl_806D1670;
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
static const unsigned int consoleData_57C[13] = {215, 236, 257, 278, 299, 321, 342, 363, 384, 405, 426, 448, 469};
static inline int MenuBottom(Menu *m) {
    if (m==0) return 0;
    if (m->count<9) return m->count+3;
    return 12;
}
static inline void SoundMenuDraw() {
    DbgConsole_Printf(lbl_806D166C+15,lbl_806D1670+2,"+--------------------+");
    DbgConsole_Printf(lbl_806D166C+15,lbl_806D1670+3,"|                    |");
    DbgConsole_Printf(lbl_806D166C+15,lbl_806D1670+4,"|                    |");
    DbgConsole_Printf(lbl_806D166C+15,lbl_806D1670+5,"+--------------------+");
    DbgConsole_Printf(lbl_806D166C+16,lbl_806D1670+3," Volume:%d",g_miyazakiSoundVolume);
    DbgConsole_Printf(lbl_806D166C+16,lbl_806D1670+4," Pitch :%d",g_miyazakiSoundPitch);
    {
        int line=g_miyazakiSoundParamLine;
        int y=lbl_806D1670;
        int x=lbl_806D166C;
        DbgConsole_Printf(x+16,line+(y+3),lbl_806D91D4);
    }
    {
        Menu *m=g_dbgMenuTop;
        int x=lbl_806D166C;
        int y=lbl_806D1670;
        int bottom=MenuBottom(m);
        DbgConsole_Printf(x,y+bottom,"Accel  : Play");
    }
    {
        Menu *m=g_dbgMenuTop;
        int x=lbl_806D166C;
        int y=lbl_806D1670;
        int bottom=MenuBottom(m);
        DbgConsole_Printf(x,y+bottom+1,"Handle : Change Parameter");
    }
}


/* ---- MiyazakiConsole_OpenVoicePlayer: voice player menu (was miyazakiconsole/fn_8017EFFC.cpp) ---- */
extern "C++" {
extern const char *g_miyazakiVoiceMenuItems[21];
int sprintf(char *, const char *, ...);
Menu *DbgMenu_Push(const char *);
void DbgMenu_SetCallback(Menu *, void *);
void DbgMenu_AddItem(Menu *, const char *);
}

/* ---- MiyazakiConsole_FxPlayerMenu: FX player menu (was miyazakiconsole/fn_8017F1E8.cpp) ---- */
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

namespace view6 {
extern "C++" {
typedef struct Node {
    char pad[0x38];
    unsigned int idx;
} Node;

extern unsigned int g_miyazakiStreamHandle;
extern unsigned char g_miyazakiSoundVolume;
extern Node *g_dbgMenuTop;
extern void *lbl_806D166C;
extern char *lbl_806D1670;
extern const char lbl_80376B88[];
extern void clStream_stop(int);
extern void clStream_StopAll(void);
extern void ClSound_PlayBgmStream(int slot, int id);
extern void clStream_setVolume(int slot, int vol);
extern void DbgMenu_Pop(void);
extern void DbgConsole_Printf(void *, char *, const char *, ...);

int MiyazakiConsole_OnNumberMenu(int msg, int a1, int arg, int a3, int sub) {
    int ofs;
    Node *node;
    void *dst;
    char *buf;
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
        dst = lbl_806D166C;
        buf = lbl_806D1670;
        if (node == 0) {
            ofs = 0;
        } else if (node->idx < 9) {
            ofs = node->idx + 3;
        } else {
            ofs = 12;
        }
        DbgConsole_Printf(dst, buf + ofs, lbl_80376B88, ofs);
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
extern clPathNode *g_miyazakiPathHead;
extern clPathNode *g_miyazakiPathCurrent;
extern unsigned int g_miyazakiViewerMode;
extern clCamera *g_miyazakiViewerCamera;
extern float g_miyazakiViewerRoll;
extern clNormal3D *g_miyazakiViewerModel;
extern float lbl_806D1624;
extern int g_miyazakiViewerDrawId;
extern float lbl_806CFB80;
extern unsigned char g_miyazakiViewerDrawNormals;
extern Vec3f g_miyazakiViewerEye;
extern Vec3f g_miyazakiViewerDir;
extern const char lbl_80376B78[];
extern char lbl_806D91C0[5];
extern char lbl_806D91C8[2];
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
            DebugPrintf(lbl_806D91C0, s);
        }
        DebugPrintf(lbl_806D91C8);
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
extern clPathNode *g_miyazakiPathHead;
extern clPathNode *g_miyazakiPathCurrent;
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
                    DebugPrintf(lbl_806D9194);
                    for (i = 0, point = node->points; i < 4; i++, point++) {
                        DebugPrintf(base + 0x91C, point->x, point->y, point->z);
                    }
                    DebugPrintf(base + 0x934);
                    DebugPrintf(lbl_806D919C);
                    node = node->next;
                }
                DebugPrintf(lbl_806D91A4);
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
                    if (axis > lbl_806D9188 || axis < lbl_806D918C) {
                        sel->points[sel->index].x += lbl_806D91A8 * (lbl_806D9190 * axis);
                    }
                    axis = input->GetDefaultFloat();
                    if (axis > lbl_806D9188 || axis < lbl_806D918C) {
                        sel->points[sel->index].z -= lbl_806D91A8 * (lbl_806D9190 * axis);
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
    if (input->GetAccelerator() > lbl_806D9188) {
        if (g_miyazakiAccelHeldFrames == 0) right = 1;
        g_miyazakiAccelHeldFrames++;
    } else g_miyazakiAccelHeldFrames = 0;
    if (input->GetBrake() > lbl_806D9188) {
        if (g_miyazakiBrakeHeldFrames == 0) left = 1;
        g_miyazakiBrakeHeldFrames++;
    } else g_miyazakiBrakeHeldFrames = 0;
    if (g_miyazakiViewerTool == 0) return;
    if (g_miyazakiViewerTool == 1) {
        if (input->IsPressed(8)) g_miyazakiViewerDrawNormals = !g_miyazakiViewerDrawNormals;
        MapDebugMoveCamera(input);
        float amount = input->GetAccelerator();
        if (amount > lbl_806D9188) {
            Vec3f delta;
            delta.x = g_miyazakiViewerDir.x * amount;
            delta.y = g_miyazakiViewerDir.y * amount;
            delta.z = g_miyazakiViewerDir.z * amount;
            g_miyazakiViewerEye.x += lbl_806D9190 * delta.x;
            g_miyazakiViewerEye.y += lbl_806D9190 * delta.y;
            g_miyazakiViewerEye.z += lbl_806D9190 * delta.z;
        }
        amount = input->GetBrake();
        if (amount > lbl_806D9188) {
            Vec3f delta;
            delta.x = g_miyazakiViewerDir.x * amount;
            delta.y = g_miyazakiViewerDir.y * amount;
            delta.z = g_miyazakiViewerDir.z * amount;
            g_miyazakiViewerEye.x -= lbl_806D9190 * delta.x;
            g_miyazakiViewerEye.y -= lbl_806D9190 * delta.y;
            g_miyazakiViewerEye.z -= lbl_806D9190 * delta.z;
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
        interest.x = lbl_806D91AC * g_miyazakiViewerDir.x + g_miyazakiViewerEye.x;
        interest.y = lbl_806D91AC * g_miyazakiViewerDir.y + g_miyazakiViewerEye.y;
        interest.z = lbl_806D91AC * g_miyazakiViewerDir.z + g_miyazakiViewerEye.z;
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
extern const char lbl_806D917C[3], lbl_806D9180[5];
extern const char *g_miyazakiFileFilters[37];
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
                if (DVDOpenDir(lbl_806D917C, &dir) != 1) return;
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
                        if (strstr(entry.name, lbl_806D9180)) DbgMenu_AddItem(menu, entry.name);
                    }
                }
                DVDCloseDir(&dir);
}

static inline unsigned char MapDebugFindFile(char *dst, unsigned int index) {
    DVDDir dir;
    DVDDirEntry entry;
    if (dst == 0) return 0;
    unsigned int count = 0;
    if (DVDOpenDir(lbl_806D917C, &dir) != 1) return 0;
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
            if (strstr(entry.name, lbl_806D9180)) {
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
                    lbl_806D162C = 1;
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
                lbl_806D162C = 2;
                for (int i = 0; i < 37; i++) DbgMenu_AddItem(menu, g_miyazakiFileFilters[i]);
            }
            break;
        }
        }
        return 0;
    case 1:
        switch (lbl_806D162C) {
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
        lbl_806D162C = 0;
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
            if (lbl_806CFBA1 != 1) lbl_806CFBA1 = 1;
            lbl_806CFB85 = 1;
        }
        return 0;
    }
    return 0;
}

}

namespace view0 {

extern "C++" {
extern unsigned char lbl_806CFBA1;
extern int g_characterId;
extern PlayerData g_playerData;
extern int g_miyazakiDemoMenuLevel, g_miyazakiDemoSelection;
extern int g_cupId, g_longRoundFlag, g_courseVariantIdx;
extern const char lbl_80376220[];
extern float lbl_806D9080;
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
extern const char lbl_806D9000[7];
extern const char lbl_806D9008[7];
extern const char lbl_806D9010[7];
extern const char lbl_806D9018[7];
extern const char lbl_806D9020[7];
extern const char lbl_806D9028[7];
extern const char lbl_806D9030[7];
extern const char lbl_806D9038[7];
extern const char lbl_806D9040[7];
extern const char lbl_806D9048[7];
extern const char lbl_806D9050[7];
extern const char lbl_806D9058[7];
extern const char lbl_806D9060[7];
extern const char lbl_806D9068[7];
extern const char lbl_806D9070[7];
extern const char lbl_806D9078[7];
extern const char lbl_806D9084[6];
extern const char lbl_806D908C[6];
extern const char lbl_806D9094[6];
extern const char lbl_806D909C[6];
extern const char lbl_806D90A4[6];
extern const char lbl_806D90AC[6];
extern const char lbl_806D90B4[3];
extern const char lbl_806D90B8[3];
extern const char lbl_806D90BC[3];
extern const char lbl_806D90C0[3];
extern const char lbl_806D90C4[3];
extern const char lbl_806D90C8[3];
extern const char lbl_806D90CC[5];
extern const char lbl_806D90D4[5];
extern const char lbl_806D90DC[5];
extern const char lbl_806D90E4[8];
extern const char lbl_806D90EC[6];
extern const char lbl_806D90F4[5];
extern const char lbl_806D90FC[8];
extern const char lbl_806D9104[8];
extern const char lbl_806D910C[6];
extern const char lbl_806D9114[8];
extern const char lbl_806D911C[5];
extern const char lbl_806D9124[7];
extern const char lbl_806D912C[7];
extern const char lbl_806D9134[7];
extern const char lbl_806D913C[7];
extern const char lbl_806D9144[7];
extern const char lbl_806D914C[7];
extern const char lbl_806D9154[8];
extern const char lbl_806D915C[8];
extern const char lbl_806D9164[7];
extern const char lbl_806D916C[8];
extern const char lbl_806D9174[7];
extern const char lbl_806D917C[2];
extern const char lbl_806D9180[5];
extern const char lbl_806D9194[5];
extern const char lbl_806D919C[6];
extern const char lbl_806D91A4[4];
extern const char lbl_806D91C0[5];
extern const char lbl_806D91C8[2];
extern const char lbl_806D91CC[8];
extern const char lbl_806D91D4[2];
extern const char lbl_806D91D8[8];
extern const char lbl_806D91E0[6];
extern const char lbl_806D91E8[6];
extern const char lbl_806D91F0[6];
extern const char lbl_806D91F8[6];
}

static inline void ClearScene() {
    if (g_miyazakiScene) {
        delete g_miyazakiScene;
        g_miyazakiScene = 0;
    }
    if (lbl_806CFBA1 != 1) lbl_806CFBA1 = 1;
}
static inline void SetScene(clSceneInterface *scene) {
    g_miyazakiScene = scene;
    if (lbl_806CFBA1 != 0) lbl_806CFBA1 = 0;
}

static inline void SelectCharacterMenu(const char *base) {
    void *menu = DbgMenu_OpenPopup(base + 0x6C8, 1);
    if (menu) {
        DbgMenu_AddItem(menu, lbl_806D9124);
        DbgMenu_AddItem(menu, lbl_806D912C);
        DbgMenu_AddItem(menu, lbl_806D9134);
        DbgMenu_AddItem(menu, lbl_806D913C);
        DbgMenu_AddItem(menu, lbl_806D9144);
        DbgMenu_AddItem(menu, lbl_806D914C);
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
                DbgMenu_AddItem(menu, lbl_806D90DC);
                DbgMenu_AddItem(menu, lbl_806D90E4);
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
                DbgMenu_AddItem(menu, lbl_806D90EC);
                DbgMenu_AddItem(menu, lbl_806D90F4);
                g_miyazakiDemoMenuLevel = 1;
            }
            break;
        }
        case 1: {
            g_longRoundFlag = selection;
            void *menu = DbgMenu_OpenPopup(base + 0x694, 1);
            if (menu) {
                DbgMenu_AddItem(menu, lbl_806D90FC);
                DbgMenu_AddItem(menu, lbl_806D9104);
                DbgMenu_AddItem(menu, lbl_806D910C);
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
                DbgMenu_AddItem(menu, lbl_806D9114);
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
                    DbgMenu_AddItem(menu, lbl_806D911C);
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
                    DbgMenu_AddItem(menu, lbl_806D9084);
                    DbgMenu_AddItem(menu, lbl_806D908C);
                    DbgMenu_AddItem(menu, lbl_806D9094);
                    DbgMenu_AddItem(menu, lbl_806D909C);
                    DbgMenu_AddItem(menu, lbl_806D90A4);
                    DbgMenu_AddItem(menu, lbl_806D90AC);
                    g_miyazakiDemoMenuLevel = 0;
                }
                return 0;
            }
            case 4: {
                void *menu = DbgMenu_OpenPopup(base + 0x5D8, 1);
                if (menu) {
                    DbgMenu_AddItem(menu, lbl_806D9084);
                    DbgMenu_AddItem(menu, lbl_806D908C);
                    DbgMenu_AddItem(menu, lbl_806D9094);
                    DbgMenu_AddItem(menu, lbl_806D909C);
                    DbgMenu_AddItem(menu, lbl_806D90A4);
                    DbgMenu_AddItem(menu, lbl_806D90AC);
                    g_miyazakiDemoMenuLevel = 0;
                }
                return 0;
            }
            case 5: SetScene(clCSSceneGetTitle_Create()); return 0;
            case 6: SetScene(clCSSceneNextRace_Create()); return 0;
            case 7: SetScene(clCSSceneCourceAdj_Create()); return 0;
            case 8:
                clMnLabelManager_Load(0); clMnLabel_Add(0);
                if (lbl_806CFBA1 != 0) lbl_806CFBA1 = 0;
                return 0;
            case 9:
            case 10: {
                void *menu = DbgMenu_OpenPopup(base + 0x5E4, 1);
                if (menu) {
                    DbgMenu_AddItem(menu, lbl_806D90B4);
                    DbgMenu_AddItem(menu, lbl_806D90B8);
                    DbgMenu_AddItem(menu, lbl_806D90BC);
                    DbgMenu_AddItem(menu, lbl_806D90C0);
                    DbgMenu_AddItem(menu, lbl_806D90C4);
                    DbgMenu_AddItem(menu, lbl_806D90C8);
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
                    DbgMenu_AddItem(menu, lbl_806D90CC);
                    DbgMenu_AddItem(menu, base + 0x654);
                    DbgMenu_AddItem(menu, base + 0x664);
                    DbgMenu_AddItem(menu, base + 0x670);
                    DbgMenu_AddItem(menu, base + 0x67C);
                    DbgMenu_AddItem(menu, lbl_806D90D4);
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
