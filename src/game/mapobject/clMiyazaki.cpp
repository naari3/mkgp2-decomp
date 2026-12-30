/* Original console TU: 0x8017CE1C..0x8017FF10.
 * Deferred generation uses reverse source order.
 * clMiyazaki owns its compiler-emitted vtable, base list and RTTI records.
 */
#include "game/SoundIds.h"
#include "game/types/SceneLightSlot.h"
#include "game/clsound/ClSound.h"
#include "game/DegToRad.h"
#include "game/InputButtons.h"
#include "game/types/HSD_JObj.h"
#include "game/types/HSD_RenderMode.h"
#include "game/types/InputManager.h"
#include "game/GameIds.h"
#include "game/FlowScene.h"
#include "game/PlayerData.h"
#include "dolphin/dvd.h"

#include "game/types/Vec.h"
#include "game/miyazakiconsole/miyazakiconsole.h"

#include "game/miyazakiconsole/DbgMenu.h"
#include "game/types/clButtonLamp.h"
#include "game/clCSSceneAttract.h"
#include "sysdolphin/baselib/state.h"
#include "game/clJobRunner.h"
/* No key function, as in the original: the weak table's type name
 * ("clSceneInterface") is the last string of this unit. */
#include "game/types/clSceneInterface.h"
/* The menu input singleton is constructed and deleted here with the
 * header's inline destructors, so the unit carries weak copies of them and
 * of the tables; the linker keeps clTestMode.cpp's, and only the type
 * names stay behind at the end of this unit's .rodata
 * ("teSingleton<clMenuInput>", "clMenuInput"). */
#include "game/types/clMenuInput.h"
#include "game/types/clMnSystem01Battle.h"
#include "game/SceneDrawList.h"
#include "dolphin/gx/GXManage.h"
#include "game/clGame.h"
#include "game/TransparentDraw.h"
#include "game/clRom.h"
#include "sysdolphin/baselib/archive.h"
#include "game/clNormal3D.h"
#include "game/clCSSceneCreators.h"
#include "game/Backup.h"

#include "libc/stdio.h"
#include "game/types/operator_new.h"
#include "game/clMnSystem.h"
#include "game/clMnLabel.h"
#include "game/SpriteHandle.h"
#include "game/types/clCamera.h"
#include "sysdolphin/baselib/cobj.h"
#include "libc/string.h"
#include "sysdolphin/baselib/jobj.h"
#include "game/Profiler.h"
#include "game/miyazakishare/DListUtil.h"
#include "game/types/clInputInterface.h"
#include "game/InputMgr.h"
#include "game/SafeDelete.h"
#include "game/types/Vec3c.h"
#include "game/shared_param_table.h"
#include "game/speed_curves.h"

/* One area of the model viewer's area editor (0x38 bytes): its four corners,
 * the selected corner, and the next area. MapDebugEditOrPrint prints them as
 * a stAreaData table. */
struct clAreaNode {
    Vec points[4];
    int index;
    clAreaNode *next;

    clAreaNode() {
        next = 0;
        for (int i = 0; i < 4; i++) {
            SetVec(&points[i], 0.0f, 0.0f, 0.0f);
        }
        index = 0;
    }
    ~clAreaNode() {}
    void Append(clAreaNode *n);
};

/* The lines of the main menu, in the order the constructor adds them; any
 * other ("Exit") leaves the console. */
enum MainMenuLine {
    MAINMENU_FX,
    MAINMENU_VOICE,
    MAINMENU_STREAM,
    MAINMENU_MODEL_VIEWER,
    MAINMENU_CONSOLE
};

/* The lines of the "Console" menu, in OpenConsoleMenu's order. */
enum ConsoleLine {
    CONSOLE_ACCOLADE,
    CONSOLE_CARD_BROWSE,
    CONSOLE_ATTRACT,
    CONSOLE_ENDING,
    CONSOLE_PLAY_DEMO,
    CONSOLE_GET_TITLE,
    CONSOLE_NEXT_RACE,
    CONSOLE_COURSE_ADJ,
    CONSOLE_ITEM_SEL,
    CONSOLE_TA_WAIT,
    CONSOLE_BATTLE_WAIT,
    CONSOLE_PARTS_TEST
};

/* What the pad does in the model viewer (g_miyazakiViewerTool). The help
 * line says START switches it, but nothing in this build does. */
enum ViewerTool {
    VIEWER_FILES,  /* the file list has the pad */
    VIEWER_CAMERA, /* moves the camera */
    VIEWER_AREA    /* moves the camera and edits the areas */
};

/* The popup open over the viewer's file list (g_miyazakiViewerPopupKind). */
enum ViewerPopup {
    VIEWER_POPUP_NONE,
    VIEWER_POPUP_SYMBOL, /* which part of the model to draw */
    VIEWER_POPUP_FILTER  /* which files to list */
};

/* Defined below. */
extern clCamera *g_miyazakiViewerCamera;
extern clNormal3D *g_miyazakiViewerModel;
extern unsigned int g_miyazakiViewerMode;
extern int g_miyazakiViewerTool, g_miyazakiViewerPopupKind, g_miyazakiViewerFilter;
extern int g_miyazakiAccelHeldFrames, g_miyazakiBrakeHeldFrames;
extern clAreaNode *g_miyazakiAreaHead, *g_miyazakiAreaCurrent;
extern Vec g_miyazakiViewerEye, g_miyazakiViewerDir;

/* Unlinks and frees a node of the area list; the current node becomes the
 * one before it (the new head when it was the head). */
static inline void MapDebugRemoveNode(clAreaNode *node) {
    if (node == 0) return;
    clAreaNode *prev = g_miyazakiAreaHead;
    if (node == prev) {
        g_miyazakiAreaHead = node->next;
        delete node;
        g_miyazakiAreaCurrent = g_miyazakiAreaHead;
        return;
    }
    while (prev->next) {
        clAreaNode *p = prev->next;
        if (p == node) {
            clAreaNode *next = p->next;
            delete p;
            prev->next = next;
            g_miyazakiAreaCurrent = prev;
            return;
        }
        prev = p;
    }
}

/* Selects the current area's first corner and puts the eye over it. */
static inline void MapDebugSelectStart() {
    clAreaNode *node = g_miyazakiAreaCurrent;
    if (node) {
        node->index = 0;
        g_miyazakiViewerEye.x = node->points[0].x;
        g_miyazakiViewerEye.z = node->points[0].z;
    }
}

/* Moves the viewer's eye with the stick (20 a frame at full tilt): across
 * and forward from above (mode 1), across and up from the front. */
static inline void MapDebugMoveCamera(clInputInterface *input) {
    float axis = input->GetSteering();
    if (axis > 0.2f || axis < (-0.2f)) {
        if (g_miyazakiViewerMode == 1) g_miyazakiViewerEye.x += 20.0f * axis;
        else g_miyazakiViewerEye.x += 20.0f * axis;
    }
    axis = input->GetSecondAxis();
    if (axis > 0.2f || axis < (-0.2f)) {
        if (g_miyazakiViewerMode == 1) g_miyazakiViewerEye.z -= 20.0f * axis;
        else g_miyazakiViewerEye.y += 20.0f * axis;
    }
}

/* The console's initialised small data (.sdata 0x806CFB70..0x806CFB88), in
 * address order: sound handles and settings, then viewer state. */
extern "C" {
unsigned int g_miyazakiFxHandle = 0xFFFFFFFF;
unsigned int g_miyazakiStreamHandle = 0xFFFFFFFF;
unsigned char g_miyazakiSoundVolume = 0x7F;
unsigned short g_miyazakiSoundPitch = 0x2000;
int g_miyazakiViewerDrawId = -1;
/* The viewer's animation rate (like g_miyazakiViewerFrame only set, on entry
 * and model load; nothing in this build reads them). */
float g_miyazakiViewerFrameRate = 1.0f;
/* Whether the viewer's model animates. */
bool g_miyazakiViewerAnimOn = 1;
/* Whether the debug menu is up with the viewer (set on entry; on exit a 0
 * brings the menu back). */
unsigned char g_miyazakiViewerMenuShown = 1;
}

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
clCamera *g_miyazakiViewerCamera;
float g_miyazakiViewerRoll;
clNormal3D *g_miyazakiViewerModel;
float g_miyazakiViewerFrame;
int g_miyazakiViewerTool;
int g_miyazakiViewerPopupKind;
int g_miyazakiViewerFilter;
int g_miyazakiAccelHeldFrames;
int g_miyazakiBrakeHeldFrames;
clAreaNode *g_miyazakiAreaHead;
clAreaNode *g_miyazakiAreaCurrent;
/* The "Console" menu's popups open one after another: which one is open, and
 * the line picked in the first. */
int g_miyazakiPopupLevel;
int g_miyazakiPopupSelection;
Vec g_miyazakiViewerEye;
Vec g_miyazakiViewerDir;

/* The console's menu tables, below. */
extern const char *g_miyazakiSoundBankNames[9];
extern const char *g_miyazakiVoiceMenuItems[21];
extern const char *g_miyazakiFileFilters[37];

/* The menu callbacks. */
int clMiyazaki_MenuCallback(int msg, void *user, int cursor, int onTop, unsigned int value);
int MiyazakiConsole_StreamPlayerMenu(int msg, void *user, int cursor, int onTop, unsigned int value);
int MiyazakiConsole_FxPlayerMenu(int msg, void *user, int cursor, int onTop, unsigned int value);
int MiyazakiConsole_VoicePlayerMenu(int msg, void *user, int cursor, int onTop, unsigned int value);
int MiyazakiConsole_OnConsoleMenu(int msg, void *user, int cursor, int onTop, unsigned int value);
int MapDebug_OnFileMenu(int msg, void *user, int cursor, int onTop, unsigned int value);

void MiyazakiConsole_OpenVoicePlayer(unsigned int character);
void MiyazakiConsole_LoadModel(const char *name);
void MapDebug_UpdateEdit();

struct clMiyazaki : clJobRunner {
    int unused;
    inline clMiyazaki();
    virtual int Update();
    virtual void Draw();
    virtual ~clMiyazaki();
};

clMiyazaki *clMiyazaki_Create() {
    return new clMiyazaki;
}
clMiyazaki::clMiyazaki() {
    g_miyazakiExitRequest = 0;
    g_miyazakiScene = 0;
    g_miyazakiCloseHoldFrames = 0;
    DbgConsole_Init();
    g_dbgMenuX = 0;
    g_dbgMenuY = 5;
    Menu *menu = DbgMenu_Push("Main Menu");
    menu->SetCallback(clMiyazaki_MenuCallback);
    menu->AddItem("SoundTest:FX");
    menu->AddItem("SoundTest:Voice");
    menu->AddItem("SoundTest:Stream");
    menu->AddItem("ModelViewer");
    menu->AddItem("ConsoleTest");
    menu->AddItem("Exit");
    if (teSingleton<clMenuInput>::GetInstance() == 0) new clMenuInput;
    if (teSingleton<clMenuInput>::GetInstance() != 0) {
        teSingleton<clMenuInput>::GetInstance()->SetEnabled(1);
    }
    clButtonLamp::GetInstance()->SetEnabled(1);
}

clMiyazaki::~clMiyazaki() {
    clButtonLamp::Destroy();
    if (g_miyazakiScene != 0) {
        g_miyazakiScene->Destroy();
        g_miyazakiScene = 0;
    }
    DbgMenu_CloseAll();
    DbgConsole_Free();
    teSingleton<clMenuInput>::DeleteInstance();
}

/* Runs the scene the console opened, closing it when it ends or the cancel
 * button is held for 60 frames, or else the console menus; leaves for the
 * menu flow once an exit was asked for. */
int clMiyazaki::Update() {

    DbgConsole_Clear();
    if (teSingleton<clMenuInput>::GetInstance() != 0) teSingleton<clMenuInput>::GetInstance()->ProcessInput();
    if (g_miyazakiScene != 0) {
        unsigned char close = 0;
        if (GetInputManager()->GetPlayer(0)->IsHeld(INPUT_CANCEL)) {
            if (++g_miyazakiCloseHoldFrames >= 60) close = 1;
        } else {
            g_miyazakiCloseHoldFrames = 0;
        }
        if (g_miyazakiScene->done != 0 || close) {
            g_miyazakiScene->Destroy();
            g_miyazakiScene = 0;
            clMnLabelManager_Free();
            if (g_dbgMenuActive != 1) g_dbgMenuActive = 1;
        } else {
            clMnLabelManager_Update();
            g_miyazakiScene->Update();
            clButtonLamp::GetInstance()->Update();
        }
        clCSSceneAttract_DebugPrint();
    } else {
        DbgMenu_Update();
    }
    if (g_miyazakiExitRequest != 0) {
        switch (g_miyazakiExitRequest) {
        case 1:
            return FLOWJUMP_MENU;
        }
    }
    return FLOWJUMP_STAY;
}

/* The console scene (with its labels) or the menus and console text. */
void clMiyazaki::Draw() {

    if (g_miyazakiScene != 0) {
        clMnLabelManager_Draw();
        g_miyazakiScene->Draw();
    }
    SpriteHandle_DrawAllLayersThunk2();
    DbgMenu_DrawAll();
    if (g_miyazakiScene == 0) {
        DbgConsole_Flush();
    }
    HSD_StateInvalidate(HSD_STATE_EVERY_GROUP);
}

/* Plain static helpers defined further down, each next to the handler it
 * installs: the deferred compile generates them there (their strings land
 * in the pool at that point) and still inlines them here. */
static void OpenConsoleMenu(unsigned int character,Menu *&m);
/* The sub-menu builders are inline helpers with their own Menu*
 * locals: as caller locals (one shared `menu`) the allocator numbered them
 * below the loop temps and swapped r29/r30/r31 (regfix diag, 11-09). */
static void OpenStreamPlayer();
static void OpenFxPlayer(unsigned int bank);
static inline void OpenBankPopup(const char *name) {
    Menu *m = DbgMenu_OpenPopup(name, 1);
    if (m != 0) {
        for (int i = 0; i < 9; i++) m->AddItem(g_miyazakiSoundBankNames[i]);
    }
}

/* The characters by their original names, without Waluigi and Mametchi. */
inline void Menu::AddCharacters() {
    AddItem("MARIO");
    AddItem("LUIGI");
    AddItem("WARIO");
    AddItem("PEACH");
    AddItem("KOOPA");
    AddItem("KINOPIO");
    AddItem("DONKEY");
    AddItem("YOSHI");
    AddItem("PACMAN");
    AddItem("MSPACMAN");
    AddItem("MONSTER");
}

/* The character to hear or to open the "Console" menu for. */
static inline void OpenCharacterPopup() {
    Menu *m = DbgMenu_OpenPopup("Chara Select", 1);
    if (m != 0) m->AddCharacters();
}

/* Pushes the model viewer's file menu: every .dat file in the disc's root
 * whose name starts with the filter's letter (1..26, either case) or digit
 * (27..36), all of them with filter 0. */
static inline bool OpenFileMenu(Menu *&m) {
    m = DbgMenu_Push("ModelViewer");
    if (m == 0) return false;
    m->SetCallback(MapDebug_OnFileMenu);
    m->Clear();
    DVDDir dir;
    DVDDirEntry entry;
    if (DVDOpenDir("/", &dir) != 1) return true;
    while (DVDReadDir(&dir, &entry) != 0) {
        if (entry.isDir == 0) {
            if (g_miyazakiViewerFilter != 0) {
                if (g_miyazakiViewerFilter <= 26) {
                    signed char upper = (signed char)(g_miyazakiViewerFilter + ('A' - 1));
                    signed char lower = (signed char)(g_miyazakiViewerFilter + ('a' - 1));
                    signed char first = entry.name[0];
                    if (first != upper && first != lower) continue;
                } else if (g_miyazakiViewerFilter <= 36) {
                    if (entry.name[0] != (signed char)(g_miyazakiViewerFilter + ('0' - 27))) continue;
                }
            }
            if (strstr(entry.name, ".dat") != 0) m->AddItem(entry.name);
        }
    }
    DVDCloseDir(&dir);
    return true;
}

/* The shared header tables every unit that included them carries (nothing
 * here reads them), then the console's sound bank tables. */
/* Console menu tables (.data 0x80491768). */
const char *g_miyazakiSoundBankNames[9] = {
    "SOUNDTEST",
    "SYSTEM",
    "JINGLE",
    "MAP",
    "RACE",
    "CHARACTOR",
    "GROUND",
    "ITEM",
    "MINI GAME",
};

/* The first and last sound effect id of each of the nine fx banks (the
 * banks the sound player menu lists). */
struct FxIdRange { unsigned int first, last; };
static const FxIdRange fxBankIdRanges[9] = {
    { 0, 0 }, { 1, 24 }, { 28, 33 }, { 36, 58 }, { 69, 79 },
    { 80, 107 }, { 115, 126 }, { 128, 203 }, { 213, 214 },
};

/* The console's main menu: decide opens the stream player, or the bank,
 * character or camera popup for its line (any other line exits), and the
 * popup's choice opens that sound player, the model viewer or the "Console"
 * menu. */
int clMiyazaki_MenuCallback(int msg, void *, int cursor, int, unsigned int value) {
    Menu *menu;
    switch (msg) {
    case DBGMENU_MSG_KEY:
        switch (value) {
        case DBGMENU_KEY_DECIDE:
            switch (cursor) {
            case MAINMENU_FX: {
                OpenBankPopup("Type Select");
                break;
            }
            case MAINMENU_VOICE: {
                OpenCharacterPopup();
                break;
            }
            case MAINMENU_STREAM: {
                OpenStreamPlayer();
                break;
            }
            case MAINMENU_MODEL_VIEWER: {
                Menu *m = DbgMenu_OpenPopup("Camera Type", 1);
                if (m != 0) {
                    m->AddItem("Front");
                    m->AddItem("Top");
                }
                break;
            }
            case MAINMENU_CONSOLE: {
                OpenCharacterPopup();
                break;
            }
            default: g_miyazakiExitRequest = 1; break;
            }
            break;
        }
        return 0;
    case DBGMENU_KEY_CANCEL: /* a key among the messages: never comes */
        g_miyazakiExitRequest = 1;
        return 0;
    case DBGMENU_MSG_POPUP:
        switch (cursor) {
        case MAINMENU_FX:
            if (value < 9) {
                OpenFxPlayer(value);
            }
            break;
        case MAINMENU_VOICE:
            MiyazakiConsole_OpenVoicePlayer(value);
            break;
        case MAINMENU_MODEL_VIEWER:
            g_miyazakiViewerMode = value;
            g_miyazakiViewerFrame = 1.0f;
            g_miyazakiViewerAnimOn = 1;
            g_miyazakiViewerTool = VIEWER_FILES;
            g_miyazakiViewerMenuShown = 1;
            g_miyazakiViewerFilter = 0;
            g_miyazakiAccelHeldFrames = 0;
            g_miyazakiBrakeHeldFrames = 0;
            Menu *fileMenu;
            if (OpenFileMenu(fileMenu)) SceneLights_Init();
            break;
        case MAINMENU_CONSOLE:
            OpenConsoleMenu(value,menu);
            break;
        }
        return 0;
    case DBGMENU_MSG_UPDATE: return 0;
    case DBGMENU_MSG_DRAW: return 0;
    case DBGMENU_MSG_CLOSE: return 0;
    }
    return 0;
}

const char *g_miyazakiVoiceMenuItems[21] = {
    "SELECT",
    "JUMP",
    "JUMPDRIFT",
    "SPIN",
    "WHEELSPIN",
    "DASH",
    "STARTDASH",
    "PATH01",
    "PATH02",
    "ITEMRECEIVE",
    "PUTREAR",
    "HIT",
    "DAMAGE01",
    "DAMAGE02",
    "DAMAGE03",
    "DAMAGE04",
    "DAMAGE05",
    "WALL",
    "WARP",
    "BESTLAP",
    "HIT_M",
};
const char *g_miyazakiFileFilters[37] = {
    "*.dat",
    "A*.dat",
    "B*.dat",
    "C*.dat",
    "D*.dat",
    "E*.dat",
    "F*.dat",
    "G*.dat",
    "H*.dat",
    "I*.dat",
    "J*.dat",
    "K*.dat",
    "L*.dat",
    "M*.dat",
    "N*.dat",
    "O*.dat",
    "P*.dat",
    "Q*.dat",
    "R*.dat",
    "S*.dat",
    "T*.dat",
    "U*.dat",
    "V*.dat",
    "W*.dat",
    "X*.dat",
    "Y*.dat",
    "Z*.dat",
    "0*.dat",
    "1*.dat",
    "2*.dat",
    "3*.dat",
    "4*.dat",
    "5*.dat",
    "6*.dat",
    "7*.dat",
    "8*.dat",
    "9*.dat",
};
/* The first of each character's voice lines (CharacterId). */
static const unsigned int sVoiceFirstSe[13] = {
    SE_VOICE_MARIO,
    SE_VOICE_LUIGI,
    SE_VOICE_WARIO,
    SE_VOICE_PEACH,
    SE_VOICE_BOWSER,
    SE_VOICE_TOAD,
    SE_VOICE_DK,
    SE_VOICE_YOSHI,
    SE_VOICE_PACMAN,
    SE_VOICE_MSPACMAN,
    SE_VOICE_BLINKY,
    SE_VOICE_WALUIGI,
    SE_VOICE_MAMETCH
};
static inline int MenuBottom(Menu *m) {
    if (m == 0) return 0;
    if (m->count < 9) return m->count + 3;
    return 12;
}

/* The sound players' volume and pitch box with its cursor, and the key help
 * under the menu. */
static inline void SoundMenuDraw() {
    DbgConsole_Printf(g_dbgMenuX + 15, g_dbgMenuY + 2, "+--------------------+");
    DbgConsole_Printf(g_dbgMenuX + 15, g_dbgMenuY + 3, "|                    |");
    DbgConsole_Printf(g_dbgMenuX + 15, g_dbgMenuY + 4, "|                    |");
    DbgConsole_Printf(g_dbgMenuX + 15, g_dbgMenuY + 5, "+--------------------+");
    DbgConsole_Printf(g_dbgMenuX + 16, g_dbgMenuY + 3, " Volume:%d", g_miyazakiSoundVolume);
    DbgConsole_Printf(g_dbgMenuX + 16, g_dbgMenuY + 4, " Pitch :%d", g_miyazakiSoundPitch);
    int y = g_dbgMenuY;
    int x = g_dbgMenuX;
    DbgConsole_Printf(x + 16, g_miyazakiSoundParamLine + (y + 3), ">");
    {
        int x = g_dbgMenuX;
        int y = g_dbgMenuY;
        int bottom = MenuBottom(g_dbgMenuTop);
        DbgConsole_Printf(x, y + bottom, "Accel  : Play");
    }
    {
        int x = g_dbgMenuX;
        int y = g_dbgMenuY;
        int bottom = MenuBottom(g_dbgMenuTop);
        DbgConsole_Printf(x, y + bottom + 1, "Handle : Change Parameter");
    }
}

/* ---- The effect and voice players (were miyazakiconsole/fn_8017F1E8.cpp
 * and fn_8017EFFC.cpp) ---- */
/* Defined next to the effect player's handler: "ID:%03d" sits in the pool
 * between the voice player's strings and the menu callback's. */
inline void Menu::AddFxIdItem(char *title,unsigned int id) {
    sprintf(title,"ID:%03d",id);
    AddItem(title);
}

/* Opens the effect list of one bank. Its title format sits in the pool
 * between the voice player's strings and the menu callback's, so the code
 * is a function of its own here (ASSUMED name), inlined into the callback. */
static void OpenFxPlayer(unsigned int bank) {
    unsigned int id;
    char title[48];
    g_miyazakiFxBank = bank;
    g_miyazakiFxCount = 0;
    sprintf(title,"FX player : %s",g_miyazakiSoundBankNames[bank]);
    Menu *menu = DbgMenu_Push(title);
    menu->SetCallback(MiyazakiConsole_FxPlayerMenu);
    if (menu != 0) {
        for (id = fxBankIdRanges[g_miyazakiFxBank].first; id <= fxBankIdRanges[g_miyazakiFxBank].last; id++) {
            menu->AddFxIdItem(title, id);
            g_miyazakiFxCount++;
        }
    }
    g_miyazakiSoundVolume = 0x7f;
    g_miyazakiSoundPitch = 0x2000;
    g_miyazakiSoundParamLine = 0;
}

/* One bank's effects: the pedal plays the line's effect at the set volume
 * and pitch, decide switches between volume and pitch, left and right
 * change it (see original_bugs.md for the pitch), moving resets both. */
int MiyazakiConsole_FxPlayerMenu(int msg, void *, int id, int, unsigned int value) {
    id += fxBankIdRanges[g_miyazakiFxBank].first;
    switch (msg) {
    case DBGMENU_MSG_KEY:
        switch (value) {
        case DBGMENU_KEY_ACCEL:
            if (g_miyazakiFxHandle != 0xffffffff) {
                clSound::stop(g_miyazakiFxHandle);
                g_miyazakiFxHandle = -1;
            }
            SoundMgr_Play(id);
            clSound::setVolume(id,g_miyazakiSoundVolume);
            clSound::setPitch(id,g_miyazakiSoundPitch);
            g_miyazakiFxHandle = id;
            break;
        case DBGMENU_KEY_DECIDE:
            if (++g_miyazakiSoundParamLine > 1) g_miyazakiSoundParamLine = 0;
            break;
        case DBGMENU_KEY_CANCEL:
            DbgMenu_Pop();
            break;
        case DBGMENU_KEY_LEFT:
            switch (g_miyazakiSoundParamLine) {
            case 0: g_miyazakiSoundVolume = (g_miyazakiSoundVolume - 1) & 0x7f; break;
            case 1: g_miyazakiSoundPitch = (g_miyazakiSoundPitch - 0x40) & 0xff; break;
            }
            break;
        case DBGMENU_KEY_RIGHT:
            switch (g_miyazakiSoundParamLine) {
            case 0: g_miyazakiSoundVolume = (g_miyazakiSoundVolume + 1) & 0x7f; break;
            case 1: g_miyazakiSoundPitch = (g_miyazakiSoundPitch + 0x40) & 0xff; break;
            }
            break;
        case DBGMENU_KEY_UP:
        case DBGMENU_KEY_DOWN:
            if (g_miyazakiFxHandle != 0xffffffff) {
                clSound::stop(g_miyazakiFxHandle);
                g_miyazakiFxHandle = -1;
            }
            g_miyazakiSoundVolume = 0x7f;
            g_miyazakiSoundPitch = 0x2000;
            break;
        }
        return 0;
    case DBGMENU_MSG_POPUP: return 0;
    case DBGMENU_MSG_UPDATE: return 0;
    case DBGMENU_MSG_DRAW:
        SoundMenuDraw();
        return 0;
    case DBGMENU_MSG_CLOSE:
        clSound::stopAll();
        g_miyazakiFxHandle = -1;
        return 0;
    }
    return 0;
}

/* Pushes the 21 voice lines of a character (and Bowser's laugh), starting
 * at half the first line's default volume. */
void MiyazakiConsole_OpenVoicePlayer(unsigned int character) {
    char title[64];
    g_miyazakiVoiceCharacter = character;
    switch (character) {
    case CHARA_MARIO: sprintf(title, "Voice player : MARIO"); break;
    case CHARA_LUIGI: sprintf(title, "Voice player : LUIGI"); break;
    case CHARA_WARIO: sprintf(title, "Voice player : WARIO"); break;
    case CHARA_PEACH: sprintf(title, "Voice player : PEACH"); break;
    case CHARA_BOWSER: sprintf(title, "Voice player : KOOPA"); break;
    case CHARA_TOAD: sprintf(title, "Voice player : KINOPIO"); break;
    case CHARA_DK: sprintf(title, "Voice player : DONKEY"); break;
    case CHARA_YOSHI: sprintf(title, "Voice player : YOSHI"); break;
    case CHARA_PACMAN: sprintf(title, "Voice player : PACMAN"); break;
    case CHARA_MSPACMAN: sprintf(title, "Voice player : MSPACMAN"); break;
    case CHARA_BLINKY: sprintf(title, "Voice player : MONSTER"); break;
    case CHARA_WALUIGI: sprintf(title, "Voice player : WALUIGI"); break;
    case CHARA_MAMETCH: sprintf(title, "Voice player : MAMETCH"); break;
    }
    Menu *menu = DbgMenu_Push(title);
    menu->SetCallback(MiyazakiConsole_VoicePlayerMenu);
    for (unsigned int i = 0; i < 21; i++) menu->AddItem(g_miyazakiVoiceMenuItems[i]);
    if (g_miyazakiVoiceCharacter == CHARA_BOWSER) menu->AddItem("LAUGHING");
    g_miyazakiSoundVolume = (clSound::getDefaultVolume(sVoiceFirstSe[g_miyazakiVoiceCharacter]) >> 1) & 0x7f;
    g_miyazakiSoundPitch = 0x2000;
    g_miyazakiSoundParamLine = 0;
}

/* Like the effect player, for the character's voice lines. */
int MiyazakiConsole_VoicePlayerMenu(int msg, void *, int id, int, unsigned int value) {
    switch (msg) {
    case DBGMENU_MSG_KEY:
        switch (value) {
        case DBGMENU_KEY_ACCEL:
            if (g_miyazakiFxHandle != 0xffffffff) {
                clSound::stop(g_miyazakiFxHandle);
                g_miyazakiFxHandle = -1;
            }
            id += sVoiceFirstSe[g_miyazakiVoiceCharacter];
            SoundMgr_Play(id);
            g_miyazakiFxHandle = id;
            clSound::setVolume(id,g_miyazakiSoundVolume);
            clSound::setPitch(g_miyazakiFxHandle,g_miyazakiSoundPitch);
            break;
        case DBGMENU_KEY_DECIDE:
            if (++g_miyazakiSoundParamLine > 1) g_miyazakiSoundParamLine = 0;
            break;
        case DBGMENU_KEY_CANCEL:
            DbgMenu_Pop();
            break;
        case DBGMENU_KEY_LEFT:
            switch (g_miyazakiSoundParamLine) {
            case 0: g_miyazakiSoundVolume = (g_miyazakiSoundVolume - 1) & 0x7f; break;
            case 1: g_miyazakiSoundPitch = (g_miyazakiSoundPitch - 0x40) & 0xff; break;
            }
            break;
        case DBGMENU_KEY_RIGHT:
            switch (g_miyazakiSoundParamLine) {
            case 0: g_miyazakiSoundVolume = (g_miyazakiSoundVolume + 1) & 0x7f; break;
            case 1: g_miyazakiSoundPitch = (g_miyazakiSoundPitch + 0x40) & 0xff; break;
            }
            break;
        case DBGMENU_KEY_UP:
        case DBGMENU_KEY_DOWN:
            if (g_miyazakiFxHandle != 0xffffffff) {
                clSound::stop(g_miyazakiFxHandle);
                g_miyazakiFxHandle = -1;
            }
            g_miyazakiSoundVolume = (clSound::getDefaultVolume(id + sVoiceFirstSe[g_miyazakiVoiceCharacter]) >> 1) & 0x7f;
            g_miyazakiSoundPitch = 0x2000;
            break;
        }
        return 0;
    case DBGMENU_MSG_POPUP: return 0;
    case DBGMENU_MSG_UPDATE: return 0;
    case DBGMENU_MSG_DRAW:
        SoundMenuDraw();
        return 0;
    case DBGMENU_MSG_CLOSE:
        clSound::stopAll();
        g_miyazakiFxHandle = -1;
        return 0;
    }
    return 0;
}

/* Defined next to the stream player's handler: its strings sit in the pool
 * between the handler's and the voice player's. */
static void OpenStreamPlayer() {
    Menu *m = DbgMenu_Push("Stream player");
    m->SetCallback(MiyazakiConsole_StreamPlayerMenu);
    for (int i = 0; i < 21; i++) {
        char text[16];
        sprintf(text,"ID:%02d",i);
        m->AddItem(text);
    }
}

/* The stream player: the pedal plays stream id, cancel goes back. */
int MiyazakiConsole_StreamPlayerMenu(int msg, void *, int id, int, unsigned int value) {
    int ofs;
    Menu *menu;
    int x;
    int y;
    switch (msg) {
    case DBGMENU_MSG_KEY:
        switch (value) {
        case DBGMENU_KEY_ACCEL:
            if (g_miyazakiStreamHandle != 0xFFFFFFFF) {
                clSound::stopStream(g_miyazakiStreamHandle);
                g_miyazakiStreamHandle = -1;
            }
            clSound::playStream(id);
            clSound::setStreamVolume(id, g_miyazakiSoundVolume);
            g_miyazakiStreamHandle = id;
            break;
        case DBGMENU_KEY_BRAKE:
            break;
        case DBGMENU_KEY_CANCEL:
            DbgMenu_Pop();
            break;
        }
        return 0;
    case DBGMENU_MSG_POPUP:
        return 0;
    case DBGMENU_MSG_UPDATE:
        return 0;
    case DBGMENU_MSG_DRAW:
        menu = g_dbgMenuTop;
        x = g_dbgMenuX;
        y = g_dbgMenuY;
        if (menu == 0) {
            ofs = 0;
        } else if (menu->count < 9) {
            ofs = menu->count + 3;
        } else {
            ofs = 12;
        }
        DbgConsole_Printf(x, y + ofs, "Accel  : Play", ofs);
        return 0;
    case DBGMENU_MSG_CLOSE:
        clSound::stopAllStreams();
        g_miyazakiStreamHandle = -1;
        return 0;
    }
    return 0;
}

static void DeleteViewerModel(void) {
    SAFE_DELETE(g_miyazakiViewerModel);
    if (g_miyazakiViewerDrawId >= 0) {
        SceneLights_RemoveByOwner(g_miyazakiViewerDrawId);
        g_miyazakiViewerDrawId = -1;
    }
}

/* Clears the area list and the old model, then loads file name as the
 * viewer's model and camera, looking from the front or (mode 1) from above,
 * and prints the archive's public symbols. */
void MiyazakiConsole_LoadModel(const char *name) {
    GXDrawDone();
    while (g_miyazakiAreaCurrent != 0) {
        MapDebugRemoveNode(g_miyazakiAreaCurrent);
    }
    SAFE_DELETE(g_miyazakiViewerCamera);
    SetCourseScene3D(0);
    DeleteViewerModel();
    if (name == 0) {
        return;
    }
    g_miyazakiViewerCamera = new clCamera(name);
    g_miyazakiViewerModel = new clNormal3D(name, 0);
    g_miyazakiViewerModel->SetFlags(RENDER_XLU, 0);
    if (g_miyazakiViewerCamera == 0 || g_miyazakiViewerModel == 0) {
        return;
    }
    g_miyazakiViewerModel->SetAnimLoop();
    SetCourseScene3D(g_miyazakiViewerCamera);
    g_miyazakiViewerDrawId = SceneLights_RegisterArchive(g_miyazakiViewerModel->archive, SCENELIGHT_LOCAL);
    if (g_miyazakiViewerMode == 1) {
        g_miyazakiViewerEye.x = 0.0f;
        g_miyazakiViewerDir.x = 0.0f;
        g_miyazakiViewerEye.y = 500.0f;
        g_miyazakiViewerEye.z = 0.0f;
        g_miyazakiViewerDir.y = -1.0f;
        g_miyazakiViewerDir.z = 0.0f;
        g_miyazakiViewerRoll = DEG_TO_RAD(90.0f);
    } else {
        SetVec(&g_miyazakiViewerEye, 0.0f, 0.0f, 200.0f);
        SetVec(&g_miyazakiViewerDir, 0.0f, 0.0f, -1.0f);
        g_miyazakiViewerRoll = 0.0f;
    }
    HSD_CObj *cobj = g_miyazakiViewerCamera->cobj;
    if (cobj != 0) {
        Vec at;
        at.x = 200.0f * g_miyazakiViewerDir.x + g_miyazakiViewerEye.x;
        at.y = 200.0f * g_miyazakiViewerDir.y + g_miyazakiViewerEye.y;
        at.z = 200.0f * g_miyazakiViewerDir.z + g_miyazakiViewerEye.z;
        HSD_CObjSetEyePosition(cobj, &g_miyazakiViewerEye);
        HSD_CObjSetInterest(cobj, &at);
        HSD_CObjSetRoll(cobj, g_miyazakiViewerRoll);
    }
    g_miyazakiViewerFrame = 0.0f;
    g_miyazakiViewerFrameRate = 1.0f;
    g_miyazakiViewerAnimOn = 1;
    if (g_miyazakiViewerModel->archive != 0) {
        void *arc = g_miyazakiViewerModel->archive->GetCurrent();
        DebugPrintf("%s SymbolList\n", name);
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

void clAreaNode::Append(clAreaNode *n) {
    if (next == 0) {
        next = n;
    } else {
        next->Append(n);
    }
}

/* Appends a new area to the list and makes it current; 0 if out of memory. */
unsigned char MiyazakiConsole_AddAreaNode() {
    clAreaNode *n = new clAreaNode;
    if (n != 0) {
        if (g_miyazakiAreaHead == 0) {
            g_miyazakiAreaHead = n;
        } else {
            g_miyazakiAreaHead->Append(n);
        }
        g_miyazakiAreaCurrent = n;
        return 1;
    }
    return 0;
}

/* With print (a brake press) prints the area list as a stAreaData table; otherwise
 * button 2 steps to the area's next corner, holding decide moves the corner
 * with the stick, and anything else moves the camera. */
static inline void MapDebugEditOrPrint(clInputInterface *input, unsigned char print) {
    clAreaNode *sel;
    clAreaNode *node;
    if (print) {
        if (g_miyazakiAreaHead) {
            DebugPrintf("//=================================================\n");
            DebugPrintf("static const stAreaData Area[] = {\n");
            node = g_miyazakiAreaHead;
            while (node) {
                DebugPrintf("  {\n");
                for (int i = 0; i < 4; i++) {
                    DebugPrintf("    { %ff, %ff, %ff },\n", node->points[i].x, node->points[i].y, node->points[i].z);
                }
                DebugPrintf("    AREA_FLAG_EXACT, 0.0f, 0.0f\n");
                DebugPrintf("  },\n");
                node = node->next;
            }
            DebugPrintf("};\n");
            DebugPrintf("//=================================================\n");
        }
    } else {
        sel = g_miyazakiAreaCurrent;
        if (input->IsPressed(INPUT_BUTTON2)) {
            if (sel) {
                sel->index++;
                if (sel->index > 3) sel->index = 0;
                g_miyazakiViewerEye.x = sel->points[sel->index].x;
                g_miyazakiViewerEye.z = sel->points[sel->index].z;
            }
        } else if (input->IsHeld(INPUT_DECIDE)) {
            if (sel) {
                float axis = input->GetSteering();
                if (axis > 0.2f || axis < (-0.2f)) {
                    sel->points[sel->index].x += 0.5f * (20.0f * axis);
                }
                axis = input->GetSecondAxis();
                if (axis > 0.2f || axis < (-0.2f)) {
                    sel->points[sel->index].z -= 0.5f * (20.0f * axis);
                }
            }
        } else MapDebugMoveCamera(input);
    }
}

static void ScaledViewDir(Vec *delta, float amount) {
    delta->x = g_miyazakiViewerDir.x * amount;
    delta->y = g_miyazakiViewerDir.y * amount;
    delta->z = g_miyazakiViewerDir.z * amount;
}

/* The model viewer's controls for the current tool. Camera: button 4 switches
 * the animation, the stick moves the eye, accelerator and brake move it along
 * the view. Areas: button 4 adds one under the eye, button 3 removes the
 * current one, an accelerator press goes to the next, a brake press prints
 * them (MapDebugEditOrPrint). */
void MapDebug_UpdateEdit() {
    if (g_miyazakiViewerCamera == 0 || g_miyazakiViewerModel == 0) return;
    unsigned char accelPressed = 0;
    unsigned char brakePressed = 0;
    clInputInterface *input = GetInputManager()->GetPlayer(0);
    if (input->GetAccelerator() > 0.2f) {
        if (g_miyazakiAccelHeldFrames == 0) accelPressed = 1;
        g_miyazakiAccelHeldFrames++;
    } else g_miyazakiAccelHeldFrames = 0;
    if (input->GetBrake() > 0.2f) {
        if (g_miyazakiBrakeHeldFrames == 0) brakePressed = 1;
        g_miyazakiBrakeHeldFrames++;
    } else g_miyazakiBrakeHeldFrames = 0;
    if (g_miyazakiViewerTool == VIEWER_FILES) return;
    if (g_miyazakiViewerTool == VIEWER_CAMERA) {
        if (input->IsPressed(INPUT_BUTTON4)) g_miyazakiViewerAnimOn = !g_miyazakiViewerAnimOn;
        MapDebugMoveCamera(input);
        float amount = input->GetAccelerator();
        if (amount > 0.2f) {
            Vec delta;
            ScaledViewDir(&delta, amount);
            g_miyazakiViewerEye.x += 20.0f * delta.x;
            g_miyazakiViewerEye.y += 20.0f * delta.y;
            g_miyazakiViewerEye.z += 20.0f * delta.z;
        }
        amount = input->GetBrake();
        if (amount > 0.2f) {
            Vec delta;
            ScaledViewDir(&delta, amount);
            g_miyazakiViewerEye.x -= 20.0f * delta.x;
            g_miyazakiViewerEye.y -= 20.0f * delta.y;
            g_miyazakiViewerEye.z -= 20.0f * delta.z;
        }
    } else if (g_miyazakiViewerTool == VIEWER_AREA) {
        if (input->IsPressed(INPUT_BUTTON4)) {
            if (MiyazakiConsole_AddAreaNode()) {
                clAreaNode *node = g_miyazakiAreaCurrent;
                for (int i = 0; i < 4; i++) {
                    node->points[i].x = g_miyazakiViewerEye.x;
                    node->points[i].z = g_miyazakiViewerEye.z;
                }
            }
        } else if (input->IsPressed(INPUT_BUTTON3)) {
            MapDebugRemoveNode(g_miyazakiAreaCurrent);
            MapDebugSelectStart();
        } else if (accelPressed) {
            if (g_miyazakiAreaCurrent) {
                if (g_miyazakiAreaCurrent->next == 0) g_miyazakiAreaCurrent = g_miyazakiAreaHead;
                else g_miyazakiAreaCurrent = g_miyazakiAreaCurrent->next;
            }
            MapDebugSelectStart();
        } else {
            MapDebugEditOrPrint(input, brakePressed);
        }
    }
    HSD_CObj *camera = g_miyazakiViewerCamera->cobj;
    if (camera) {
        Vec interest;
        interest.x = 200.0f * g_miyazakiViewerDir.x + g_miyazakiViewerEye.x;
        interest.y = 200.0f * g_miyazakiViewerDir.y + g_miyazakiViewerEye.y;
        interest.z = 200.0f * g_miyazakiViewerDir.z + g_miyazakiViewerEye.z;
        HSD_CObjSetEyePosition(camera, &g_miyazakiViewerEye);
        HSD_CObjSetInterest(camera, &interest);
    }
}

/* Refills the model viewer's file menu for the current filter (see
 * OpenFileMenu). */
static inline void MapDebugListFiles() {
    Menu *menu = g_dbgMenuTop;
    if (menu == 0) {
        menu = DbgMenu_Push("ModelViewer");
        if (menu == 0) return;
        menu->SetCallback(MapDebug_OnFileMenu);
    }
    menu->Clear();
    DVDDir dir;
    DVDDirEntry entry;
    if (DVDOpenDir("/", &dir) != 1) return;
    while (DVDReadDir(&dir, &entry)) {
        if (entry.isDir == 0) {
            if (g_miyazakiViewerFilter != 0) {
                if (g_miyazakiViewerFilter <= 26) {
                    char upper = 'A' - 1 + g_miyazakiViewerFilter;
                    char lower = 'a' - 1 + g_miyazakiViewerFilter;
                    if (entry.name[0] != upper && entry.name[0] != lower) continue;
                } else if (g_miyazakiViewerFilter <= 36) {
                    char digit = '0' - 27 + g_miyazakiViewerFilter;
                    if (entry.name[0] != digit) continue;
                }
            }
            if (strstr(entry.name, ".dat")) menu->AddItem(entry.name);
        }
    }
    DVDCloseDir(&dir);
}

/* Copies the name of the index'th file the filter lets through into dst. */
static inline unsigned char MapDebugFindFile(char *dst, unsigned int index) {
    DVDDir dir;
    DVDDirEntry entry;
    if (dst == 0) return 0;
    unsigned int count = 0;
    if (DVDOpenDir("/", &dir) != 1) return 0;
    while (DVDReadDir(&dir, &entry)) {
        if (entry.isDir == 0) {
            if (g_miyazakiViewerFilter != 0) {
                if (g_miyazakiViewerFilter <= 26) {
                    char upper = 'A' - 1 + g_miyazakiViewerFilter;
                    char lower = 'a' - 1 + g_miyazakiViewerFilter;
                    if (entry.name[0] != upper && entry.name[0] != lower) continue;
                } else if (g_miyazakiViewerFilter <= 36) {
                    char digit = '0' - 27 + g_miyazakiViewerFilter;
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

/* Draws the area list: the current area outlined with its corner marked in
 * red, the others as faint quads. */
static inline void MapDebugDrawAreas() {
    clAreaNode *node = g_miyazakiAreaHead;
    while (node) {
        if (node == g_miyazakiAreaCurrent) {
            DebugDraw_Quad(&node->points[0], &node->points[1], &node->points[2], &node->points[3], 255, 255, 255, 63, 1);
            DebugDraw_Line(&node->points[0], &node->points[1], 255, 255, 255, 127, 1);
            DebugDraw_Line(&node->points[1], &node->points[2], 255, 255, 255, 127, 1);
            DebugDraw_Line(&node->points[2], &node->points[3], 255, 255, 255, 127, 1);
            DebugDraw_Line(&node->points[3], &node->points[0], 255, 255, 255, 127, 1);
            DebugDraw_Point(&node->points[node->index], 255, 0, 0, 255, 1);
        } else
            DebugDraw_Quad(&node->points[0], &node->points[1], &node->points[2], &node->points[3], 255, 255, 255, 63, 1);
        node = node->next;
    }
}

/* The model viewer's file menu: the pedal loads the file, button 3 picks
 * which symbols to draw, button 4 the file filter; it runs the viewer's
 * controls and draws the model, the area list and the key help, and frees
 * it all on close. */
int MapDebug_OnFileMenu(int event, void *, int item, int, unsigned int selection) {
    switch (event) {
    case DBGMENU_MSG_KEY:
        switch (selection) {
        case DBGMENU_KEY_ACCEL:
            if (g_miyazakiViewerMenuShown) {
                char filename[0x100];
                if (MapDebugFindFile(filename, item)) MiyazakiConsole_LoadModel(filename);
            }
            break;
        case DBGMENU_KEY_CANCEL: DbgMenu_Pop(); break;
        case DBGMENU_KEY_BUTTON3:
            if (g_miyazakiViewerModel && g_miyazakiViewerModel->archive) {
                void *archive = g_miyazakiViewerModel->archive->GetCurrent();
                Menu *menu = DbgMenu_OpenPopup("Symbol Select", 0);
                if (menu) {
                    g_miyazakiViewerPopupKind = VIEWER_POPUP_SYMBOL;
                    for (int i = 0; ; i++) {
                        if (i == 0) menu->AddItem("AllSymbol");
                        else {
                            const char *name = HSD_ArchiveGetPublicName(archive, i - 1);
                            if (name == 0) break;
                            if (strcmp(name, "scene_data") != 0) menu->AddItem(name);
                        }
                    }
                }
            }
            break;
        case DBGMENU_KEY_BUTTON4: {
            Menu *menu = DbgMenu_OpenPopup("Filter Select", 0);
            if (menu) {
                g_miyazakiViewerPopupKind = VIEWER_POPUP_FILTER;
                for (int i = 0; i < 37; i++) menu->AddItem(g_miyazakiFileFilters[i]);
            }
            break;
        }
        }
        return 0;
    case DBGMENU_MSG_POPUP:
        switch (g_miyazakiViewerPopupKind) {
        case VIEWER_POPUP_SYMBOL:
            if (g_miyazakiViewerModel && g_miyazakiViewerModel->archive) {
                void *archive = g_miyazakiViewerModel->archive->GetCurrent();
                if (selection == 0) {
                    for (int i = 1; ; i++) {
                        const char *name = HSD_ArchiveGetPublicName(archive, i - 1);
                        if (name == 0) break;
                        if (strcmp(name, "scene_data") != 0)
                            HSD_JObjClearFlagsAll(g_miyazakiViewerModel->ResolveJointByName(name), JOBJ_HIDDEN);
                    }
                } else {
                    for (int i = 1; ; i++) {
                        const char *name = HSD_ArchiveGetPublicName(archive, i - 1);
                        if (name == 0) break;
                        if (strcmp(name, "scene_data") != 0) {
                            if (i == selection)
                                HSD_JObjClearFlagsAll(g_miyazakiViewerModel->ResolveJointByName(name), JOBJ_HIDDEN);
                            else HSD_JObjSetFlagsAll(g_miyazakiViewerModel->ResolveJointByName(name), JOBJ_HIDDEN);
                        }
                    }
                }
            }
            break;
        case VIEWER_POPUP_FILTER:
            if (selection < 37) {
                g_miyazakiViewerFilter = selection;
                MapDebugListFiles();
            }
            break;
        }
        g_miyazakiViewerPopupKind = VIEWER_POPUP_NONE;
        return 0;
    case DBGMENU_MSG_UPDATE: MapDebug_UpdateEdit(); return 0;
    case DBGMENU_MSG_DRAW:
        OverlayText(1,0,25," START  : Switch Mode");
        switch (g_miyazakiViewerTool) {
        case VIEWER_FILES:
            DbgConsole_Printf(0,26,"  X     : Draw Symbol Select");
            DbgConsole_Printf(0,27,"  Y     : FileList Filter Select");
            DbgConsole_Printf(0,28,"  R     : Load Model ");
            DbgConsole_Printf(0,29,"  B     : Exit ModelViewer");
            break;
        case VIEWER_CAMERA:
            DbgConsole_Printf(0,0,"  %4.4f %4.4f",g_miyazakiViewerEye.x,g_miyazakiViewerEye.z);
            DbgConsole_Printf(0,26,"  Y     : Animetion Enable/Disable");
            DbgConsole_Printf(0,27,"  AX/Y  : Move");
            DbgConsole_Printf(0,28,"  L/R   : Zoom");
            break;
        case VIEWER_AREA:
            DbgConsole_Printf(0,0,"  %4.4f %4.4f",g_miyazakiViewerEye.x,g_miyazakiViewerEye.z);
            break;
        }
        if (g_miyazakiViewerCamera && g_miyazakiViewerModel && g_miyazakiViewerCamera->Ready() == 1) {
            SceneLights_SelectNearest();
            g_miyazakiViewerCamera->DebugFlush();
            if (g_miyazakiViewerAnimOn) g_miyazakiViewerModel->Exec();
            g_miyazakiViewerModel->RenderJObjTree(7);
            if (g_miyazakiViewerTool == VIEWER_AREA) {
                MapDebugDrawAreas();
            }
            g_miyazakiViewerCamera->Render();
        }
        return 0;
    case DBGMENU_MSG_CLOSE:
        GXDrawDone();
        while (g_miyazakiAreaCurrent) MapDebugRemoveNode(g_miyazakiAreaCurrent);
        DeleteViewerModel();
        SceneLights_Reset();
        SAFE_DELETE(g_miyazakiViewerCamera);
        SetCourseScene3D(0);
        if (g_miyazakiViewerMenuShown == 0) {
            if (g_dbgMenuActive != 1) g_dbgMenuActive = 1;
            g_miyazakiViewerMenuShown = 1;
        }
        return 0;
    }
    return 0;
}

static inline void ClearScene() {
    SAFE_DELETE(g_miyazakiScene);
    if (g_dbgMenuActive != 1) g_dbgMenuActive = 1;
}

inline void clSceneInterface::SetScene() {
    g_miyazakiScene = this;
    if (g_dbgMenuActive != 0) g_dbgMenuActive = 0;
}

/* The next-challenge test's stage popup (Stage1..6). */
static inline void OpenStagePopup() {
    Menu *menu = DbgMenu_OpenPopup("Select State", 1);
    if (menu) {
        menu->AddItem("Stage1");
        menu->AddItem("Stage2");
        menu->AddItem("Stage3");
        menu->AddItem("Stage4");
        menu->AddItem("Stage5");
        menu->AddItem("Stage6");
        g_miyazakiPopupLevel = 1;
    }
}

/* The lines of the parts test that open a second popup. */
enum PartsTestLine { PARTS_RESULT_CHALLENGE = 2, PARTS_NEXT_CHALLENGE = 7 };

/* A popup choice on the "Console" menu: the ending to play, the play
 * demo and its mode (play or logging), the cup, round, time of day and
 * direction for the time attack and battle waits (which then open no
 * scene), or the parts test and its state. */
static inline int SelectSubmenu(int item, int selection) {
    switch (item) {
    case CONSOLE_ENDING: clCSSceneEnding_Create(selection)->SetScene(); return 0;
    case CONSOLE_PLAY_DEMO:
        switch (g_miyazakiPopupLevel) {
        case 0: {
            g_miyazakiPopupSelection = selection;
            Menu *menu = DbgMenu_OpenPopup("ModeSelect", 1);
            if (menu) {
                menu->AddItem("Play");
                menu->AddItem("Logging");
                g_miyazakiPopupLevel = 1;
            }
            break;
        }
        case 1: {
            int mode = selection == 1 ? 1 : 0;
            OperationClock_Commit();
            RaceFlow_ResetState_FullColdInit();
            clCSScenePlayDemo_Create(g_miyazakiPopupSelection, mode)->SetScene();
            break;
        }
        }
        return 0;
    case CONSOLE_TA_WAIT:
    case CONSOLE_BATTLE_WAIT:
        switch (g_miyazakiPopupLevel) {
        case 0: {
            g_cupId = selection + 1;
            Menu *menu = DbgMenu_OpenPopup("Type Select", 1);
            if (menu) {
                menu->AddItem("Short");
                menu->AddItem("Long");
                g_miyazakiPopupLevel = 1;
            }
            break;
        }
        case 1: {
            g_longRoundFlag = selection;
            Menu *menu = DbgMenu_OpenPopup("TimeZone Select", 1);
            if (menu) {
                menu->AddItem("DAYTIME");
                menu->AddItem("EVENING");
                menu->AddItem("NIGHT");
                menu->AddItem("MIDNIGHT");
                g_miyazakiPopupLevel = 2;
            }
            break;
        }
        case 2: {
            g_courseVariantIdx = selection;
            Menu *menu = DbgMenu_OpenPopup("Dir Select", 1);
            if (menu) {
                menu->AddItem("Straight");
                menu->AddItem("Reverse");
                g_miyazakiPopupLevel = 3;
            }
            break;
        }
        case 3: SetReverseRoundFlag(selection); break;
        }
        return 0;
    case CONSOLE_PARTS_TEST:
        switch (g_miyazakiPopupLevel) {
        case 0:
            g_miyazakiPopupSelection = selection;
            switch (selection) {
            case PARTS_RESULT_CHALLENGE: {
                Menu *menu = DbgMenu_OpenPopup("Select State", 1);
                if (menu) {
                    menu->AddItem("Fail");
                    menu->AddItem("Success Cups:1");
                    menu->AddItem("Success Cups:2");
                    menu->AddItem("Success Cups:3");
                    menu->AddItem("Success Cups:4");
                    menu->AddItem("Success Cups:5");
                    menu->AddItem("Success Cups:6");
                    g_miyazakiPopupLevel = 1;
                }
                break;
            }
            case PARTS_NEXT_CHALLENGE: {
                OpenStagePopup();
                break;
            }
            default: clCSSceneTest_Create(selection, selection)->SetScene(); break;
            }
            break;
        case 1:
            switch (g_miyazakiPopupSelection) {
            case PARTS_RESULT_CHALLENGE:
            case PARTS_NEXT_CHALLENGE: clCSSceneTest_Create(g_miyazakiPopupSelection, selection)->SetScene(); break;
            }
            break;
        }
        return 0;
    }
    return 0;
}

/* Defined here, after the file menu handler: its strings sit in the pool
 * between MiyazakiConsole_OnConsoleMenu's and MapDebug_OnFileMenu's. */
static void OpenConsoleMenu(unsigned int character,Menu *&m) {
    g_characterId = (CharacterId)character;
    m = DbgMenu_Push("Console");
    m->SetCallback(MiyazakiConsole_OnConsoleMenu);
    m->AddItem("Accolade");
    m->AddItem("CardBrowse");
    m->AddItem("Attract");
    m->AddItem("Ending");
    m->AddItem("PlayDemo");
    m->AddItem("GetTitle");
    m->AddItem("NextRace");
    m->AddItem("CourceAdj");
    m->AddItem("ItemSel");
    m->AddItem("TAWait");
    m->AddItem("BattleWait");
    m->AddItem("PartsTest");
    g_playerData.Reset(1);
}

/* The "Console" menu for the chosen character: decide opens the line's scene (the accolade with
 * the character first of six) or its popup; cancel goes back. */
int MiyazakiConsole_OnConsoleMenu(int event, void *, int item, int, unsigned int selection) {
    switch (event) {
    case DBGMENU_MSG_KEY:
        switch (selection) {
        case DBGMENU_KEY_DECIDE: {
            ClearScene();
            int character = g_characterId;
            switch (item) {
            case CONSOLE_ACCOLADE:
                RankSlot_ResetAll();
                for (int i = 0; i < 6; i++) {
                    if (i == 0) RankSlot_AppendOrUpdate(1,0,character,0,0,0,-1,1,0.0f,0.0f,-1);
                    else RankSlot_AppendOrUpdate(0,6,character,0,0,0,-1,1,0.0f,0.0f,-1);
                }
                clCSSceneAccolade_Create()->SetScene();
                return 0;
            case CONSOLE_CARD_BROWSE:
                g_playerData.lastCharacter = character;
                clCSSceneCardBrowse_Create()->SetScene(); return 0;
            case CONSOLE_ATTRACT: clCSSceneAttract_Create()->SetScene(); return 0;
            case CONSOLE_ENDING: {
                Menu *menu = DbgMenu_OpenPopup("Ending Select", 1);
                if (menu) {
                    menu->AddItem("type1");
                    menu->AddItem("type2");
                    menu->AddItem("type3");
                    menu->AddItem("type4");
                    menu->AddItem("type5");
                    menu->AddItem("type6");
                    g_miyazakiPopupLevel = 0;
                }
                return 0;
            }
            case CONSOLE_PLAY_DEMO: {
                Menu *menu = DbgMenu_OpenPopup("Type Select", 1);
                if (menu) {
                    menu->AddItem("type1");
                    menu->AddItem("type2");
                    menu->AddItem("type3");
                    menu->AddItem("type4");
                    menu->AddItem("type5");
                    menu->AddItem("type6");
                    g_miyazakiPopupLevel = 0;
                }
                return 0;
            }
            case CONSOLE_GET_TITLE: clCSSceneGetTitle_Create()->SetScene(); return 0;
            case CONSOLE_NEXT_RACE: clCSSceneNextRace_Create()->SetScene(); return 0;
            case CONSOLE_COURSE_ADJ: clCSSceneCourceAdj_Create()->SetScene(); return 0;
            case CONSOLE_ITEM_SEL:
                clMnLabelManager_Load(0); clMnLabel_Add(0);
                if (g_dbgMenuActive != 0) g_dbgMenuActive = 0;
                return 0;
            case CONSOLE_TA_WAIT:
            case CONSOLE_BATTLE_WAIT: {
                Menu *menu = DbgMenu_OpenPopup("Stage Select", 1);
                if (menu) {
                    menu->AddItem("MR");
                    menu->AddItem("DK");
                    menu->AddItem("WC");
                    menu->AddItem("PC");
                    menu->AddItem("KP");
                    menu->AddItem("RB");
                    g_miyazakiPopupLevel = 0;
                }
                return 0;
            }
            case CONSOLE_PARTS_TEST: {
                Menu *menu = DbgMenu_OpenPopup("Parts Select", 1);
                if (menu) {
                    menu->AddItem("Result GP");
                    menu->AddItem("Result TA");
                    menu->AddItem("Result Challenge");
                    menu->AddItem("SpriteTest");
                    menu->AddItem("TitleTest");
                    menu->AddItem("GetItemTest");
                    menu->AddItem("Rank");
                    menu->AddItem("NextChallenge");
                    menu->AddItem("YNWindow");
                    menu->AddItem("MsgWindow");
                    menu->AddItem("TARanking");
                    menu->AddItem("Loop");
                    g_miyazakiPopupLevel = 0;
                }
                return 0;
            }
            }
            return 0;
        }
        case DBGMENU_KEY_CANCEL: DbgMenu_Pop(); break;
        }
        return 0;
    case DBGMENU_MSG_POPUP: return SelectSubmenu(item, selection);
    case DBGMENU_MSG_UPDATE: return 0;
    case DBGMENU_MSG_DRAW: return 0;
    case DBGMENU_MSG_CLOSE: ClearScene(); return 0;
    }
    return 0;
}

