/* clFlowRoulette: the item roulette flow scene (a clFlowProcess). Three slot
   reels spin through weighted item tables; the player (or the timer) stops
   them one after another and the picks are kept for the race.

   One original TU, 0x801CB620..0x801CCAAC. Its .data starts with the three
   weighted tables and their pointer array, then the base list and vtable;
   .rodata holds the table sizes and then the RTTI names; .sdata the sprite
   group descriptors and then the two RTTI records. Built with GC/2.6
   -RTTI on -rostr -inline deferred,auto, so the compiler emits the vtable,
   base list and RTTI, and generates the functions last to first: they are
   defined below in reverse address order. The weak destructor of
   std::auto_ptr<SpritePairOwner> is emitted right after the constructor, which
   needs it for its exception cleanup. */
#include "game/ItemDisplay.h"
#include "game/TextRenderer_Draw.h"
#include "game/clFlow.h"
#include "game/types/teSingleton.h"
#include "game/types/clMenuInput.h"
#include "game/MenuInputReset.h"
#include "game/GameIds.h"
#include "game/sprite/Sprite.h"
#include "game/Rumble.h"
#include "game/types/size_t.h"
#include "game/types/PlayerData.h"
#include "game/types/clFlowProcess.h"
#include "game/types/clMenuInput.h"
#include "game/types/SpriteAnimSample.h"

#include "game/types/operator_new.h"

#include "game/SpriteAnimHandle_private.h"
#include "game/types/ResCtrl.h"
#include "game/types/TextManager.h"
#include "game/types/SpritePairOwner.h"
#include "game/types/clFlowRoulette.h"
struct WeightedEntry { int id, weight; };

#include "game/UISeHelpers.h"
extern "C" {
#include "game/clGame.h"
#include "game/types/clMenuInput.h"

#include "game/SpriteHandle.h"
#include "game/SpriteGroupCreate.h"

#include "game/ItemTables.h"
#include "game/PlayerData.h"
/* SpritePairOwner.h cannot be included here (the unit no longer builds
 * with it), so its tick is declared locally */
/* An SDK or C library function that no game header declares. */
unsigned int OSGetTick();
#include "game/Rand.h"

/* Weighted item tables of the three reels (id < 0: the character's own
   unlocked items, resolved through unlocked[]). */
WeightedEntry g_itemReel0Weights[10] = {
    {43, 15}, {45, 14}, {93, 0}, {92, 14}, {91, 14},
    {57, 14}, {113, 12}, {114, 0}, {115, 12}, {58, 5},
};
WeightedEntry g_itemReel1Weights[16] = {
    {60, 9}, {148, 9}, {147, 9}, {149, 9}, {152, 9}, {85, 9}, {108, 9}, {61, 9},
    {78, 8}, {62, 8}, {-4, 2}, {-6, 2}, {46, 2}, {48, 2}, {49, 2}, {47, 2},
};
WeightedEntry g_itemReel2Weights[18] = {
    {50, 5}, {70, 5}, {105, 5}, {74, 5}, {64, 9}, {80, 9}, {151, 9}, {150, 9},
    {-3, 2}, {8, 8}, {-2, 2}, {28, 5}, {25, 5}, {29, 5}, {36, 2}, {153, 5},
    {44, 5}, {157, 5},
};
WeightedEntry *g_itemSelectWeights[3] = {
    g_itemReel0Weights,
    g_itemReel1Weights,
    g_itemReel2Weights,
};
const int g_itemReelSizes[3] = {10, 16, 18};
/* Sprite-group descriptors (.sdata 0x806CFE08..0x806CFE1C). */
int sRouletteSlotLeftId = 415;
int sRouletteSlotCenterId = 415;
int sRouletteSlotRightId = 415;
int sRouletteBottomId = 71;
int sRouletteResultId = 85;
}

/* A reel entry's item: ids -2 to -6 stand for the character's own items
 * (unlocked[1], [2], [0], [3], [4]). */
static inline int resolve_item(int id, const int *unlocked) {
    switch (id) {
    case -2:
        return unlocked[1];
    case -3:
        return unlocked[2];
    case -4:
        return unlocked[0];
    case -5:
        return unlocked[3];
    case -6:
        return unlocked[4];
    }
    return id;
}
/* One reel: `selected` is the item it will stop on, `last` the one shown. */
struct RandomState {
    unsigned char active, pad1[3];
    int selected, last, counter;
    WeightedEntry *table;
    int count;
    int unlocked[5];
    RandomState(WeightedEntry *entries, int num, const int *source)
    {
        active = 0;
        counter = 0;
        table = entries;
        count = num;
        for (int i = 0; i < 5; ++i) unlocked[i] = source[i];
        choose();
    }
    ~RandomState() {}
    void choose()
    {
        if (active != 1) {
            int id;
            do {
                id = resolve_item(table[Rand15() % count].id, unlocked);
            } while (id == last);
            last = id;
            counter = 6;
        }
    }
    void StopRoll();
};

inline void RandomState::StopRoll() {
    UI_PlayRouletteStopSE(0);
    active = 1;
    last = selected;
}

/* clFlowRoulette::clFlowRoulette @ 0x801CC2EC */
clFlowRoulette::clFlowRoulette() :
    timeLeft(-1.0f), child(new SpritePairOwner(0x74, -1, RES_JOU_CAPTION_SELECT, -1, 5)) {
    int i, j, character;
    SetSyncTarget(FLOW_ROULETTE);
    for (i = 0; i < 3; ++i) {
        for (j = 0; j < 4; ++j) {
            textures[i][j] = 0;
        }
    }
    for (i = 0; i < 3; ++i) {
        for (int j = 0; j < 4; ++j) {
            textures[i][j] = new TextManager;
            textures[i][j]->SetTexture("test");
        }
        textures[i][1]->advance = -1.0f;
        textures[i][2]->advance = -1.0f;
        textures[i][3]->advance = -1.0f;
    }
    if (teSingleton<clMenuInput>::GetInstance()) {
        teSingleton<clMenuInput>::GetInstance()->SetEnabled(1);
    }
    InitBGM();
    SetupBgSprites(1);
    ItemDisplay_GetOrCreate();
    ItemDisplay_GetOrCreate()->Start(0x1AE7);
    PreloadResource(0x17AB);
    ticks = 0;
    stage = STAGE_SPIN;
    result = -1;
    intro = 0;
    countdown = 0;
    selected[0] = 0x2B;
    selected[1] = 0x3D;
    selected[2] = 0x32;
    for (int i = 0; i < 5; ++i) {
        groups[i] = 0;
    }
    SpriteGroup_CreateOrInit(&groups[0], &sRouletteSlotLeftId, 0, 116.0f, 160.0f);
    SpriteGroup_CreateOrInit(&groups[1], &sRouletteSlotCenterId, 0, 320.0f, 160.0f);
    SpriteGroup_CreateOrInit(&groups[2], &sRouletteSlotRightId, 0, 524.0f, 160.0f);
    SpriteGroup_CreateOrInit(&groups[3], &sRouletteBottomId, 0, 320.0f, 360.0f);
    for (i = 0; i < 3; ++i) {
        groups[i]->SetAnimParamCached(0x1ECF, RES_BLANK);
        groups[i]->SetAnimParamCached(0x1ED1, RES_BLANK);
        groups[i]->SetAnimParamCached(0x1ED3, RES_BLANK);
        for (int j = 0; j < 4; ++j) {
            textures[i][j]->color = 0xFFFFFF00;
            textures[i][j]->ApplyAlign();
        }
    }
    ResCtrl local;
    local.Clear();
    local.resId = 0x17AB;
    local.Show(320.0f, 360.0f, 1.0f);
    sprite[0] = local.CreateHandle(5);
    if ((character = g_characterId) < 0 || character >= CHARA_COUNT) {
        character = 0;
    }
    {
        PlayerData *pd = &g_playerData;
        for (i = 0; i < 5; ++i) {
            unlocked[i] = PlayerData_ResolveUnlockedIdByIndex(pd, ItemUnlock_Get(character, i + 1));
        }
    }
    child->SetFrontPos(346.0f, 454.0f);
    child->SetFrontHandlePos(400.0f, 450.0f);
    resource.Clear();
    resource.resId = 0x17A3;
    Rand_SetSeedDebug((unsigned char)OSGetTick());
    for (i = 0; i < 3; ++i) {
        random[i] = new RandomState(g_itemSelectWeights[i], g_itemReelSizes[i], unlocked);
        int sum = 0;
        int roll = Rand15() % 100 + 1;
        for (int j = 0; j < g_itemReelSizes[i]; ++j) {
            sum += g_itemSelectWeights[i][j].weight;
            if (roll <= sum) {
                selected[i] = g_itemSelectWeights[i][j].id;
                switch (selected[i]) {
                case -2:
                    selected[i] = unlocked[1];
                    break;
                case -3:
                    selected[i] = unlocked[2];
                    break;
                case -4:
                    selected[i] = unlocked[0];
                    break;
                case -5:
                    selected[i] = unlocked[3];
                    break;
                case -6:
                    selected[i] = unlocked[4];
                    break;
                }
                if (selected[i] >= 0 && selected[i] < 0x115) {
                    random[i]->selected = selected[i];
                    break;
                }
            }
        }
    }
    for (i = 0; i < 3; ++i) {
        textures[i][0]->SetTexture(Item_GetLocalizedName(selected[i]));
        textures[i][1]->SetTexture(Item_GetShortDescription(selected[i], 0));
        textures[i][2]->SetTexture(Item_GetShortDescription(selected[i], 1));
        textures[i][3]->SetTexture(Item_GetShortDescription(selected[i], 2));
        for (int j = 0; j < 4; ++j) {
            TexMgr_Apply(textures[i][j]);
        }
    }
    for (i = 0; i < 3; ++i) {
        for (j = 0; j < g_itemReelSizes[i]; ++j) {
            int id = g_itemSelectWeights[i][j].id;
            PreloadResource(Item_GetIconSprite(id, 0));
            PreloadResource(Item_GetOverlayIcon(id) + 0x1E1D);
            PreloadResource(Item_GetTier(id) + 0x17A3);
        }
    }
    PreloadResource(0x17AB);
    InitRumbleController(1);
}

/* clFlowRoulette::~clFlowRoulette @ 0x801CC104 */
clFlowRoulette::~clFlowRoulette() {
    DestroyRumbleController();
    FlowTimer_Set(-1.0f);
    ItemDisplay_GetOrCreate()->Stop();
    ItemDisplay_Destroy();
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 4; ++j) {
            if (textures[i][j]) {
                delete textures[i][j];
                textures[i][j] = 0;
            }
        }
    }
    MenuInput_Disable();
    g_roundItemChoices[0] = selected[0];
    g_roundItemChoices[1] = selected[1];
    g_roundItemChoices[2] = selected[2];
    for (int i = 0; i < 5; ++i) {
        if (groups[i]) {
            delete groups[i];
            groups[i] = 0;
        }
    }
    for (int i = 0; i < SPRITE_COUNT; ++i) {
        SpriteHandle_Destroy(sprite[i]);
    }
    for (int i = 0; i < 3; ++i) {
        if (random[i]) {
            delete random[i];
            random[i] = 0;
        }
    }
    SpriteHandle_ResetAll();
}

/* While the reel spins, every 6 frames shows another weighted random item,
 * never the same one twice running. */
static inline void RandomState_Step(RandomState *roll) {
    int item;
    if (--roll->counter == 0 && roll->active != 1) {
        do {
            item = roll->table[Rand15() % roll->count].id;
            switch (item) {
            case -2:
                item = roll->unlocked[1];
                break;
            case -3:
                item = roll->unlocked[2];
                break;
            case -4:
                item = roll->unlocked[0];
                break;
            case -5:
                item = roll->unlocked[3];
                break;
            case -6:
                item = roll->unlocked[4];
                break;
            }
        } while (item == roll->last);
        roll->last = item;
        roll->counter = 6;
    }
}

/* clFlowRoulette::Update @ 0x801CBD58 */
int clFlowRoulette::Update() {
    int i;
    RumbleUpdate();
    ++this->ticks;
    if (this->intro <= 15) {
        if (++this->intro >= 9) {
            SpriteHandle_SetActiveFlag(this->sprite[0], 1);
            SpriteHandle_SetCornerAlpha(this->sprite[0], 255.0f * (((float)this->intro - 9.0f) / 6.0f));
        } else {
            float alpha, y;
            UI_PlayRouletteSpinSE();
            y = 160.0f + 45.0f * (float)(this->intro / 8);
            this->groups[0]->sprite->y = y;
            this->groups[1]->sprite->y = y;
            this->groups[2]->sprite->y = y;
            alpha = (float)this->intro / 8.0f;
            this->groups[0]->sprite->alpha = alpha;
            this->groups[1]->sprite->alpha = alpha;
            this->groups[2]->sprite->alpha = alpha;
        }
        if (this->intro == 16) {
            this->groups[3]->Reload(70);
            this->groups[3]->sprite->SetLoop(1);
            if (this->stage == STAGE_SPIN) {
                SpriteGroup_CreateOrInit(&this->groups[4], &sRouletteResultId, 1, 320.0f, 210.0f);
                this->groups[4]->sprite->layer = 6;
            }
            SpriteHandle_SetCornerAlpha(this->sprite[0], 255);
            this->timeLeft = 5.0f;
            SetRumbleOutput(0, 1);
        }
    }
    for (i = 0; i < 3; ++i) {
        RandomState_Step(this->random[i]);
        int item, value;
        item = this->random[i]->last;
        this->groups[i]->SetKey(RES_ITEM_TILE_MIDORI_KOURA, Item_GetIconSprite(item, 0));
        value = Item_GetOverlayIcon(item);
        this->groups[i]->SetKey(0x1e1d, value < 0 ? -1 : value + 0x1e1d);
        value = Item_GetTier(item);
        this->groups[i]->SetKey(0x17a4, value < 0 ? -1 : value + 0x17a3);
    }
    for (i = 0; i < 5; ++i) {
        if (this->groups[i]) {
            this->groups[i]->sprite->AdvanceAnim(0.0165f);
        }
    }
    SpriteHandle_RecomputeCull(this->sprite[0]);
    this->child->Tick();
    if (this->stage <= STAGE_PRESSED) {
        this->timeLeft -= 0.016666668f;
        if (this->timeLeft < 0.0f) {
            this->timeLeft = -1.0f;
        }
    } else {
        this->timeLeft = -1.0f;
    }
    FlowTimer_Set(this->timeLeft);
    FlowTimer_UpdateDigits();
    ItemDisplay_GetOrCreate()->Update();
    return this->Decide();
}

/* clFlowRoulette::Draw @ 0x801CBCAC. Local declaration order drives
   register allocation. */
void clFlowRoulette::Draw() {
    int k;
    void *ctx;
    int i;
    int j;

    for (k = 0; k < 5; k++) {
        if (this->groups[k]) {
            this->groups[k]->sprite->Draw();
        }
    }
    ctx = TextRenderer_GetInstance();
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 4; j++) {
            TextRenderer_Draw(ctx, this->textures[i][j], 5);
        }
    }
    this->child->Draw();
    ItemDisplay_GetOrCreate()->Draw();
}

/* clFlowRoulette::Decide @ 0x801CB818: stop the reels one by one (button or
   timeout), fade the labels in, and return the next scene id (-1 = stay). */
int clFlowRoulette::Decide() {
    if (this->result != -1) {
        return this->result;
    }
    if (this->intro <= 15) {
        return -1;
    }
    clMenuInput *input = teSingleton<clMenuInput>::GetInstance();
    unsigned char automatic = 0;
    if (this->timeLeft <= 0.0f && this->stage < STAGE_STOP1) {
        automatic = 1;
    }
    if (input->held == 1 || automatic) {
        SetRumbleMode(0, RUMBLE_FLASH, 1);
        ++this->stage;
        if (this->stage == STAGE_PRESSED) {
            if (this->groups[4]) {
                this->groups[4]->Reload(0x54);
                this->groups[4]->sprite->layer = 6;
                this->groups[4]->sprite->SetLoop(0);
            }
            this->stage = STAGE_STOP1;
        }
        if (this->stage == STAGE_STOP1) {
            UI_StopRouletteSpinSE();
            this->random[0]->StopRoll();
            this->CommitSlotAnim(0, this->selected[0]);
            this->countdown = 180;
        }
        if (this->stage == STAGE_HURRY2 && this->countdown > 151) {
            this->countdown = 151;
        }
        if (this->stage == STAGE_HURRY3 && this->countdown > 121) {
            this->countdown = 121;
        }
    }
    if (this->countdown != 0) {
        if (150.0f == (float)--this->countdown) {
            this->random[1]->StopRoll();
            this->CommitSlotAnim(1, this->selected[1]);
            this->textures[0][0]->color = 0xE02020FF;
            this->textures[0][1]->color = 0xFFFFFFFF;
            this->textures[0][2]->color = 0xFFFFFFFF;
            this->textures[0][3]->color = 0xFFFFFFFF;
        } else if (120.0f == (float)this->countdown) {
            this->random[2]->StopRoll();
            this->CommitSlotAnim(2, this->selected[2]);
            this->textures[1][0]->color = 0xE02020FF;
            this->textures[1][1]->color = 0xFFFFFFFF;
            this->textures[1][2]->color = 0xFFFFFFFF;
            this->textures[1][3]->color = 0xFFFFFFFF;
            this->groups[3]->Reload(0x45);
            SpriteHandle_SetCornerAlpha(this->sprite[0], 0);
        } else if (this->countdown == 0) {
            SetRumbleOutput(0, 0);
            if (g_gameMode == GAMEMODE_GP) {
                this->result = FLOW_GP_PLEASE;
            } else {
                this->result = FLOW_BT_PLEASE;
            }
        }
        if (this->countdown <= 170 && this->countdown >= 160) {
            unsigned char alpha = (int)(255.0f * (1.0f - (float)(this->countdown - 160) / 10.0f));
            this->textures[0][0]->color = 0xE0202000 | alpha;
            this->textures[0][1]->color = 0xFFFFFF00 | alpha;
            this->textures[0][2]->color = 0xFFFFFF00 | alpha;
            this->textures[0][3]->color = 0xFFFFFF00 | alpha;
        } else if (this->countdown <= 140 && this->countdown >= 130) {
            unsigned char alpha = (int)(255.0f * (1.0f - (float)(this->countdown - 130) / 10.0f));
            this->textures[1][0]->color = 0xE0202000 | alpha;
            this->textures[1][1]->color = 0xFFFFFF00 | alpha;
            this->textures[1][2]->color = 0xFFFFFF00 | alpha;
            this->textures[1][3]->color = 0xFFFFFF00 | alpha;
        } else if (this->countdown <= 110 && this->countdown >= 100) {
            unsigned char alpha = (int)(255.0f * (1.0f - (float)(this->countdown - 100) / 10.0f));
            this->textures[2][0]->color = 0xE0202000 | alpha;
            this->textures[2][1]->color = 0xFFFFFF00 | alpha;
            this->textures[2][2]->color = 0xFFFFFF00 | alpha;
            this->textures[2][3]->color = 0xFFFFFF00 | alpha;
        }
    }
    return this->result;
}

/* clFlowRoulette::CommitSlotAnim @ 0x801CB620: rebuild the slot's sprite
   animation keys from the item descriptor, recolour the slot's four labels,
   and pin each label to its layout anchor (evaluated at the anim's end time,
   then the anim time is restored). */
void clFlowRoulette::CommitSlotAnim(int slot, int item) {
    Sprite *sprite;
    float savedTime;
    SpriteAnimSample pos;
    int n;
    int i;

    this->groups[slot]->Reload(0x53);
    this->groups[slot]->sprite->Preload();
    this->groups[slot]->SetKey(RES_ITEM_TILE_MIDORI_KOURA, Item_GetIconSprite(item, 0));
    n = Item_GetOverlayIcon(item);
    n = n < 0 ? -1 : n + 0x1E1D;
    this->groups[slot]->SetKey(0x1E1D, n);
    n = Item_GetTier(item);
    n = n < 0 ? -1 : n + 0x17A3;
    this->groups[slot]->SetKey(0x17A4, n);

    for (i = 0; i < 4; i++) {
        this->textures[slot][i]->color = 0xFFFFFF00;
    }
    this->textures[slot][0]->color = 0xE0202000;

    savedTime = this->groups[slot]->sprite->GetTime();
    sprite = this->groups[slot]->sprite;
    sprite->SetAnimTime(sprite->GetLength());

    this->groups[slot]->sprite->Sample(RES_BLANK, &pos);
    this->textures[slot][0]->SetPos(pos.x, pos.y);
    this->groups[slot]->sprite->Sample(0x1ECF, &pos);
    this->textures[slot][1]->SetPos(pos.x, pos.y);
    this->groups[slot]->sprite->Sample(0x1ED1, &pos);
    this->textures[slot][2]->SetPos(pos.x, pos.y);
    this->groups[slot]->sprite->Sample(0x1ED3, &pos);
    this->textures[slot][3]->SetPos(pos.x, pos.y);

    this->groups[slot]->sprite->SetAnimTime(savedTime);
    this->groups[slot]->SetAnimParamCached(0x1ECF, RES_BLANK);
    this->groups[slot]->SetAnimParamCached(0x1ED1, RES_BLANK);
    this->groups[slot]->SetAnimParamCached(0x1ED3, RES_BLANK);
}
