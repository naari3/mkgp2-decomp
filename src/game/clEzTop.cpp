/*
 * clEzTop: the debug race-setup mode (0x801F4EB0..0x801F6454). It owns a
 * clEzTopForText scene (a clEzTopInterface, which is a clSceneInterface)
 * that lists the race settings as text and edits them.
 *
 * `-inline deferred`, definitions mostly in reverse address order: the
 * dynamic_cast in clEzTop's constructor makes the clEzTopInterface /
 * clSceneInterface typeinfos while parsing (they come first), the file-scope
 * pools follow, clEzTopForText's class action comes before the code (its
 * table is before Update's jump table), the keyless clEzTopInterface table is
 * made while the code is generated, and clEzTop's action is last.
 * clEzTopForText's constructor is an ordinary out-of-line definition placed
 * between Destroy and ~clEzTopForText: it is generated right after Destroy,
 * its cleanup names ~clEzTopInterface (in game/clEzTopInterface.h), which is
 * generated next and takes clEzTopInterface's table before clSceneInterface's
 * (the weak one that mwld drops, zeros in the DOL), as in the target. The
 * constructor itself is inlined into clEzTop's constructor and dead-stripped
 * at link. Under -sym on ~clEzTopInterface's .text goes to the header's
 * section after the file's.
 * docs/notes/rtti_classes.md, "clEzTop".
 */
#include "game/GameIds.h"
#include "game/types/InputManager.h"
#include "game/clEzTop.h"
#include "game/clMnSystem.h"
#include "game/types/clSceneInterface.h"
#include "game/types/PlayerData.h"
#include "game/types/clJobRunner.h"
#include "game/TestMenuPage.h"
#include "game/ItemClassTable.h"
#include "game/InputJumpMode.h"
#include "game/types/size_t.h"
#include "game/types/operator_new.h"

extern "C" {
#include "game/speed_curves.h"
}

#include "game/ItemSelectChildSprite.h"
static inline void SetWidgetPosition(ItemSelectChildSprite *w, float x, float y) {
    w->x = x;
    w->baseY = y;
}
#include "game/CreditHud.h"

extern "C" {
/* Not from clGame.h: the race setup below writes g_raceCounter twice in a row, which
 * the compiler keeps only with the volatile below, and clGame.h declares it
 * plain (its other users need that). */
extern int g_cupId, g_localPcbRole, g_gameMode, g_roundIndex;
extern enum CharacterId g_characterId;
extern enum CcClass g_ccClass;
extern int g_kartVariant, g_raceRewardItem;
extern unsigned char g_raceTimerOn, g_lakituStartAnimDone, g_namCamFlag;
extern unsigned char g_autoAccelerate;
extern unsigned char g_roundItemChoices[3];
extern int g_itemChoiceMode;
extern volatile int g_raceCounter;
#include "game/clYokome.h"
#include "game/DisplayBuffer.h"
#include "game/AIItemSlot.h"
/* Not from SpriteHandle.h: headers included above declare some of its
 * functions with other parameter types, which C++ rejects. */
void SpriteHandle_ResetAll();
#include "game/clRom.h"
#include "game/types/clMnSetting.h"
/* clGame.cpp's, not from clGame.h (see the note on g_raceCounter above). */
int SetTimerModeEnabled(int); int SetCourseParams(int, int, int, int);
int RaceSlot_FillRandomCpus(int, int, int);
int GetDisplayBufferIndex(void);
int RaceSlot_InitSlot(int, int, int, int, int);
int RaceSlot_SetItemSlotByte(int i, int slot, unsigned char v);
void SetKartVariant(int);
#include "game/WrapInRange.h"
#include "game/CupRoundTable.h"
#include "game/ItemAlias.h"
#include "game/Profiler.h"
/* clGame.cpp's, not from clGame.h (see the note on g_raceCounter above). */
const char *DebugOverlay_GetCupLabel(int);
const char *DebugOverlay_GetLongRoundLabel(int);
const char *DebugOverlay_GetDaytimeLabel(int);
const char *GetCharacterName(int);
}

#include "game/clEzTopInterface.h"

class clEzTopForText : public clEzTopInterface {
public:
    clEzTopForText();
    virtual ~clEzTopForText();
    virtual void Destroy();
    virtual void Update();
    virtual void Draw();
    /* row: the debug menu line the cursor is on, named after its label
     * in Draw; repeatDelay: frames until a held button steps an item row
     * again */
    enum Row {
        ROW_STAGE = 0,
        ROW_STAGE_TYPE = 1,
        ROW_DIRECTION = 2,
        ROW_TIME_ZONE = 3,
        ROW_PLAY_CHARA = 4,
        ROW_KART_TYPE = 5,
        ROW_GAME_MODE = 6,
        ROW_ENEMY_MAX = 7,
        ROW_TIME_COUNT = 8,
        ROW_ROUND = 9,
        ROW_CLASS = 10,
        ROW_JUMP_TYPE = 11,
        ROW_ENEMY_LEVEL = 12,
        ROW_ITEM_0 = 13,
        ROW_ITEM_1 = 14,
        ROW_ITEM_2 = 15
    };
    int row, repeatDelay;
    ItemSelectChildSprite *widgets[3];
};

class clEzTop : public clJobRunner {
public:
    clEzTop();
    virtual int Update();
    virtual void Draw();
    virtual ~clEzTop();
    clEzTopInterface *scene;
    int cup, longRound, variant, reverse, startAnim, timer, enemyMax, randomItem;
    int role, modeFlag, character, kart, menuId, mode, roundIndex, timerOn, enemyLevel;
    CreditHud *display;
};

extern "C" {
unsigned char g_ezTopFirstCreate = 1;
unsigned char g_ezTopUseMenuSystem = 1;
int g_ezTopDefaultItems[3] = {114, 115, 115};
}

extern "C" struct clJobRunner *clEzTop_Create() {
    if (g_ezTopFirstCreate == 1) {
        g_ezTopUseMenuSystem = 0;
        g_ezTopFirstCreate = 0;
    }
    return new clEzTop;
}

clEzTop::~clEzTop() {
    delete display;
    SetTimerModeEnabled(timer);
    SetCourseParams(cup, longRound, variant, reverse);
    int slot = RaceSlot_FillRandomCpus(0, character, enemyMax);
    g_lakituStartAnimDone = startAnim != 0;
    g_autoAccelerate = role == 0 ? randomItem != 0 : false;
    RaceSlot_InitSlot(slot, GetDisplayBufferIndex(), character, 1, 0);
    g_characterId = (CharacterId)character;
    signed char firstItem = g_ezTopDefaultItems[0];
    g_itemChoiceMode = modeFlag;
    RaceSlot_SetItemSlotByte(slot, 0, firstItem);
    signed char item = g_ezTopDefaultItems[1];
    RaceSlot_SetItemSlotByte(slot, 1, item);
    item = g_ezTopDefaultItems[2];
    RaceSlot_SetItemSlotByte(slot, 2, item);
    g_roundItemChoices[0] = g_ezTopDefaultItems[0];
    g_roundItemChoices[1] = g_ezTopDefaultItems[1];
    g_roundItemChoices[2] = g_ezTopDefaultItems[2];
    g_gameMode = mode;
    g_roundIndex = roundIndex;
    g_raceTimerOn = timerOn != 0;
    SetKartVariant(kart);
    g_namCamFlag = 1;
    if (enemyLevel == 0) {
        g_raceCounter = 0;
        g_raceCounter = 1;
        SetTableVariant(1);
    } else if (enemyLevel == 1) {
        g_raceCounter = 0;
        SetTableVariant(0);
    } else {
        g_raceCounter = 0;
        g_raceCounter = 1;
        SetTableVariant(2);
    }
    g_playerData.lastCharacter = character;
    SpriteHandle_ResetAll();
    clRom_PurgeAll();
}

int clEzTop::Update() {
    if (!scene) {
        return 4;
    }
    if (!scene->done) {
        scene->Update();
    } else {
        if (scene) {
            timer = scene->timer;
            cup = scene->cup;
            longRound = scene->longRound;
            variant = scene->variant;
            reverse = scene->reverse;
            character = scene->character;
            enemyMax = scene->enemyMax;
            startAnim = scene->startAnim;
            randomItem = scene->randomItem;
            role = scene->role;
            modeFlag = scene->modeFlag;
            g_ezTopDefaultItems[0] = scene->items[0];
            g_ezTopDefaultItems[1] = scene->items[1];
            g_ezTopDefaultItems[2] = scene->items[2];
            mode = scene->mode;
            roundIndex = scene->roundIndex;
            timerOn = scene->timerOn;
            kart = scene->kart;
            enemyLevel = scene->enemyLevel;
            g_raceRewardItem = g_ezTopDefaultItems[0];
        }
        scene->Destroy();
        scene = 0;
    }
    display->Update();
    return -2;
}

void clEzTop::Draw() {
    if (scene) {
        if (!scene->done) {
            scene->Draw();
        }
        display->Draw();
    }
}

clEzTop::clEzTop() {
    scene = 0;
    DisplayBuffers_Reset();
    cup = g_cupId;
    longRound = 0;
    variant = 0;
    reverse = 0;
    startAnim = 1;
    randomItem = 0;
    role = g_localPcbRole;
    timer = 1;
    enemyMax = 5;
    character = g_characterId;
    modeFlag = 1;
    menuId = 43;
    mode = g_gameMode;
    roundIndex = g_roundIndex;
    timerOn = g_raceTimerOn;
    kart = g_kartVariant;
    if (kart < 0) {
        kart = 0;
    }
    switch (GetTableVariant()) {
    case 0:
        enemyLevel = 1;
        break;
    case 1:
        enemyLevel = 0;
        break;
    case 2:
        enemyLevel = 2;
        break;
    default:
        enemyLevel = 1;
        break;
    }
    display = new CreditHud(0);
    if (g_ezTopUseMenuSystem) {
        scene = dynamic_cast<clEzTopInterface *>(clMnSystem_Create());
    } else {
        scene = dynamic_cast<clEzTopInterface *>((clSceneInterface *)new clEzTopForText);
    }
    if (scene) {
        scene->timer = timer;
        scene->cup = cup;
        scene->longRound = longRound;
        scene->variant = variant;
        scene->reverse = reverse;
        scene->character = character;
        scene->enemyMax = enemyMax;
        scene->startAnim = startAnim;
        scene->randomItem = randomItem;
        scene->role = role;
        scene->modeFlag = modeFlag;
        scene->items[0] = g_ezTopDefaultItems[0];
        scene->items[1] = g_ezTopDefaultItems[1];
        scene->items[2] = g_ezTopDefaultItems[2];
        scene->kart = kart;
        scene->enemyLevel = enemyLevel;
    }
}

clEzTopInterface::clEzTopInterface() {
    cup = g_cupId;
    longRound = 0;
    variant = 0;
    reverse = 0;
    startAnim = 1;
    randomItem = 0;
    role = g_localPcbRole;
    timer = 1;
    enemyMax = 5;
    modeFlag = 1;
    character = g_characterId;
    mode = g_gameMode;
    roundIndex = g_roundIndex;
    cc = g_ccClass;
    timerOn = g_raceTimerOn;
    kart = g_kartVariant;
    enemyLevel = 1;
    if (kart < 0) {
        kart = 0;
    }
}

clEzTopForText::~clEzTopForText() {
    delete widgets[2];
    delete widgets[1];
    delete widgets[0];
    JobRunner_Destroy();
    CupRoundTable_Destroy();
    g_ccClass = (CcClass)cc;
    InputCmd_SetJumpMode(jumpMode);
}

clEzTopForText::clEzTopForText() {
    repeatDelay = 0;
    CupRoundTable_GetInstance();
    JobRunner_GetInstance();
    row = ROW_STAGE;
    widgets[0] = new ItemSelectChildSprite(0);
    widgets[1] = new ItemSelectChildSprite(0);
    widgets[2] = new ItemSelectChildSprite(0);
    SetWidgetPosition(widgets[0], 140.0f, 210.0f);
    SetWidgetPosition(widgets[1], 240.0f, 210.0f);
    SetWidgetPosition(widgets[2], 340.0f, 210.0f);
    jumpMode = InputCmd_GetJumpMode();
}

void clEzTopForText::Destroy() { delete this; }

extern "C" {
/* fakematch (assumed object): the .sdata2 run puts "BATTLE" right after
 * "REVERSE", ahead of the class names, while kEzGameModeNames, which uses
 * it, comes after the item names. Literals are pooled, so an object
 * between the direction and the class tables named "BATTLE" first; nothing
 * reads that object and the linker dropped it. kEzBattleName stands in for
 * it (name and type are not known). natural: that object as it was. */
const char *kEzDirectionNames[2] = {"STRAIGHT", "REVERSE"};
const char *kEzBattleName = "BATTLE";
const char *kEzClassNames[3] = {" 50cc", "100cc", "150cc"};
const char *kEzKartTypeNames[4] = {"NORMAL", "GOLD", "ORIGINAL", "ORIGINAL ENHANCED"};
const char *kEzTimeCountNames[2] = {"OFF", "ON"};
const char *kEzItemCategoryNames[12] = {"ERROR", "SWING", "USE", "EAT", "TAKE", "THROWFRONT", "THROWBACK", "PUTBACK", "PUTBACK", "SETBACK", "BAZOOKA", "SP"};
const char *kEzGameModeNames[4] = {"GRAND PRIX", "TIME ATTACK", "BATTLE", "INTRUSION"};
extern const char *const kEzJumpTypeNames[3] = {"ACCEL And BRAKE", "ACCEL Add BRAKE", "DOUBLE ACCEL"};
const char *kEzEnemyLevelNames[3] = {"LOW", "NORMAL", "HIGH"};

}

bool EzBrakePressed(InputPlayer *player);
void clEzTopForText::Update() {
    InputPlayer *input = GetInputManager()->GetPlayer(0);
    unsigned char pressed = input->IsPressed(1);
    switch (row) {
    case ROW_STAGE:
        if (pressed == 1) {
            cup++;
            cup = WrapInRange(cup, 0, 16);
        }
        break;
    case ROW_STAGE_TYPE:
        if (pressed == 1) {
            longRound++;
            longRound = WrapInRange(longRound, 0, 1);
        }
        break;
    case ROW_DIRECTION:
        if (pressed == 1) {
            reverse++;
            reverse = WrapInRange(reverse, 0, 1);
        }
        break;
    case ROW_TIME_ZONE:
        if (pressed == 1) {
            variant++;
            variant = WrapInRange(variant, 0, 3);
        }
        break;
    case ROW_PLAY_CHARA:
        if (pressed == 1) {
            character++;
            character = WrapInRange(character, 0, 12);
        }
        break;
    case ROW_KART_TYPE:
        if (pressed == 1) {
            kart++;
            kart = WrapInRange(kart, 0, 3);
        }
        break;
    case ROW_GAME_MODE:
        if (pressed == 1) {
            mode++;
            mode = WrapInRange(mode, 0, 2);
        }
        break;
    case ROW_ENEMY_MAX:
        if (pressed == 1) {
            enemyMax++;
            enemyMax = WrapInRange(enemyMax, 0, 7);
        }
        break;
    case ROW_TIME_COUNT:
        if (pressed == 1) {
            if (timerOn == 0) {
                timerOn = 1;
            } else {
                timerOn = 0;
            }
        }
        break;
    case ROW_ROUND:
        if (pressed == 1) {
            if (GetInputManager()->GetPlayer(0)->IsPressed(1) == 1) {
                roundIndex++;
                roundIndex = WrapInRange(roundIndex, 0, 7);
            }
            if (mode == 0) {
                longRound = CupRoundTable_GetCourse(CupRoundTable_GetInstance(), cup, roundIndex);
                variant = CupRoundTable_GetVariant(CupRoundTable_GetInstance(), cup, roundIndex);
                reverse = CupRoundTable_GetReverse(CupRoundTable_GetInstance(), cup, roundIndex);
            }
        }
        break;
    case ROW_CLASS:
        if (pressed == 1) {
            cc++;
            cc = WrapInRange(cc, 0, 2);
        }
        break;
    case ROW_JUMP_TYPE:
        if (pressed == 1) {
            jumpMode++;
            jumpMode = WrapInRange(jumpMode, JUMP_INPUT_ACCEL_AND_BRAKE, JUMP_INPUT_DOUBLE_ACCEL);
        }
        break;
    case ROW_ITEM_0: {
        bool backward;
        unsigned char held;
        unsigned char down;
        InputPlayer *player;
        player = GetInputManager()->GetPlayer(0);
        down = player->IsPressed(1);
        held = player->IsHeld(1);
        backward = EzBrakePressed(player);
        if (down == 1) {
            repeatDelay = 0;
        }
        if (held == 1) {
            if (repeatDelay > 0) {
                repeatDelay--;
            } else {
                repeatDelay = 10;
                do {
                    if (backward) {
                        items[0]--;
                        if (items[0] <= 1) {
                            items[0] = 276;
                        }
                    } else {
                        items[0]++;
                        if (items[0] >= 277) {
                            items[0] = 1;
                        }
                    }
                } while ((signed char)ItemClass_IsSelectable(items[0]) == 0);
            }
        }
        break;
    }
    case ROW_ITEM_1: {
        bool backward;
        unsigned char held;
        unsigned char down;
        InputPlayer *player;
        player = GetInputManager()->GetPlayer(0);
        down = player->IsPressed(1);
        held = player->IsHeld(1);
        backward = EzBrakePressed(player);
        if (down == 1) {
            repeatDelay = 0;
        }
        if (held == 1) {
            if (repeatDelay > 0) {
                repeatDelay--;
            } else {
                repeatDelay = 10;
                do {
                    if (backward) {
                        items[1]--;
                        if (items[1] <= 1) {
                            items[1] = 276;
                        }
                    } else {
                        items[1]++;
                        if (items[1] >= 277) {
                            items[1] = 1;
                        }
                    }
                } while ((signed char)ItemClass_IsSelectable(items[1]) == 0);
            }
        }
        break;
    }
    case ROW_ITEM_2: {
        bool backward;
        unsigned char held;
        unsigned char down;
        InputPlayer *player;
        player = GetInputManager()->GetPlayer(0);
        down = player->IsPressed(1);
        held = player->IsHeld(1);
        backward = EzBrakePressed(player);
        if (down == 1) {
            repeatDelay = 0;
        }
        if (held == 1) {
            if (repeatDelay > 0) {
                repeatDelay--;
            } else {
                repeatDelay = 10;
                do {
                    if (backward) {
                        items[2]--;
                        if (items[2] <= 1) {
                            items[2] = 276;
                        }
                    } else {
                        items[2]++;
                        if (items[2] >= 277) {
                            items[2] = 1;
                        }
                    }
                } while ((signed char)ItemClass_IsSelectable(items[2]) == 0);
            }
        }
        break;
    }
    case ROW_ENEMY_LEVEL:
        if (pressed == 1) {
            enemyLevel++;
            if (enemyLevel > 2) {
                enemyLevel = 0;
            }
        }
        break;
    }
    widgets[0]->SetItem(items[0], 0);
    widgets[1]->SetItem(items[1], 0);
    widgets[2]->SetItem(items[2], 0);
    widgets[0]->Update(1);
    widgets[1]->Update(1);
    widgets[2]->Update(1);
    if (!input->IsHeld(1)) {
        if (input->IsPressed(0x40) == 1) {
            row--;
        } else if (input->IsPressed(0x80) == 1) {
            row++;
        } else if (input->IsPressed(0x800)) {
            row++;
        }
    }
    row = WrapInRange(row, ROW_STAGE, ROW_ITEM_2);
    if (input->IsPressed(0x400) == 1) {
        done = 1;
    }
}

void clEzTopForText::Draw() {
    OverlayText(2, 0, row, ">>");
    OverlayText(2, 3, 0, "stage       : %02d : %s", cup, DebugOverlay_GetCupLabel(cup));
    OverlayText(2, 3, 1, "stage type  : %02d : %s", longRound, DebugOverlay_GetLongRoundLabel(longRound));
    OverlayText(2, 3, 2, "direction   : %02d : %s", reverse, kEzDirectionNames[reverse]);
    OverlayText(2, 3, 3, "time zone   : %02d : %s", variant, DebugOverlay_GetDaytimeLabel(variant));
    OverlayText(2, 3, 4, "play chara  : %02d : %s", character, GetCharacterName(character));
    OverlayText(2, 3, 5, "kart type   : %02d : %s", this->kart, kEzKartTypeNames[this->kart]);
    OverlayText(2, 3, 6, "game mode   : %02d : %s", this->mode, kEzGameModeNames[this->mode]);
    OverlayText(2, 3, 7, "enemy max   : %02d : MAX %02d", enemyMax, 7);
    OverlayText(2, 3, 8, "time count  : %02d : %s", timerOn, kEzTimeCountNames[timerOn]);
    OverlayText(2, 3, 9, "round       : %02d : Round %02d", roundIndex, roundIndex + 1);
    OverlayText(2, 3, 10, "class       : %02d : %s", cc, kEzClassNames[cc]);
    OverlayText(2, 3, 11, "jump type   : %02d : %s\n", jumpMode, kEzJumpTypeNames[jumpMode]);
    OverlayText(2, 3, 12, "EnemyLevel  : %02d : %s\n", enemyLevel, kEzEnemyLevelNames[enemyLevel]);
    OverlayText(2, 3, 13, "Item-0      :%03d : %s : %s", items[0],
                kEzItemCategoryNames[GetItemDataEntry_Bounded(items[0])->category],
                GetItemDataEntry_Bounded(items[0])->name);
    OverlayText(2, 3, 14, "Item-1      :%03d : %s : %s", items[1],
                kEzItemCategoryNames[GetItemDataEntry_Bounded(items[1])->category],
                GetItemDataEntry_Bounded(items[1])->name);
    OverlayText(2, 3, 15, "Item-2      :%03d : %s : %s", items[2],
                kEzItemCategoryNames[GetItemDataEntry_Bounded(items[2])->category],
                GetItemDataEntry_Bounded(items[2])->name);
    OverlayText(2, 3, 17, "[SELECT ITEM NAME]");
    OverlayText(2, 3, 18, "Item0 : %s", GetItemDataEntry_Bounded(items[0])->name);
    OverlayText(2, 3, 19, "Item1 : %s", GetItemDataEntry_Bounded(items[1])->name);
    OverlayText(2, 3, 20, "Item2 : %s", GetItemDataEntry_Bounded(items[2])->name);
    OverlayText(2, 3, 22, "ITEM SELECT TEST->");
    widgets[0]->Draw();
    if (modeFlag == 1) {
        widgets[1]->Draw();
        widgets[2]->Draw();
    }
}

/* Brake pedal travel that counts as a press on the debug menu. An ordinary
 * function defined last: -inline deferred generates it first, so its 0.5f is
 * numbered ahead of Draw's ">>" as in the target; the three calls in Update
 * are inlined and the linker drops this copy. ASSUMED name. */
bool EzBrakePressed(InputPlayer *player) { return player->GetBrake() >= 0.5f; }
