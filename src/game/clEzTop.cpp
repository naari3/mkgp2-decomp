/*
 * clEzTop: the debug race-setup mode. It owns a clEzTopForText scene (a
 * clEzTopInterface, which is a clSceneInterface) that lists the race settings
 * as text and edits them.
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
#include "game/InputButtons.h"
#include "game/GameIds.h"
#include "game/types/InputManager.h"
#include "game/clEzTop.h"
#include "game/clGame.h"
#include "game/clMnSystem.h"
#include "game/types/clSceneInterface.h"
#include "game/PlayerData.h"
#include "game/clJobRunner.h"
#include "game/TestMenuPage.h"
#include "game/ItemClassTable.h"
#include "game/InputJumpMode.h"
#include "game/types/operator_new.h"
#include "game/ItemSelectChildSprite.h"
#include "game/CreditHud.h"
#include "game/clEzTopInterface.h"
#include "game/speed_curves.h"
#include "game/clYokome.h"
#include "game/DisplayBuffer.h"
#include "game/AIItemSlot.h"
#include "game/clRom.h"
#include "game/clMnSetting.h"
#include "game/WrapInRange.h"
#include "game/CupRoundTable.h"
#include "game/ItemAlias.h"
#include "game/Profiler.h"
#include "game/SpriteHandle.h"
#include "game/KeepWithin.h"

inline void ItemSelectChildSprite::SetWidgetPosition(float x, float y) {
    this->x = x;
    baseY = y;
}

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
    void StepItem(int &item);
};

class clEzTop : public clJobRunner {
public:
    clEzTop();
    virtual int Update();
    virtual void Draw();
    virtual ~clEzTop();
    clEzTopInterface *scene;
    int cup, longRound, variant, reverse, startAnim, timer, enemyMax, autoAccelerate;
    int role, itemChoiceMode, character, kart, menuId, mode, roundIndex, timerOn, enemyLevel;
    CreditHud *display;
};

extern "C" {
unsigned char g_ezTopFirstCreate = 1;
unsigned char g_ezTopUseMenuSystem = 1;
/* Item ids: they go to g_roundItemChoices and RaceSlot_SetItemSlotByte as
 * they are, and the menu's widgets show them with SetItem (item ids). */
int g_ezTopDefaultItems[3] = {ITEM_YUKI_GUMO, ITEM_AMA_GUMO, ITEM_AMA_GUMO};
}

clJobRunner *clEzTop_Create() {
    if (g_ezTopFirstCreate == 1) {
        g_ezTopUseMenuSystem = 0;
        g_ezTopFirstCreate = 0;
    }
    return new clEzTop;
}

/* Hands the settings chosen on the debug top screen to the race: course,
 * character and CPU slots, items, mode, round, timer, kart, the CPU
 * strength (enemyLevel 0, 1, 2 = lap bonus set 1, 0, 2) and, with role 0,
 * auto-accelerate. */
clEzTop::~clEzTop() {
    delete display;
    SetTimerModeEnabled(timer);
    SetCourseParams(cup, longRound, variant, reverse);
    int slot = RaceSlot_FillRandomCpus(0, character, enemyMax);
    g_lakituStartAnimDone = startAnim != 0;
    g_autoAccelerate = role == 0 ? autoAccelerate != 0 : false;
    RaceSlot_InitSlot(slot, GetMyCabinetIndex(), character, 1, 0);
    g_characterId = (CharacterId)character;
    signed char firstItem = g_ezTopDefaultItems[0];
    g_itemChoiceMode = itemChoiceMode;
    RaceSlot_SetItemSlotByte(slot, 0, firstItem);
    signed char item = g_ezTopDefaultItems[1];
    RaceSlot_SetItemSlotByte(slot, 1, item);
    item = g_ezTopDefaultItems[2];
    RaceSlot_SetItemSlotByte(slot, 2, item);
    for (int i = 0; i < 3; i++) {
        g_roundItemChoices[i] = g_ezTopDefaultItems[i];
    }
    g_gameMode = mode;
    g_roundIndex = roundIndex;
    g_raceTimerOn = timerOn != 0;
    SetKartVariant(kart);
    g_namCamPhotoTaken = 1;
    if (enemyLevel == 0) {
        g_raceCounter = 0;
        g_raceCounter++;
        AI_SetLapBonusSet(1);
    } else if (enemyLevel == 1) {
        g_raceCounter = 0;
        AI_SetLapBonusSet(0);
    } else {
        g_raceCounter = 0;
        g_raceCounter++;
        AI_SetLapBonusSet(2);
    }
    g_playerData.lastCharacter = character;
    SpriteHandle_ResetAll();
    clRom_PurgeAll();
}

/* Runs the settings scene; once it is done, copies the settings back,
 * makes the first item the race reward item and destroys the scene. */
int clEzTop::Update() {
    if (!scene) {
        return SCENE_GAME_MAIN;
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
            autoAccelerate = scene->autoAccelerate;
            role = scene->role;
            itemChoiceMode = scene->itemChoiceMode;
            for (int i = 0; i < 3; i++) {
                g_ezTopDefaultItems[i] = scene->items[i];
            }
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
    return FLOWJUMP_STAY;
}

void clEzTop::Draw() {
    if (scene) {
        if (!scene->done) {
            scene->Draw();
        }
        display->Draw();
    }
}

/* Takes the current race settings as defaults and opens the settings
 * scene, the menu system or the text screen as g_ezTopUseMenuSystem says,
 * with those settings. */
clEzTop::clEzTop() {
    scene = 0;
    DisplayBuffers_Reset();
    cup = g_cupId;
    longRound = 0;
    variant = 0;
    reverse = 0;
    startAnim = 1;
    autoAccelerate = 0;
    role = g_localPcbRole;
    timer = 1;
    enemyMax = 5;
    character = g_characterId;
    itemChoiceMode = 1;
    menuId = 43;
    mode = g_gameMode;
    roundIndex = g_roundIndex;
    timerOn = g_raceTimerOn;
    kart = g_kartVariant;
    KeepAtLeast(kart, 0);
    switch (AI_GetLapBonusSet()) {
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
        scene->autoAccelerate = autoAccelerate;
        scene->role = role;
        scene->itemChoiceMode = itemChoiceMode;
        for (int i = 0; i < 3; i++) {
            scene->items[i] = g_ezTopDefaultItems[i];
        }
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
    autoAccelerate = 0;
    role = g_localPcbRole;
    timer = 1;
    enemyMax = 5;
    itemChoiceMode = 1;
    character = g_characterId;
    mode = g_gameMode;
    roundIndex = g_roundIndex;
    cc = g_ccClass;
    timerOn = g_raceTimerOn;
    kart = g_kartVariant;
    enemyLevel = 1;
    KeepAtLeast(kart, 0);
}

clEzTopForText::~clEzTopForText() {
    delete widgets[2];
    delete widgets[1];
    delete widgets[0];
    JobRunner_Destroy();
    CupRoundTable::Destroy();
    g_ccClass = (CcClass)cc;
    InputCmd_SetJumpMode(jumpMode);
}

clEzTopForText::clEzTopForText() {
    repeatDelay = 0;
    CupRoundTable::GetInstance();
    JobRunner_GetInstance();
    row = ROW_STAGE;
    widgets[0] = new ItemSelectChildSprite(0);
    widgets[1] = new ItemSelectChildSprite(0);
    widgets[2] = new ItemSelectChildSprite(0);
    widgets[0]->SetWidgetPosition(140.0f, 210.0f);
    widgets[1]->SetWidgetPosition(240.0f, 210.0f);
    widgets[2]->SetWidgetPosition(340.0f, 210.0f);
    jumpMode = InputCmd_GetJumpMode();
}

void clEzTopForText::Destroy() { delete this; }

extern "C" {
const char *kEzDirectionNames[2] = {"STRAIGHT", "REVERSE"};
/* ASSUMED: a table nothing reads. "BATTLE" stands in .sdata2 between the
 * directions and the classes, although the game modes further down are the
 * first to use it, so a table here named it before them. The compiler drops an
 * unused static table; its other entries, if any, are strings that stand
 * further down too or are not kept. */
static const char *kEzBattleNames[1] = {"BATTLE"};
const char *kEzClassNames[3] = {" 50cc", "100cc", "150cc"};
const char *kEzKartTypeNames[4] = {"NORMAL", "GOLD", "ORIGINAL", "ORIGINAL ENHANCED"};
const char *kEzTimeCountNames[2] = {"OFF", "ON"};
const char *kEzItemCategoryNames[12] = {"ERROR", "SWING", "USE", "EAT", "TAKE", "THROWFRONT", "THROWBACK", "PUTBACK", "PUTBACK", "SETBACK", "BAZOOKA", "SP"};
const char *kEzGameModeNames[4] = {"GRAND PRIX", "TIME ATTACK", "BATTLE", "INTRUSION"};
extern const char *const kEzJumpTypeNames[3] = {"ACCEL And BRAKE", "ACCEL Add BRAKE", "DOUBLE ACCEL"};
const char *kEzEnemyLevelNames[3] = {"LOW", "NORMAL", "HIGH"};

}

bool EzBrakePressed(InputPlayer *player);

/* The accelerator steps the item of a row through the selectable items, down
 * with the brake held; it repeats every 10 frames while held. */
inline void clEzTopForText::StepItem(int &item) {
    InputPlayer *player = GetInputManager()->GetPlayer(0);
    unsigned char down = player->IsPressed(INPUT_DECIDE);
    unsigned char held = player->IsHeld(INPUT_DECIDE);
    bool backward = EzBrakePressed(player);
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
                    item--;
                    if (item <= 1) {
                        item = ITEM_COUNT - 1;
                    }
                } else {
                    item++;
                    if (item >= ITEM_COUNT) {
                        item = 1;
                    }
                }
            } while ((signed char)ItemClass_IsSelectable(item) == 0);
        }
    }
}

/* On decide, the setting moves to its next value, wrapping after last. */
static inline void StepSetting(unsigned char pressed, int &value, int last) {
    if (pressed == 1) {
        value++;
        value = WrapInRange(value, 0, last);
    }
}

/* Decide changes the setting of the row under the cursor (each wraps around;
 * the round row also takes the course of that round of the cup in grand
 * prix); up and down, or service, move the cursor while decide is not held;
 * cancel ends the scene. */
void clEzTopForText::Update() {
    InputPlayer *input = GetInputManager()->GetPlayer(0);
    unsigned char pressed = input->IsPressed(INPUT_DECIDE);
    switch (row) {
    case ROW_STAGE:
        StepSetting(pressed, cup, 16);
        break;
    case ROW_STAGE_TYPE:
        StepSetting(pressed, longRound, 1);
        break;
    case ROW_DIRECTION:
        StepSetting(pressed, reverse, 1);
        break;
    case ROW_TIME_ZONE:
        StepSetting(pressed, variant, 3);
        break;
    case ROW_PLAY_CHARA:
        StepSetting(pressed, character, 12);
        break;
    case ROW_KART_TYPE:
        StepSetting(pressed, kart, 3);
        break;
    case ROW_GAME_MODE:
        StepSetting(pressed, mode, 2);
        break;
    case ROW_ENEMY_MAX:
        StepSetting(pressed, enemyMax, 7);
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
            if (GetInputManager()->GetPlayer(0)->IsPressed(INPUT_DECIDE) == 1) {
                roundIndex++;
                roundIndex = WrapInRange(roundIndex, 0, 7);
            }
            if (mode == 0) {
                longRound = CupRoundTable::GetInstance()->GetLongRound(cup, roundIndex);
                variant = CupRoundTable::GetInstance()->GetVariant(cup, roundIndex);
                reverse = CupRoundTable::GetInstance()->GetReverse(cup, roundIndex);
            }
        }
        break;
    case ROW_CLASS:
        StepSetting(pressed, cc, 2);
        break;
    case ROW_JUMP_TYPE:
        if (pressed == 1) {
            jumpMode++;
            jumpMode = WrapInRange(jumpMode, JUMP_INPUT_ACCEL_AND_BRAKE, JUMP_INPUT_DOUBLE_ACCEL);
        }
        break;
    case ROW_ITEM_0: {
        StepItem(items[0]);
        break;
    }
    case ROW_ITEM_1: {
        StepItem(items[1]);
        break;
    }
    case ROW_ITEM_2: {
        StepItem(items[2]);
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
    if (!input->IsHeld(INPUT_DECIDE)) {
        if (input->IsPressed(INPUT_UP) == 1) {
            row--;
        } else if (input->IsPressed(INPUT_DOWN) == 1) {
            row++;
        } else if (input->IsPressed(INPUT_SERVICE)) {
            row++;
        }
    }
    row = WrapInRange(row, ROW_STAGE, ROW_ITEM_2);
    if (input->IsPressed(INPUT_CANCEL) == 1) {
        done = 1;
    }
}

/* One text line per setting with ">>" at the cursor row, the item names,
 * and the item widgets (the second and third only when itemChoiceMode is 1). */
void clEzTopForText::Draw() {
    OverlayText(2, 0, row, ">>");
    OverlayText(2, 3, 0, "stage       : %02d : %s", cup, DebugOverlay_GetCupLabel(cup));
    OverlayText(2, 3, 1, "stage type  : %02d : %s", longRound, DebugOverlay_GetLongRoundLabel(longRound));
    OverlayText(2, 3, 2, "direction   : %02d : %s", reverse, kEzDirectionNames[reverse]);
    OverlayText(2, 3, 3, "time zone   : %02d : %s", variant, DebugOverlay_GetDaytimeLabel(variant));
    OverlayText(2, 3, 4, "play chara  : %02d : %s", character, GetCharacterName(character));
    OverlayText(2, 3, 5, "kart type   : %02d : %s", kart, kEzKartTypeNames[kart]);
    OverlayText(2, 3, 6, "game mode   : %02d : %s", mode, kEzGameModeNames[mode]);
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
    if (itemChoiceMode == 1) {
        widgets[1]->Draw();
        widgets[2]->Draw();
    }
}

/* Brake pedal travel that counts as a press on the debug menu. An ordinary
 * function defined last: -inline deferred generates it first, so its 0.5f is
 * numbered ahead of Draw's ">>" as in the target; the three calls in Update
 * are inlined and the linker drops this copy. ASSUMED name. */
bool EzBrakePressed(InputPlayer *player) { return player->GetBrake() >= 0.5f; }
