#include "game/SpriteAnimIds.h"
#include "game/TitleDisplay.h"
#include "game/TextRenderer_Draw.h"
#include "game/clFlow.h"
#include "game/types/teSingleton.h"
#include "game/types/clMenuInput.h"
#include "game/MenuInputReset.h"
#include "game/GameIds.h"
#include "game/sprite/Sprite.h"
#include "game/Rumble.h"
#include "game/PlayerData.h"
#include "game/types/SpriteAnimSample.h"
#include "game/types/operator_new.h"
#include "game/types/SpriteAnimHandle.h"
#include "game/types/ResCtrl.h"
#include "game/types/TextManager.h"
#include "game/types/SpritePairOwner.h"
#include "game/types/clFlowRoulette.h"
#include "game/UISeHelpers.h"
#include "game/clGame.h"
#include "game/SpriteHandle.h"
#include "game/SpriteGroupCreate.h"
#include "game/ItemTables.h"
#include "game/Rand.h"
#include "dolphin/os.h"
#include "game/SafeDelete.h"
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

/* Reel entries that stand for one of the character's own unlocked items
 * (its index in unlocked[]). */
enum RouletteOwnItem {
    ROULETTE_OWN_ITEM_0 = -4,
    ROULETTE_OWN_ITEM_1 = -2,
    ROULETTE_OWN_ITEM_2 = -3,
    ROULETTE_OWN_ITEM_3 = -5,
    ROULETTE_OWN_ITEM_4 = -6
};

struct WeightedEntry {
    int id; /* ItemId or RouletteOwnItem */
    int weight;
};

extern "C" {
/* Weighted item tables of the three reels. */
WeightedEntry g_itemReel0Weights[10] = {
    { ITEM_TERESA, 15 },
    { ITEM_HARISENBON, 14 },
    { ITEM_KAKUKAKU_TIYA, 0 },
    { ITEM_DEKATIBI_TIYA, 14 },
    { ITEM_ONBORO_HANDLE, 14 },
    { ITEM_TARAI, 14 },
    { ITEM_RAI_UN, 12 },
    { ITEM_YUKI_GUMO, 0 },
    { ITEM_AMA_GUMO, 12 },
    { ITEM_GOLD_TARAI, 5 },
};
WeightedEntry g_itemReel1Weights[16] = {
    { ITEM_ONCHI_SPEAKER, 9 },
    { ITEM_OJAMA_FRAME, 9 },
    { ITEM_KAMEN, 9 },
    { ITEM_USA_MIMI, 9 },
    { ITEM_GUNYA_GUMMI, 9 },
    { ITEM_RAKUGAKI_PEN, 9 },
    { ITEM_BANANA_HOU_2, 9 },
    { ITEM_MIDORI_KOURA, 9 },
    { ITEM_TATUMAKI, 8 },
    { ITEM_BLACK_KOURA, 8 },
    { ROULETTE_OWN_ITEM_0, 2 },
    { ROULETTE_OWN_ITEM_4, 2 },
    { ITEM_JIGEN_BAKUDAN_SMALL, 2 },
    { ITEM_HANDLE_KIN, 2 },
    { ITEM_MEMAI_KIN, 2 },
    { ITEM_JIGEN_BAKUDAN_BIG, 2 },
};
WeightedEntry g_itemReel2Weights[18] = {
    { ITEM_BANANA, 5 },
    { ITEM_GABYOU, 5 },
    { ITEM_KANNSYAKU_DAMA, 5 },
    { ITEM_NEBANEBA_OIL, 5 },
    { ITEM_ENRAKU, 9 },
    { ITEM_PIE, 9 },
    { ITEM_BIKURI_HAKO, 9 },
    { ITEM_NEZUMI_BAKUDAN, 9 },
    { ROULETTE_OWN_ITEM_2, 2 },
    { ITEM_DENGEKI_STICK, 8 },
    { ROULETTE_OWN_ITEM_1, 2 },
    { ITEM_TOUMEI_KINOKO, 5 },
    { ITEM_KYODAIKA_KINOKO, 5 },
    { ITEM_HEAVY_KINOKO, 5 },
    { ITEM_STAR, 2 },
    { ITEM_SUPER_STAR, 5 },
    { ITEM_KLAXON, 5 },
    { ITEM_PUMP, 5 },
};
WeightedEntry *g_itemSelectWeights[3] = {
    g_itemReel0Weights,
    g_itemReel1Weights,
    g_itemReel2Weights,
};
const int g_itemReelSizes[3] = {10, 16, 18};
/* Sprite-group descriptors (.sdata 0x806CFE08..0x806CFE1C). */
int sRouletteSlotLeftId = SPR_TAB_ITEMINFO_CARD;
int sRouletteSlotCenterId = SPR_TAB_ITEMINFO_CARD;
int sRouletteSlotRightId = SPR_TAB_ITEMINFO_CARD;
int sRouletteBottomId = SPR_ANI_GREEN_PLATE01_START;
int sRouletteResultId = SPR_ANI_ITEMRU_MSG01_LOOP;
}

/* A reel entry's item. */
static int resolve_item(int id, const int *unlocked) {
    switch (id) {
    case ROULETTE_OWN_ITEM_1:
        return unlocked[1];
    case ROULETTE_OWN_ITEM_2:
        return unlocked[2];
    case ROULETTE_OWN_ITEM_0:
        return unlocked[0];
    case ROULETTE_OWN_ITEM_3:
        return unlocked[3];
    case ROULETTE_OWN_ITEM_4:
        return unlocked[4];
    }
    return id;
}

/* One reel: `selected` is the item it will stop on, `last` the one shown;
 * while it spins, choose shows a random entry of its table other than the
 * last (uniformly, not by weight). */
struct RouletteReel {
    unsigned char active, pad1[3];
    int selected, last, counter;
    WeightedEntry *table;
    int count;
    int unlocked[5];
    RouletteReel(WeightedEntry *entries, int num, const int *source)
    {
        active = 0;
        counter = 0;
        table = entries;
        count = num;
        for (int i = 0; i < 5; ++i) unlocked[i] = source[i];
        choose();
    }
    ~RouletteReel() {}
    void Step();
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

inline void RouletteReel::StopRoll() {
    UI_PlayRouletteStopSE(0);
    active = 1;
    last = selected;
}

clFlowRoulette::clFlowRoulette() :
    timeLeft(-1.0f), child(new SpritePairOwner(SPR_ANI_PEDAL_A, -1, RES_JOU_CAPTION_SELECT, -1, 5)) {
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
        for (int k = 1; k < 4; k++) {
            textures[i][k]->advance = -1.0f;
        }
    }
    MenuInput_Enable();
    InitBGM();
    SetupBgSprites(1);
    TitleDisplay_GetOrCreate();
    TitleDisplay_GetOrCreate()->Start(RES_TITLE_ROULETTE);
    PreloadResource(RES_ITEMINFO_HOW_TO_GET);
    ticks = 0;
    stage = STAGE_SPIN;
    result = -1;
    intro = 0;
    countdown = 0;
    selected[0] = ITEM_TERESA;
    selected[1] = ITEM_MIDORI_KOURA;
    selected[2] = ITEM_BANANA;
    for (int i = 0; i < 5; ++i) {
        groups[i] = 0;
    }
    SpriteGroup_CreateOrInit(&groups[0], &sRouletteSlotLeftId, 0, 116.0f, 160.0f);
    SpriteGroup_CreateOrInit(&groups[1], &sRouletteSlotCenterId, 0, 320.0f, 160.0f);
    SpriteGroup_CreateOrInit(&groups[2], &sRouletteSlotRightId, 0, 524.0f, 160.0f);
    SpriteGroup_CreateOrInit(&groups[3], &sRouletteBottomId, 0, 320.0f, 360.0f);
    for (i = 0; i < 3; ++i) {
        groups[i]->SetAnimParamCached(RES_SYSFONT_DIGIT_0, RES_BLANK);
        groups[i]->SetAnimParamCached(RES_SYSFONT_DIGIT_0 + 2, RES_BLANK);
        groups[i]->SetAnimParamCached(RES_SYSFONT_DIGIT_0 + 4, RES_BLANK);
        for (int j = 0; j < 4; ++j) {
            textures[i][j]->color = 0xFFFFFF00;
            textures[i][j]->ApplyAlign();
        }
    }
    ResCtrl local;
    local.Clear();
    local.resId = RES_ITEMINFO_HOW_TO_GET;
    local.Show(320.0f, 360.0f);
    sprite[0] = local.CreateHandle(5);
    if ((character = g_characterId) < 0 || character >= CHARA_COUNT) {
        character = 0;
    }
    PlayerData *pd = &g_playerData;
    for (i = 0; i < 5; ++i) {
        unlocked[i] = pd->ResolveUnlockedIdByIndex(ItemUnlock_Get(character, i + 1));
    }
    child->SetFrontPos(346.0f, 454.0f);
    child->SetFrontHandlePos(400.0f, 450.0f);
    resource.Clear();
    resource.resId = RES_ITEMINFO_PANEL_RED;
    Rand_SetSeedDebug((unsigned char)OSGetTick());
    for (i = 0; i < 3; ++i) {
        reels[i] = new RouletteReel(g_itemSelectWeights[i], g_itemReelSizes[i], unlocked);
        /* Each table's weights add up to 100. An own item (id < 0) that
         * does not resolve to a real item passes its share on to the next
         * entry; the last entries are plain items, so a pick is always made
         * and the defaults above are never kept. */
        int sum = 0;
        int roll = Rand15() % 100 + 1;
        for (int j = 0; j < g_itemReelSizes[i]; ++j) {
            sum += g_itemSelectWeights[i][j].weight;
            if (roll <= sum) {
                selected[i] = g_itemSelectWeights[i][j].id;
                switch (selected[i]) {
                case ROULETTE_OWN_ITEM_1:
                    selected[i] = unlocked[1];
                    break;
                case ROULETTE_OWN_ITEM_2:
                    selected[i] = unlocked[2];
                    break;
                case ROULETTE_OWN_ITEM_0:
                    selected[i] = unlocked[0];
                    break;
                case ROULETTE_OWN_ITEM_3:
                    selected[i] = unlocked[3];
                    break;
                case ROULETTE_OWN_ITEM_4:
                    selected[i] = unlocked[4];
                    break;
                }
                if (selected[i] >= 0 && selected[i] < ITEM_COUNT) {
                    reels[i]->selected = selected[i];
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
            PreloadResource(Item_GetIconSprite(id));
            PreloadResource(Item_GetOverlayIcon(id) + RES_ITEM_OVERLAY_0);
            PreloadResource(Item_GetTier(id) + RES_ITEMINFO_PANEL_RED);
        }
    }
    PreloadResource(RES_ITEMINFO_HOW_TO_GET);
    InitRumbleController(1);
}

/* clFlowRoulette::~clFlowRoulette @ 0x801CC104 */
clFlowRoulette::~clFlowRoulette() {
    DestroyRumbleController();
    FlowTimer_Set(-1.0f);
    TitleDisplay_GetOrCreate()->Stop();
    TitleDisplay_Destroy();
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 4; ++j) {
            SAFE_DELETE(textures[i][j]);
        }
    }
    MenuInput_Disable();
    for (int k = 0; k < 3; k++) {
        g_roundItemChoices[k] = selected[k];
    }
    for (int i = 0; i < 5; ++i) {
        SAFE_DELETE(groups[i]);
    }
    for (int i = 0; i < SPRITE_COUNT; ++i) {
        SpriteHandle_Destroy(sprite[i]);
    }
    for (int i = 0; i < 3; ++i) {
        SAFE_DELETE(reels[i]);
    }
    SpriteHandle_ResetAll();
}

/* While the reel spins, every 6 frames shows another entry of its table,
 * never the same item twice running. The entries are drawn evenly: the
 * weights only decide the item the reel stops on (the constructor). */
void RouletteReel::Step() {
    if (--counter == 0 && active != 1) {
        int item;
        do {
            item = table[Rand15() % count].id;
            switch (item) {
            case ROULETTE_OWN_ITEM_1:
                item = unlocked[1];
                break;
            case ROULETTE_OWN_ITEM_2:
                item = unlocked[2];
                break;
            case ROULETTE_OWN_ITEM_0:
                item = unlocked[0];
                break;
            case ROULETTE_OWN_ITEM_3:
                item = unlocked[3];
                break;
            case ROULETTE_OWN_ITEM_4:
                item = unlocked[4];
                break;
            }
        } while (item == last);
        last = item;
        counter = 6;
    }
}

/* The intro: for 8 frames the three reels fade in (with the spin sound each
 * frame), then the frame sprite fades in by frame 15, and at 16 the lever
 * loops, the result slot appears and the 5 second timer starts. Every frame
 * the reels step and show their item's tile, overlay and tier panel. */
int clFlowRoulette::Update() {
    RumbleUpdate();
    ++ticks;
    if (intro <= 15) {
        if (++intro >= 9) {
            SpriteHandle_SetVisible(sprite[0], 1);
            SpriteHandle_SetCornerAlpha(sprite[0], 255.0f * (((float)intro - 9.0f) / 6.0f));
        } else {
            UI_PlayRouletteSpinSE();
            /* original slip, probably: intro / 8 is integer division (asm:
             * srawi 3), so the reels sit at 160 and jump to 205 on frame 8
             * instead of sliding down with the fade */
            float y = 160.0f + 45.0f * (float)(intro / 8);
            for (int i = 0; i < 3; i++) {
                groups[i]->sprite->y = y;
            }
            float alpha = (float)intro / 8.0f;
            for (int i = 0; i < 3; i++) {
                groups[i]->sprite->alpha = alpha;
            }
        }
        if (intro == 16) {
            groups[3]->Reload(SPR_ANI_GREEN_PLATE01_LOOP);
            groups[3]->sprite->SetLoop(1);
            if (stage == STAGE_SPIN) {
                SpriteGroup_CreateOrInit(&groups[4], &sRouletteResultId, 1, 320.0f, 210.0f);
                groups[4]->sprite->layer = 6;
            }
            SpriteHandle_SetCornerAlpha(sprite[0], 255);
            timeLeft = 5.0f;
            SetRumbleOutput(0, 1);
        }
    }
    for (int i = 0; i < 3; ++i) {
        reels[i]->Step();
        int item = reels[i]->last;
        groups[i]->SetKey(RES_ITEM_TILE_MIDORI_KOURA, Item_GetIconSprite(item));
        int value = Item_GetOverlayIcon(item);
        groups[i]->SetKey(RES_ITEM_OVERLAY_0, value < 0 ? -1 : value + RES_ITEM_OVERLAY_0);
        value = Item_GetTier(item);
        groups[i]->SetKey(RES_ITEMINFO_PANEL_GREEN, value < 0 ? -1 : value + RES_ITEMINFO_PANEL_RED);
    }
    for (int i = 0; i < 5; ++i) {
        if (groups[i]) {
            groups[i]->sprite->AdvanceAnim(0.0165f);
        }
    }
    SpriteHandle_RecomputeCull(sprite[0]);
    child->Tick();
    if (stage <= STAGE_PRESSED) {
        timeLeft -= 1.0f / 60.0f;
        if (timeLeft < 0.0f) {
            timeLeft = -1.0f;
        }
    } else {
        timeLeft = -1.0f;
    }
    FlowTimer_Set(timeLeft);
    FlowTimer_UpdateDigits();
    TitleDisplay_GetOrCreate()->Update();
    return Decide();
}

/* Local declaration order drives register allocation. */
void clFlowRoulette::Draw() {

    for (int k = 0; k < 5; k++) {
        if (groups[k]) {
            groups[k]->sprite->Draw();
        }
    }
    TextRenderer *ctx = TextRenderer::GetInstance();
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 4; j++) {
            ctx->Draw(textures[i][j], 5);
        }
    }
    child->Draw();
    TitleDisplay_GetOrCreate()->Draw();
}

/* Fades the texts of a row out over the 10 frames that end at start. */
inline void clFlowRoulette::FadeOutRow(int row, int start) {
    unsigned char alpha = (int)(255.0f * (1.0f - (float)(countdown - start) / 10.0f));
    textures[row][0]->color = 0xE0202000 | alpha;
    for (int i = 1; i < 4; i++) {
        textures[row][i]->color = 0xFFFFFF00 | alpha;
    }
}

/* A row's texts at full colour. */
inline void clFlowRoulette::ShowRow(int row) {
    textures[row][0]->color = 0xE02020FF;
    for (int i = 1; i < 4; i++) {
        textures[row][i]->color = 0xFFFFFFFF;
    }
}

inline void clFlowRoulette::StopSlot(int slot) {
    reels[slot]->StopRoll();
    CommitSlotAnim(slot, selected[slot]);
}

/* Stops the reels one by one (button or timeout), fades the labels in, and
 * returns the next scene id (-1 = stay). */
int clFlowRoulette::Decide() {
    if (result != -1) {
        return result;
    }
    if (intro <= 15) {
        return -1;
    }
    clMenuInput *input = teSingleton<clMenuInput>::GetInstance();
    unsigned char automatic = 0;
    if (timeLeft <= 0.0f && stage < STAGE_STOP1) {
        automatic = 1;
    }
    if (input->command == MENUCMD_DECIDE || automatic) {
        SetRumbleMode(0, RUMBLE_FLASH, 1);
        ++stage;
        if (stage == STAGE_PRESSED) {
            if (groups[4]) {
                groups[4]->Reload(SPR_ANI_ITEMRU_MSG01_END);
                groups[4]->sprite->layer = 6;
                groups[4]->sprite->SetLoop(0);
            }
            stage = STAGE_STOP1;
        }
        if (stage == STAGE_STOP1) {
            UI_StopRouletteSpinSE();
            StopSlot(0);
            countdown = 180;
        }
        if (stage == STAGE_HURRY2 && countdown > 151) {
            countdown = 151;
        }
        if (stage == STAGE_HURRY3 && countdown > 121) {
            countdown = 121;
        }
    }
    if (countdown != 0) {
        if (150.0f == (float)--countdown) {
            StopSlot(1);
            ShowRow(0);
        } else if (120.0f == (float)countdown) {
            StopSlot(2);
            ShowRow(1);
            groups[3]->Reload(SPR_ANI_GREEN_PLATE01_END);
            SpriteHandle_SetCornerAlpha(sprite[0], 0);
        } else if (countdown == 0) {
            SetRumbleOutput(0, 0);
            if (g_gameMode == GAMEMODE_GP) {
                result = FLOW_GP_PLEASE;
            } else {
                result = FLOW_BT_PLEASE;
            }
        }
        if (countdown <= 170 && countdown >= 160) {
            FadeOutRow(0, 160);
        } else if (countdown <= 140 && countdown >= 130) {
            FadeOutRow(1, 130);
        } else if (countdown <= 110 && countdown >= 100) {
            FadeOutRow(2, 100);
        }
    }
    return result;
}

/* Rebuilds the slot's sprite animation keys from the item descriptor,
 * recolours the slot's four labels, and pins each label to its layout anchor
 * (evaluated at the anim's end time, then the anim time is restored). */
void clFlowRoulette::CommitSlotAnim(int slot, int item) {
    SpriteAnimSample pos;

    groups[slot]->Reload(SPR_ANI_ITEMINFO_CARD_OK);
    groups[slot]->sprite->Preload();
    groups[slot]->SetKey(RES_ITEM_TILE_MIDORI_KOURA, Item_GetIconSprite(item));
    int n = Item_GetOverlayIcon(item);
    n = n < 0 ? -1 : n + RES_ITEM_OVERLAY_0;
    groups[slot]->SetKey(RES_ITEM_OVERLAY_0, n);
    n = Item_GetTier(item);
    n = n < 0 ? -1 : n + RES_ITEMINFO_PANEL_RED;
    groups[slot]->SetKey(RES_ITEMINFO_PANEL_GREEN, n);

    for (int i = 0; i < 4; i++) {
        textures[slot][i]->color = 0xFFFFFF00;
    }
    textures[slot][0]->color = 0xE0202000;

    float savedTime = groups[slot]->sprite->GetTime();
    Sprite *sprite = groups[slot]->sprite;
    sprite->SetAnimTime(sprite->GetLength());

    groups[slot]->sprite->Sample(RES_BLANK, &pos);
    textures[slot][0]->SetPos(pos.x, pos.y);
    groups[slot]->sprite->Sample(RES_SYSFONT_DIGIT_0, &pos);
    textures[slot][1]->SetPos(pos.x, pos.y);
    groups[slot]->sprite->Sample(RES_SYSFONT_DIGIT_0 + 2, &pos);
    textures[slot][2]->SetPos(pos.x, pos.y);
    groups[slot]->sprite->Sample(RES_SYSFONT_DIGIT_0 + 4, &pos);
    textures[slot][3]->SetPos(pos.x, pos.y);

    groups[slot]->sprite->SetAnimTime(savedTime);
    groups[slot]->SetAnimParamCached(RES_SYSFONT_DIGIT_0, RES_BLANK);
    groups[slot]->SetAnimParamCached(RES_SYSFONT_DIGIT_0 + 2, RES_BLANK);
    groups[slot]->SetAnimParamCached(RES_SYSFONT_DIGIT_0 + 4, RES_BLANK);
}
