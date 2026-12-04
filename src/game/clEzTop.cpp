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
#define CLSCENEINTERFACE_WEAK_TABLE
#include "game/types/clSceneInterface.h"
#include "game/types/PlayerData.h"
#include "game/types/clJobRunner.h"
#include "game/TestMenuPage.h"
#include "game/ItemClassTable.h"
#include "game/InputJumpMode.h"
#include "game/types/size_t.h"
void *operator new(size_t);
void operator delete(void *) throw();

extern "C" {
extern const float DebugOverlay_RaceConfig_rodata_803BE6C0[255] = {
    1.0f, 0.699999988079071f, 0.8999999761581421f, 0.0f, 0.0f, 500.0f, 66.66667f,
    1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f,
    66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f, 66.66667f,
    1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f,
    66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f, 66.66667f,
    1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f,
    66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f, 66.66667f,
    1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f,
    66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f, 66.66667f,
    1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f,
    66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f, 66.66667f,
    1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f,
    66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f, 66.66667f,
    1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f,
    66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f, 66.66667f,
    1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f,
    66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f, 66.66667f,
    1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f,
    66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f, 66.66667f,
    1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f,
    66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f, 66.66667f,
    1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f,
    66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f, 66.66667f,
    1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f,
    66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f, 83.333336f,
    1000.0f, 83.333336f, 2000.0f, 83.333336f, 3000.0f, 83.333336f, 4000.0f,
    83.333336f, 5000.0f, 83.333336f, 0.0f, 0.0f, 500.0f, 83.333336f,
    1000.0f, 83.333336f, 2000.0f, 83.333336f, 3000.0f, 83.333336f, 4000.0f,
    83.333336f, 5000.0f, 83.333336f, 0.0f, 0.0f, 500.0f, 83.333336f,
    1000.0f, 83.333336f, 2000.0f, 83.333336f, 3000.0f, 83.333336f, 4000.0f,
    83.333336f, 5000.0f, 83.333336f, 0.0f, 0.0f, 500.0f, 83.333336f,
    1000.0f, 83.333336f, 2000.0f, 83.333336f, 3000.0f, 83.333336f, 4000.0f,
    83.333336f, 5000.0f, 83.333336f, 0.0f, 0.0f, 500.0f, 83.333336f,
    1000.0f, 83.333336f, 2000.0f, 83.333336f, 3000.0f, 83.333336f, 4000.0f,
    83.333336f, 5000.0f, 83.333336f, 0.0f, 0.0f, 500.0f, 83.333336f,
    1000.0f, 83.333336f, 2000.0f, 83.333336f, 3000.0f, 83.333336f, 4000.0f,
    83.333336f, 5000.0f, 83.333336f,
};
}

#include "game/ItemSelectChildSprite.h"
static inline void SetWidgetPosition(ItemSelectChildSprite *w, float x, float y) { w->x = x; w->baseY = y; }
#include "game/CreditHud.h"

extern "C" {
extern int g_cupId, g_localPcbRole, g_characterId, g_gameMode, g_roundIndex;
extern int g_ccClass, g_kartVariant, g_humanPlayerCount;
extern unsigned char g_rendererGateFlag, g_lakituStartAnimDone, g_namCamFlag;
extern unsigned char g_autoAccelerate;
extern unsigned char g_roundItemChoices[3];
extern int g_itemChoiceMode;
extern volatile int g_raceCounter;
extern PlayerData g_playerData;
extern const float lbl_806DA688, lbl_806DA690, lbl_806DA694, lbl_806DA698, lbl_806DA69C;
extern const char lbl_806DA68C[3];
void __dt__21ItemSelectChildSpriteFv(ItemSelectChildSprite *, int);
void JobRunner_Destroy(); void CupRoundTable_Destroy();
void DisplayBuffers_Reset(); int GetTableVariant();
clSceneInterface *clMnSystem_Create();
void *CupRoundTable_GetInstance(); void JobRunner_GetInstance();
void CreditHud_Draw(CreditHud *); void CreditHud_Update(CreditHud *);
void CreditHud_dtor(CreditHud *, int);
void SetTimerModeEnabled(int); void SetCourseParams(int, int, int, int);
int VSMode_SeedRandomItemSequence(int, int, int);
int GetDisplayBufferIndex();
int RaceSlot_InitSlot(int, int, int, int, int);
int RaceSlot_SetItemSlotByte(int, int, unsigned char);
void SetKartVariant(int); void SetTableVariant(int);
void SpriteHandle_ResetAll(); void clRom_PurgeAll();
int WrapInRange(int, int, int);
int CupRoundTable_GetCourse(void *, int, int);
int CupRoundTable_GetVariant(void *, int, int);
int CupRoundTable_GetRound(void *, int, int);
signed char ItemClass_GetFlagByte0(int);
void ItemSelectChildSprite_SetItem(ItemSelectChildSprite *, int, unsigned char);
void ItemSelectChildSprite_Update(ItemSelectChildSprite *, int);
void OverlayText(int, int, int, const char *, ...);
const char *DebugOverlay_GetCupLabel(int);
const char *DebugOverlay_GetLongRoundLabel(int);
const char *DebugOverlay_GetDaytimeLabel(int);
const char *GetCharacterName(int);
void ItemSelectChildSprite_Draw(void *);
extern const char lbl_806DA600[];
extern const char lbl_806DA608[];
extern const char lbl_806DA638[];
extern const char lbl_806DA63C[];
extern const char lbl_806DA610[];
extern const char lbl_806DA618[];
extern const char lbl_806DA620[];
extern const char lbl_806DA628[];
extern const char lbl_806DA630[];
extern const char lbl_806DA640[];
extern const char lbl_806DA648[];
extern const char lbl_806DA650[];
extern const char lbl_806DA654[];
extern const char lbl_806DA658[];
extern const char lbl_806DA660[];
extern const char lbl_806DA668[];
extern const char lbl_806DA670[];
extern const char lbl_806DA678[];
extern const char lbl_806DA67C[];
extern const char lbl_806DA680[];
}

#include "game/clEzTopInterface.h"

class clEzTopForText : public clEzTopInterface {
public:
    clEzTopForText();
    virtual ~clEzTopForText();
    virtual void Destroy();
    virtual void Update();
    virtual void Draw();
    int state, state2;
    ItemSelectChildSprite *widgets[3];
};

class clEzTop : public clJobRunner {
public:
    clEzTop();
    virtual int Update();
    virtual void Draw();
    virtual ~clEzTop();
    clEzTopInterface *scene;
    int cup, course, variant, round, startAnim, timer, itemCount, randomItem;
    int role, modeFlag, character, kart, menuId, mode, roundIndex, gate, selection;
    CreditHud *display;
};

extern "C" {
unsigned char g_ezTopFirstCreate = 1;
unsigned char g_ezTopUseMenuSystem = 1;
int DebugOverlay_RaceConfig_data_804E53B0[3] = {114, 115, 115};
}

extern "C" clEzTop *clEzTop_Create() {
    if (g_ezTopFirstCreate == 1) { g_ezTopUseMenuSystem = 0; g_ezTopFirstCreate = 0; }
    return new clEzTop;
}

clEzTop::~clEzTop() {
    CreditHud_dtor(display, 1);
    SetTimerModeEnabled(timer);
    SetCourseParams(cup, course, variant, round);
    int slot = VSMode_SeedRandomItemSequence(0, character, itemCount);
    g_lakituStartAnimDone = startAnim != 0;
    g_autoAccelerate = role == 0 ? randomItem != 0 : false;
    RaceSlot_InitSlot(slot, GetDisplayBufferIndex(), character, 1, 0);
    g_characterId = character;
    signed char firstItem = DebugOverlay_RaceConfig_data_804E53B0[0];
    g_itemChoiceMode = modeFlag;
    RaceSlot_SetItemSlotByte(slot, 0, firstItem);
    signed char item = DebugOverlay_RaceConfig_data_804E53B0[1];
    RaceSlot_SetItemSlotByte(slot, 1, item);
    item = DebugOverlay_RaceConfig_data_804E53B0[2];
    RaceSlot_SetItemSlotByte(slot, 2, item);
    g_roundItemChoices[0] = DebugOverlay_RaceConfig_data_804E53B0[0]; g_roundItemChoices[1] = DebugOverlay_RaceConfig_data_804E53B0[1];
    g_roundItemChoices[2] = DebugOverlay_RaceConfig_data_804E53B0[2];
    g_gameMode = mode; g_roundIndex = roundIndex;
    g_rendererGateFlag = gate != 0;
    SetKartVariant(kart);
    g_namCamFlag = 1;
    if (selection == 0) { g_raceCounter = 0; g_raceCounter = 1; SetTableVariant(1); }
    else if (selection == 1) { g_raceCounter = 0; SetTableVariant(0); }
    else { g_raceCounter = 0; g_raceCounter = 1; SetTableVariant(2); }
    g_playerData.variant = character;
    SpriteHandle_ResetAll(); clRom_PurgeAll();
}

int clEzTop::Update() {
    if (!scene) return 4;
    if (!scene->done) scene->Update();
    else {
        if (scene) {
            timer = scene->timer; cup = scene->cup;
            course = scene->course; variant = scene->variant;
            round = scene->round; character = scene->character;
            itemCount = scene->itemCount; startAnim = scene->startAnim;
            randomItem = scene->randomItem; role = scene->role;
            modeFlag = scene->modeFlag;
            DebugOverlay_RaceConfig_data_804E53B0[0] = scene->items[0]; DebugOverlay_RaceConfig_data_804E53B0[1] = scene->items[1];
            DebugOverlay_RaceConfig_data_804E53B0[2] = scene->items[2];
            mode = scene->mode; roundIndex = scene->roundIndex;
            gate = scene->gate; kart = scene->kart;
            selection = scene->selection; g_humanPlayerCount = DebugOverlay_RaceConfig_data_804E53B0[0];
        }
        scene->Destroy();
        scene = 0;
    }
    CreditHud_Update(display);
    return -2;
}

void clEzTop::Draw() {
    if (scene) {
        if (!scene->done) scene->Draw();
        CreditHud_Draw(display);
    }
}

clEzTop::clEzTop() {
    scene = 0;
    DisplayBuffers_Reset();
    cup = g_cupId; course = 0; variant = 0; round = 0; startAnim = 1; randomItem = 0;
    role = g_localPcbRole; timer = 1; itemCount = 5; character = g_characterId;
    modeFlag = 1; menuId = 43; mode = g_gameMode; roundIndex = g_roundIndex;
    gate = g_rendererGateFlag; kart = g_kartVariant;
    if (kart < 0) kart = 0;
    switch (GetTableVariant()) {
    case 0: selection = 1; break;
    case 1: selection = 0; break;
    case 2: selection = 2; break;
    default: selection = 1; break;
    }
    display = new CreditHud(0);
    if (g_ezTopUseMenuSystem) scene = dynamic_cast<clEzTopInterface *>(clMnSystem_Create());
    else scene = dynamic_cast<clEzTopInterface *>((clSceneInterface *)new clEzTopForText);
    if (scene) {
        scene->timer = timer; scene->cup = cup; scene->course = course;
        scene->variant = variant; scene->round = round; scene->character = character;
        scene->itemCount = itemCount; scene->startAnim = startAnim;
        scene->randomItem = randomItem; scene->role = role; scene->modeFlag = modeFlag;
        scene->items[0] = DebugOverlay_RaceConfig_data_804E53B0[0]; scene->items[1] = DebugOverlay_RaceConfig_data_804E53B0[1];
        scene->items[2] = DebugOverlay_RaceConfig_data_804E53B0[2]; scene->kart = kart; scene->selection = selection;
    }
}

clEzTopInterface::clEzTopInterface() {
    cup = g_cupId; course = 0; variant = 0; round = 0; startAnim = 1; randomItem = 0;
    role = g_localPcbRole; timer = 1; itemCount = 5; modeFlag = 1;
    character = g_characterId; mode = g_gameMode; roundIndex = g_roundIndex;
    cc = g_ccClass; gate = g_rendererGateFlag; kart = g_kartVariant; selection = 1;
    if (kart < 0) kart = 0;
}

clEzTopForText::~clEzTopForText() {
    __dt__21ItemSelectChildSpriteFv(widgets[2], 1);
    __dt__21ItemSelectChildSpriteFv(widgets[1], 1);
    __dt__21ItemSelectChildSpriteFv(widgets[0], 1);
    JobRunner_Destroy();
    CupRoundTable_Destroy();
    g_ccClass = cc;
    InputCmd_SetGlobalConfig(jumpMode);
}

clEzTopForText::clEzTopForText() {
    state2 = 0;
    CupRoundTable_GetInstance(); JobRunner_GetInstance(); state = 0;
    widgets[0] = new ItemSelectChildSprite(0); widgets[1] = new ItemSelectChildSprite(0); widgets[2] = new ItemSelectChildSprite(0);
    SetWidgetPosition(widgets[0], lbl_806DA690, lbl_806DA694);
    SetWidgetPosition(widgets[1], lbl_806DA698, lbl_806DA694);
    SetWidgetPosition(widgets[2], lbl_806DA69C, lbl_806DA694);
    jumpMode = InputCmd_GetGlobalConfig();
}

void clEzTopForText::Destroy() {
    delete this;
}

extern "C" {
extern const char lbl_803BEAE4[9] = "STRAIGHT";
extern const char lbl_803BEAF0[9] = "ORIGINAL";
extern const char lbl_803BEAFC[18] = "ORIGINAL ENHANCED";
extern const char lbl_803BEB10[11] = "THROWFRONT";
extern const char lbl_803BEB1C[10] = "THROWBACK";
extern const char lbl_803BEB28[11] = "GRAND PRIX";
extern const char lbl_803BEB34[12] = "TIME ATTACK";
extern const char lbl_803BEB40[10] = "INTRUSION";
extern const char lbl_803BEB4C[16] = "ACCEL And BRAKE";
extern const char lbl_803BEB5C[16] = "ACCEL Add BRAKE";
extern const char lbl_803BEB6C[13] = "DOUBLE ACCEL";
extern const char *const lbl_803BEB7C[3] = {lbl_803BEB4C, lbl_803BEB5C, lbl_803BEB6C};
const char *DebugOverlay_RaceConfig_data_806D0064[2] = {lbl_803BEAE4, lbl_806DA600};
const char *DebugOverlay_RaceConfig_data_806D006C[2] = {lbl_806DA638, lbl_806DA63C};
const char *lbl_804E53C8[3] = {lbl_806DA610, lbl_806DA618, lbl_806DA620};
const char *lbl_804E53D4[4] = {lbl_806DA628, lbl_806DA630, lbl_803BEAF0, lbl_803BEAFC};
const char *lbl_804E53E4[12] = {lbl_806DA640, lbl_806DA648, lbl_806DA650, lbl_806DA654, lbl_806DA658, lbl_803BEB10, lbl_803BEB1C, lbl_806DA660, lbl_806DA660, lbl_806DA668, lbl_806DA670, lbl_806DA678};
const char *lbl_804E5414[4] = {lbl_803BEB28, lbl_803BEB34, lbl_806DA608, lbl_803BEB40};
const char *lbl_804E5424[3] = {lbl_806DA67C, lbl_806DA628, lbl_806DA680};

}

static inline void *CourseTable801F() {
    return CupRoundTable_GetInstance();
}
void clEzTopForText::Update() {
    clEzTopForText *self = this;
    InputPlayer *input = InputMgr_GetPlayer(GetInputManager(), 0);
    unsigned char pressed = input->IsPressed(1);
    switch (self->state) {
    case 0:
        if (pressed == 1) {
            self->cup++;
            self->cup = WrapInRange(self->cup, 0, 16);
        }
        break;
    case 1:
        if (pressed == 1) {
            self->course++;
            self->course = WrapInRange(self->course, 0, 1);
        }
        break;
    case 2:
        if (pressed == 1) {
            self->round++;
            self->round = WrapInRange(self->round, 0, 1);
        }
        break;
    case 3:
        if (pressed == 1) {
            self->variant++;
            self->variant = WrapInRange(self->variant, 0, 3);
        }
        break;
    case 4:
        if (pressed == 1) {
            self->character++;
            self->character = WrapInRange(self->character, 0, 12);
        }
        break;
    case 5:
        if (pressed == 1) {
            self->kart++;
            self->kart = WrapInRange(self->kart, 0, 3);
        }
        break;
    case 6:
        if (pressed == 1) {
            self->mode++;
            self->mode = WrapInRange(self->mode, 0, 2);
        }
        break;
    case 7:
        if (pressed == 1) {
            self->itemCount++;
            self->itemCount = WrapInRange(self->itemCount, 0, 7);
        }
        break;
    case 8:
        if (pressed == 1) {
            if (self->gate == 0) self->gate = 1;
            else self->gate = 0;
        }
        break;
    case 9:
        if (pressed == 1) {
            if (InputMgr_GetPlayer(GetInputManager(), 0)->IsPressed(1) == 1) {
                self->roundIndex++;
                self->roundIndex = WrapInRange(self->roundIndex, 0, 7);
            }
            if (self->mode == 0) {
                self->course = CupRoundTable_GetCourse(CourseTable801F(), self->cup, self->roundIndex);
                self->variant = CupRoundTable_GetVariant(CourseTable801F(), self->cup, self->roundIndex);
                self->round = CupRoundTable_GetRound(CourseTable801F(), self->cup, self->roundIndex);
            }
        }
        break;
    case 10:
        if (pressed == 1) {
            self->cc++;
            self->cc = WrapInRange(self->cc, 0, 2);
        }
        break;
    case 11:
        if (pressed == 1) {
            self->jumpMode++;
            self->jumpMode = WrapInRange(self->jumpMode, JUMP_INPUT_ACCEL_AND_BRAKE, JUMP_INPUT_DOUBLE_ACCEL);
        }
        break;
    case 13: {
        bool backward;
        unsigned char held;
        unsigned char down;
        InputPlayer *player;
        player = InputMgr_GetPlayer(GetInputManager(), 0);
        down = player->IsPressed(1);
        held = player->IsHeld(1);
        backward = player->GetBrake() >= lbl_806DA688;
        if (down == 1) self->state2 = 0;
        if (held == 1) {
            if (self->state2 > 0) self->state2--;
            else {
                self->state2 = 10;
                do {
                    if (backward) {
                        self->items[0]--;
                        if (self->items[0] <= 1) self->items[0] = 276;
                    } else {
                        self->items[0]++;
                        if (self->items[0] >= 277) self->items[0] = 1;
                    }
                } while (ItemClass_GetFlagByte0(self->items[0]) == 0);
            }
        }
        break;
    }
    case 14: {
        bool backward;
        unsigned char held;
        unsigned char down;
        InputPlayer *player;
        player = InputMgr_GetPlayer(GetInputManager(), 0);
        down = player->IsPressed(1);
        held = player->IsHeld(1);
        backward = player->GetBrake() >= lbl_806DA688;
        if (down == 1) self->state2 = 0;
        if (held == 1) {
            if (self->state2 > 0) self->state2--;
            else {
                self->state2 = 10;
                do {
                    if (backward) {
                        self->items[1]--;
                        if (self->items[1] <= 1) self->items[1] = 276;
                    } else {
                        self->items[1]++;
                        if (self->items[1] >= 277) self->items[1] = 1;
                    }
                } while (ItemClass_GetFlagByte0(self->items[1]) == 0);
            }
        }
        break;
    }
    case 15: {
        bool backward;
        unsigned char held;
        unsigned char down;
        InputPlayer *player;
        player = InputMgr_GetPlayer(GetInputManager(), 0);
        down = player->IsPressed(1);
        held = player->IsHeld(1);
        backward = player->GetBrake() >= lbl_806DA688;
        if (down == 1) self->state2 = 0;
        if (held == 1) {
            if (self->state2 > 0) self->state2--;
            else {
                self->state2 = 10;
                do {
                    if (backward) {
                        self->items[2]--;
                        if (self->items[2] <= 1) self->items[2] = 276;
                    } else {
                        self->items[2]++;
                        if (self->items[2] >= 277) self->items[2] = 1;
                    }
                } while (ItemClass_GetFlagByte0(self->items[2]) == 0);
            }
        }
        break;
    }
    case 12:
        if (pressed == 1) {
            self->selection++;
            if (self->selection > 2) self->selection = 0;
        }
        break;
    }
    ItemSelectChildSprite_SetItem(self->widgets[0], self->items[0], 0);
    ItemSelectChildSprite_SetItem(self->widgets[1], self->items[1], 0);
    ItemSelectChildSprite_SetItem(self->widgets[2], self->items[2], 0);
    ItemSelectChildSprite_Update(self->widgets[0], 1);
    ItemSelectChildSprite_Update(self->widgets[1], 1);
    ItemSelectChildSprite_Update(self->widgets[2], 1);
    if (!input->IsHeld(1)) {
        if (input->IsPressed(0x40) == 1) self->state--;
        else if (input->IsPressed(0x80) == 1) self->state++;
        else if (input->IsPressed(0x800)) self->state++;
    }
    self->state = WrapInRange(self->state, 0, 15);
    if (input->IsPressed(0x400) == 1) self->done = 1;
}

void clEzTopForText::Draw() {
    clEzTopForText *self = this;
    OverlayText(2, 0, self->state, lbl_806DA68C);
    OverlayText(2, 3, 0, "stage       : %02d : %s", self->cup, DebugOverlay_GetCupLabel(self->cup));
    OverlayText(2, 3, 1, "stage type  : %02d : %s", self->course, DebugOverlay_GetLongRoundLabel(self->course));
    OverlayText(2, 3, 2, "direction   : %02d : %s", self->round, DebugOverlay_RaceConfig_data_806D0064[self->round]);
    OverlayText(2, 3, 3, "time zone   : %02d : %s", self->variant, DebugOverlay_GetDaytimeLabel(self->variant));
    OverlayText(2, 3, 4, "play chara  : %02d : %s", self->character, GetCharacterName(self->character));
    OverlayText(2, 3, 5, "kart type   : %02d : %s", self->kart, lbl_804E53D4[self->kart]);
    OverlayText(2, 3, 6, "game mode   : %02d : %s", self->mode, lbl_804E5414[self->mode]);
    OverlayText(2, 3, 7, "enemy max   : %02d : MAX %02d", self->itemCount, 7);
    OverlayText(2, 3, 8, "time count  : %02d : %s", self->gate, DebugOverlay_RaceConfig_data_806D006C[self->gate]);
    OverlayText(2, 3, 9, "round       : %02d : Round %02d", self->roundIndex, self->roundIndex + 1);
    OverlayText(2, 3, 10, "class       : %02d : %s", self->cc, lbl_804E53C8[self->cc]);
    OverlayText(2, 3, 11, "jump type   : %02d : %s\n", self->jumpMode, lbl_803BEB7C[self->jumpMode]);
    OverlayText(2, 3, 12, "EnemyLevel  : %02d : %s\n", self->selection, lbl_804E5424[self->selection]);
    OverlayText(2, 3, 13, "Item-0      :%03d : %s : %s", self->items[0],
                lbl_804E53E4[GetItemDataEntry_Bounded(self->items[0])->category],
                GetItemDataEntry_Bounded(self->items[0])->name);
    OverlayText(2, 3, 14, "Item-1      :%03d : %s : %s", self->items[1],
                lbl_804E53E4[GetItemDataEntry_Bounded(self->items[1])->category],
                GetItemDataEntry_Bounded(self->items[1])->name);
    OverlayText(2, 3, 15, "Item-2      :%03d : %s : %s", self->items[2],
                lbl_804E53E4[GetItemDataEntry_Bounded(self->items[2])->category],
                GetItemDataEntry_Bounded(self->items[2])->name);
    OverlayText(2, 3, 17, "[SELECT ITEM NAME]");
    OverlayText(2, 3, 18, "Item0 : %s", GetItemDataEntry_Bounded(self->items[0])->name);
    OverlayText(2, 3, 19, "Item1 : %s", GetItemDataEntry_Bounded(self->items[1])->name);
    OverlayText(2, 3, 20, "Item2 : %s", GetItemDataEntry_Bounded(self->items[2])->name);
    OverlayText(2, 3, 22, "ITEM SELECT TEST->");
    ItemSelectChildSprite_Draw(self->widgets[0]);
    if (self->modeFlag == 1) {
        ItemSelectChildSprite_Draw(self->widgets[1]);
        ItemSelectChildSprite_Draw(self->widgets[2]);
    }
}
