#include "game/SpriteAnimIds.h"
#include "game/clFlowItem.h"
#include "game/clGame.h"
#include "game/DegToRad.h"
#include "game/types/SpriteAnimSample.h"
#include "game/types/clTimerDisp.h"
#include "game/GameIds.h"
#include "game/TextRenderer_Draw.h"
#include "game/ItemDisplay.h"
#include "game/sprite/Sprite.h"
#include "game/Rumble.h"
#include "game/ItemSelectState.h"
#include "game/SpriteAnimTraversal.h"
#include "game/types/operator_new.h"
#include "game/types/SpriteAnimHandle.h"
#include "game/types/RefillChoice.h"
#include "game/types/ResCtrl.h"
#include "game/PlayerData.h"
#include "game/types/clMenuInput.h"
#include "game/ItemTables.h"
#include "game/ItemUnlockGrid.h"
#include "game/SpriteGroupCreate.h"
#include "game/SpriteHandle.h"
#include "game/BootDispatcher.h"
#include "game/UISeHelpers.h"
#include "game/clFlow.h"
#include "game/types/teSingleton.h"
#include "game/singleton/TimerDisp.h"
#include "game/MenuInputReset.h"
#include "game/SafeDelete.h"
#include "game/FloatStep.h"
#include <dolphin/gx/GXEnum.h>
/* clFlowItem: the item-award flow scene (a clFlowProcess) and the item-select
   screen it owns: item grid choice cursor, three-item selection and the result
   presentation. One original TU, 0x802379F8..0x8023B1A8: the clFlowItem
   methods first, then ItemSelectState and ItemGridState. The RTTI names
   "clFlowItem"/"clFlowProcess" sit in this TU's .rodata pool between the
   tables and the two message strings, and its .sdata holds the sprite-group
   descriptors of both halves followed by the two RTTI records, so the halves
   were one file. Built with -RTTI on -rostr -inline deferred,auto: the
   compiler emits the vtable, base list and RTTI, and generates the functions
   last to first, so they are defined below in reverse address order.

   Every table and string below is in the .rodata pool (0x803DC0C0..
   0x803DC318), reached off one section anchor. Split apart, the anchor
   offsets turn into separate lis/addi pairs, and a pointer past the end of a
   sized array gets a worst-case alias (optimizer/Alias.c make_alias), so
   Update__15ItemSelectStateFv and the ItemSelectState ctor only match with the data owned
   here. */

/* The question before the item table: choose new items (selected 0) or use
 * the last ones again (1), which are shown on three cards. */
struct ItemGridState {
    /* groups[]: the plate, the two choices, the last items' cards, the cursor. */
    enum Group { GRID_PLATE, GRID_NEW, GRID_LAST, GRID_CARD, GRID_CURSOR = GRID_CARD + 3, GRID_GROUPS };
    SpriteAnimHandle *groups[GRID_GROUPS];
    int handle;
    TextManager *texts[3][4];
    /* phase: OPEN fades the grid in, CHOOSE moves the cursor, CLOSE plays
     * the decision and ends in DONE (with done set). */
    enum Phase { PHASE_DONE = -1, PHASE_IDLE, PHASE_OPEN, PHASE_CHOOSE, PHASE_CLOSE };
    int selected, timer, phase;
    unsigned char done, automatic, pad5e[2];
    int itemIndices[3];
    int resources[3];
    ItemGridState();
    ~ItemGridState();
    void Update();
    void TickOpen();
    void FadeCards(float &alpha);
    void InitSprites();
    void InitializeItem(PlayerData *player, int *ids, int i);
    void PresentationParams();
    void SetTextAlpha(int alpha);
    void DrawGrid();
};

// Shared item-selection palette and default item IDs.
const int kItemSelectPalette[15][3] = { /* RGB triples */
    {0, 0, 0},
    {96, 255, 0},
    {200, 64, 0},
    {0, 96, 255},
    {0, 96, 255},
    {0, 96, 255},
    {0, 96, 255},
    {0, 96, 255},
    {0, 96, 255},
    {0, 96, 255},
    {0, 96, 255},
    {0, 96, 255},
    {0, 96, 255},
    {0, 96, 255},
    {0, 96, 255},
};
const int g_itemGridFallbackIds[3] = {6, 1, 0};
extern const int g_itemGridIds[6][10] = {
    {6, 2, 1, 0, 11, 8, 10, 9, 13, 12},
    {7, 3, 4, 5, 22, 23, 44, 27, 43, 59},
    {42, 15, 30, 14, 41, 45, 19, 25, 29, 20},
    {38, 40, 39, 58, 28, 32, 21, 36, 26, 17},
    {24, 31, 35, 34, 33, 18, 37, 16, 47, 51},
    {46, 54, 48, 50, 53, 57, 55, 56, 49, 52},
};
static const float choiceX[11] = {102.0f, 144.0f, 185.0f, 227.0f, 269.0f, 310.0f, 352.0f, 394.0f, 435.0f, 477.0f, 532.0f};
static const float choiceY[6] = {230.0f, 261.0f, 292.0f, 323.0f, 354.0f, 385.0f};
static const int choiceResources[3] = {RES_ITEM_TILE_NEW_N, RES_ITEM_TILE_NEW_E, RES_ITEM_TILE_NEW_W};

clTimerDisp *g_timerDisp;

// Sprite-group descriptors (.sdata 0x806D0728..0x806D0784), in address order.
int sRefillChoiceGroup1Id = SPR_ANI_ITEMICON_SEL_LOOP;
int sRefillChoiceGroup2Id = SPR_ANI_ITEMSEL_CURSOL_R;
int sRefillChoiceGroup3Id = SPR_ANI_ITEMSEL_CURSOL_L;
int sRefillChoiceGroup0Id = SPR_TAB_ITEMSEL_INFOBASE_B;
float sGridCursorFlipDeg = 180.0f;
int sItemGridGroup0Id = SPR_ANI_GREEN_PLATE02_START;
int sItemGridGroup1Id = SPR_TAB_ITEMSEL_PACKSEL_SEL;
int sItemGridGroup2Id = SPR_TAB_ITEMSEL_PACKSEL_NONSEL;
int sItemGridGroup3Id = SPR_TAB_ITEMINFO_CARD;
int sItemGridGroup4Id = SPR_TAB_ITEMINFO_CARD;
int sItemGridGroup5Id = SPR_TAB_ITEMINFO_CARD;
int sItemGridGroup6Id = SPR_ANI_SP_CURSOL_LOOP;
int sFlowItemSelGroup0Id = SPR_ANI_ITEMICON_BASE_START;
int sItemSelectGroup8Id = SPR_ANI_DOWN_CURSOL;
int sItemSelectGroup7Id = SPR_ANI_DOWN_CURSOL;
int sItemSelectGroup1Id = SPR_TAB_ITEMSEL_MSGBASE;
int sItemSelectGroup2Id = SPR_TAB_ITEMSEL_ICONBASE;
int sItemSelectGroup6Id = SPR_TAB_ITEMSEL_PACK_STD;
int sItemSelectGroup3Id = SPR_TAB_ITEMICON_SEL_STD;
int sItemSelectGroup4Id = SPR_TAB_ITEMICON_SEL_STD;
int sItemSelectGroup5Id = SPR_TAB_ITEMICON_SEL_STD;
int sFlowItemBg1Id = SPR_ANI_HANDLE_ROT;
int sFlowItemBg0Id = SPR_ANI_PEDAL_A;

inline ItemGridState::~ItemGridState() {
    int j;
    int i;
    for (j = 0; j < 3; j++) {
        for (i = 0; i < 4; i++) {
            SAFE_DELETE(texts[j][i]);
        }
    }
    for (i = 0; i < GRID_GROUPS; i++) {
        SAFE_DELETE(groups[i]);
    }
    SpriteHandle_Destroy(handle);
    ReleaseResource(RES_PLATE_GREEN);
    ReleaseResource(RES_ITEMSEL_USE_LAST);
}

static int GridItem(const int (*items)[10], int column, int row) {
    int character = g_characterId;
    if (character < 0) character = 0;
    if (character >= CHARA_COUNT) character = 0;
    if (column >= 10) return ItemUnlock_Get(character, row);
    return items[row][column];
}

inline void RefillChoice::SelectChoice(int slot, const int *resources) {
    PlayerData *playerData = &g_playerData;
    selected = 1;
    timer = 0;
    groups[CHOICE_ICON]->Reload(slot + SPR_ANI_ITEMICON_SEL_1_OK);
    short resource = Item_GetIconSprite(playerData->ResolveUnlockedIdByIndex(GridItem(g_itemGridIds, column, row)));
    groups[CHOICE_ICON]->SetAnimParamCached(resources[slot], resource);
    groups[CHOICE_ICON]->SetAnimParamCached(RES_ITEM_TILE_MIDORI_KOURA, resource);
    slots[slot][0] = column;
    slots[slot][1] = row;
    count = slot + 1;
    phase = 0;
}

inline void RefillChoice::WaitChoice() {
    if (selected == 1) MoveCursor(1);
    while (true) {
        if (done == 1) break;
        MoveCursor(1);
    }
}

inline void RefillChoice::CompletePending(int slot) {
    WaitChoice();
    SelectChoice(slot, choiceResources);
    done = 0;
}

inline int ItemSelectState::RecordRefill(PlayerData *playerData,
                              const RefillChoice *choice, int &row, int &item) {
    int column = choice->column;
    row = choice->row;
    slots[slotIndex].col = column;
    slots[slotIndex].row = row;
    slots[slotIndex].item = GridItem(g_itemGridIds, column, row);
    item = Item_GetIconSprite(playerData->ResolveUnlockedIdByIndex(slots[slotIndex].item));
    return column;
}

/* The character's index in the order this screen's character sprites use
 * (sprite 0x1D23 + index). */
static int CharacterOrder(int id) {
    if (id == CHARA_MARIO) return 0;
    if (id == CHARA_LUIGI) return 1;
    if (id == CHARA_PACMAN) return 2;
    if (id == CHARA_WALUIGI) return 3;
    if (id == CHARA_PEACH) return 4;
    if (id == CHARA_YOSHI) return 5;
    if (id == CHARA_BLINKY) return 6;
    if (id == CHARA_MAMETCH) return 7;
    if (id == CHARA_MSPACMAN) return 8;
    if (id == CHARA_TOAD) return 9;
    if (id == CHARA_WARIO) return 10;
    if (id == CHARA_DK) return 11;
    if (id == CHARA_BOWSER) return 12;
    return 0;
}

static float SlideX(int offset, float x) {
    float slide = 640.0f * (offset / 8.0f);
    return slide + x;
}

static void SetSpriteAlpha(int sprite, unsigned char alpha) {
    SpriteHandle_SetCornerAlpha(sprite, alpha);
}

inline void ItemSelectState::ApplyFade(float fade) {
    unsigned char alpha = 255.0f * fade;
    SetSpriteAlpha(sprites[SPRITE_HEAD], alpha);
    SetSpriteAlpha(sprites[SPRITE_OWN_ITEMS], alpha);
    SpriteHandle_SetActiveFlag(sprites[SPRITE_HEAD], 1);
    SpriteHandle_SetActiveFlag(sprites[SPRITE_OWN_ITEMS], 1);
    prompt->color = 0xffffff00 | alpha;
}

static unsigned int MakeCell(unsigned int resource, const float *y) {
    ResCtrl cell;
    cell.resId = resource;
    cell.centered = 1;
    cell.x = -640.0f;
    cell.y = *y;
    cell.z = 1.0f;
    cell.colors[0] = 0xc3cdf0ff;
    cell.colors[1] = 0xc3cdf0ff;
    cell.colors[2] = 0xc3cdf0ff;
    cell.colors[3] = 0xc3cdf0ff;
    cell.scaleX = 0.6f;
    cell.scaleY = 0.6f;
    return cell.CreateHandle(6);
}

inline void ItemGridState::PresentationParams() {
    if (groups[GRID_LAST]) {
        groups[GRID_LAST]->SetAnimParamCached(RES_ITEM_TILE_NEW_N, resources[0]);
        groups[GRID_LAST]->SetAnimParamCached(RES_ITEM_TILE_NEW_E, resources[1]);
        groups[GRID_LAST]->SetAnimParamCached(RES_ITEM_TILE_NEW_W, resources[2]);
        groups[GRID_LAST]->SetAnimParamCached(RES_ITEMSEL_CHOOSE_NEW, RES_ITEMSEL_USE_LAST);
    }
}

inline void ItemGridState::SetTextAlpha(int alpha) {
    unsigned char a = alpha;
    unsigned int color = 0xffffff00 | a;
    unsigned int title = 0xe0202000 | a;
    for (int i = 0; i < 3; i++) {
        texts[i][0]->color = title;
        for (int j = 1; j < 4; j++) {
            texts[i][j]->color = color;
        }
    }
}

/* Card i's item: the one used last time or, if it is an unlock the player no
 * longer has, the first of the fallback items that no card shows yet. */
inline void ItemGridState::InitializeItem(PlayerData *player, int *ids, int i) {
    int id;
    unsigned char found;
    if (ItemUnlock_Contains(player->selected[i]) == 1) {
        int character = g_characterId;
        id = ItemUnlock_Get(character, ItemUnlock_FindColumn(player->selected[i]));
        if (player->unlockFlags[id] == 0) {
            int j;
            const int *p = g_itemGridFallbackIds;
            for (j = 0; j < 3; ++p, ++j) {
                int candidate = *p;
                found = 0;
                for (int k = 0; k < 3; ++k) {
                    if (candidate == ids[k]) {
                        found = 1;
                        break;
                    }
                }
                if (!found) {
                    id = g_itemGridFallbackIds[j];
                    break;
                }
            }
        }
    } else
        id = player->selected[i];
    ids[i] = id;
    itemIndices[i] = id;
    resources[i] = Item_GetIconSprite(player->ResolveUnlockedIdByIndex(id));
}

inline unsigned char RefillChoice::ChoiceOccupied() {
    unsigned char occupied = 0;
    for (int i = 0; i < 2; i++) {
        if (slots[i][0] == column && slots[i][1] == row) {
            occupied = 1;
            break;
        }
    }
    return occupied;
}

/* Taken through this inline, not &g_playerData in place: in RefillChoice::Update
 * the plain address changes the code. */
static PlayerData *ChoicePlayerData() {
    PlayerData *player = &g_playerData;
    return player;
}

int RefillChoice::AdvanceRow() {
    do {
        ++row;
        if (row >= 6) row = 0;
    } while (ChoiceOccupied() == 1);
    PlayerData *player = ChoicePlayerData();
    done = player->unlockFlags[GridItem(g_itemGridIds, column, row)];
    int resource = (short)Item_GetIconSprite(
        player->ResolveUnlockedIdByIndex(GridItem(g_itemGridIds, column, row)));
    if (!done) resource = RES_ITEM_TILE_UNKNOWN;
    groups[CHOICE_ICON]->SetAnimParamCached(this->resource, resource);
    groups[CHOICE_ICON]->sprite->SetLoop(1);
    this->resource = resource;
    return 1;
}

/* ------------------------------------------------------------------ */
/* clFlowItem: the item-award flow scene that owns the selection.      */
/* ------------------------------------------------------------------ */

/* Each sub-object draw is its own inline (RefillChoice / ItemGrid / ItemSelect):
 * the strength-reduced walker of a loop that is the last use of the inline's
 * parameter then reuses the parameter's register (no `mr` copy), as in the
 * target. Loop counters of later loops are separately scoped (`int k`): one
 * shared `i` merges their webs and shifts the callee-saved coloring. */
inline void RefillChoice::Draw() {
    if (count < 3) {
        for (int i = 0; i < 4; i++) {
            if (groups[i]) {
                groups[i]->sprite->Draw();
            }
        }
        TextRenderer *ctx = TextRenderer::GetInstance();
        for (int k = 0; k < 4; k++) {
            if (text[k]) {
                ctx->Draw(text[k], 6);
            }
        }
    }
}

inline void ItemGridState::DrawGrid() {
    int j;

    for (int i = 0; i < GRID_GROUPS; i++) {
        if (groups[i]) {
            if (groups[i]->sprite->alpha > 0.0f) {
                groups[i]->sprite->Draw();
            }
        }
    }
    TextRenderer *ctx = TextRenderer::GetInstance();
    for (j = 0; j < 3; j++) {
        for (int k = 0; k < 4; k++) {
            if (texts[j][k]) {
                ctx->Draw(texts[j][k], 6);
            }
        }
    }
}

inline void ItemSelectState::DrawItems() {
    for (int i = 0; i < SELECT_GROUPS; i++) {
        if (groups[i]) {
            groups[i]->sprite->Draw();
        }
    }
    TextRenderer::GetInstance()->Draw(prompt, 5);
    refill->Draw();
}

/* Starts the item table sliding in. */
void ItemSelectState::Begin() {
    SpriteGroup_CreateOrInit(&groups[SELECT_OPENING], &sFlowItemSelGroup0Id, 0, 322.0f, 290.0f);
    groups[SELECT_OPENING]->sprite->layer = 5;
    phaseFrames = 0;
    phase = PHASE_SLIDE_IN;
}

inline void ItemSelectState::Ready() {
    SpriteHandle_SetActiveFlag(sprites[SPRITE_DIM], 1);
    phaseFrames = 0;
    phase = ItemSelectState::PHASE_DIM_IN;
}

/* Function definitions in reverse address order: under -inline deferred
 * the compiler generates them last to first. */

/* RefillChoice's constructor, the file's last function in the binary
 * (0x8023B1A8) and so its first definition: besides the fields it loads
 * the two texts of every item the player has unlocked. */
static int ChoiceCharacter() {
    int character = g_characterId;
    if (character < 0) character = 0;
    if (character >= CHARA_COUNT) character = 0;
    return character;
}
RefillChoice::RefillChoice() {
    phase = 0;
    timer = 0;
    row = 0;
    column = 0;
    active = 0;
    selected = 0;
    done = 1;
    resource = RES_ITEM_TILE_MIDORI_KOURA;
    count = 0;
    for (int i = 0; i < 4; i++) {
        groups[i] = 0;
    }
    for (int i = 0; i < 3; i++) {
        slots[i][0] = -1;
        slots[i][1] = -1;
    }
    for (int i = 0; i < 4; i++) {
        text[i] = 0;
    }
    TextManager text;
    PlayerData *player = &g_playerData;
    for (int row = 0; row < 6; ++row) {
        for (int column = 0; column < 11; ++column) {
            int character = ChoiceCharacter();
            int id;
            if (column >= 10) id = ItemUnlock_Get(character, row);
            else id = g_itemGridIds[row][column];
            if (player->unlockFlags[id] == 1) {
                int descriptor = player->ResolveUnlockedIdByIndex(id);
                text.SetTexture(Item_GetShortDescription(descriptor, 0));
                TexMgr_Apply(&text);
                text.SetTexture(Item_GetShortDescription(descriptor, 1));
            }
        }
    }
}

static inline void PlaceText(SpriteAnimHandle *&group, int id, TextManager *&text, SpriteAnimSample &pos) {
    group->sprite->Sample(id, &pos);
    text->SetPos(pos.x, pos.y);
}

/* The item's name and description fade in over 5 frames. */
inline void RefillChoice::FadeInfo() {
    if (phase >= 45) phase = 45;
    float fade = (phase - 40.0f) / 5.0f;
    groups[CHOICE_INFO]->sprite->alpha = fade;
    int alpha = 255.0f * fade;
    unsigned int color = 0xffffff00 | (alpha & 0xff);
    for (int k = 0; k < 4; k++) text[k]->color = color;
    text[0]->color = 0xe0202000 | (alpha & 0xff);
}

/* The info panel goes above or below the grid, away from the cursor, and
 * starts clear again. */
inline void RefillChoice::MoveInfo() {
    if (row > 2) groups[CHOICE_INFO]->Reload(SPR_TAB_ITEMSEL_INFOBASE_T);
    else groups[CHOICE_INFO]->Reload(SPR_TAB_ITEMSEL_INFOBASE_B);
    phase = 0;
    groups[CHOICE_INFO]->sprite->alpha = 0.0f;
    for (int k = 0; k < 4; k++) text[k]->color = 0xffffff00;
}

/* On to the next item: a new number in the cursor, one tile to the right. */
inline void RefillChoice::NextItem(int &horizontal) {
    horizontal = 1;
    groups[CHOICE_ICON]->Reload(SPR_ANI_ITEMICON_SEL_LOOP);
    groups[CHOICE_ICON]->sprite->SetLoop(1);
    groups[CHOICE_ICON]->SetAnimParamCached(RES_ITEMSEL_SLOT_1, count + RES_ITEMSEL_SLOT_1);
    resource = RES_ITEM_TILE_MIDORI_KOURA;
    selected = 0;
}

/* Moves the cursor (15 frames after a pick it goes on to the next item) and,
 * 40 frames after the last move, fades in the item's name and description. */
void RefillChoice::Update() {
    if (!active) return;
    if (count >= 3) return;
    int horizontal = 0;
    int vertical = 0;
    if (selected) {
        if (++timer == 15) {
            NextItem(horizontal);
        }
        phase = 0;
    } else {
        clMenuInput *input = teSingleton<clMenuInput>::GetInstance();
        horizontal = input->dir;
        if (input->held == MENUCMD_CANCEL) {
            vertical = AdvanceRow();
        }
        if (horizontal + vertical) UiSE_CursorMove();
    }
    MoveCursor(horizontal);
    if (done == 1) {
        if (++phase >= 40) {
            if (phase == 40) {
                PlayerData *player = ChoicePlayerData();
                SpriteAnimSample pos;
                PlaceText(groups[CHOICE_INFO], RES_BLANK, text[0], pos);
                PlaceText(groups[CHOICE_INFO], RES_SYSFONT_DIGIT_0, text[1], pos);
                PlaceText(groups[CHOICE_INFO], RES_SYSFONT_DIGIT_0 + 2, text[2], pos);
                PlaceText(groups[CHOICE_INFO], RES_SYSFONT_DIGIT_0 + 4, text[3], pos);
                int row = this->row;
                int column = this->column;
                int descriptor = player->ResolveUnlockedIdByIndex(GridItem(g_itemGridIds, column, row));
                text[0]->SetTexture(Item_GetLocalizedName(descriptor));
                text[1]->SetTexture(Item_GetShortDescription(descriptor, 0));
                text[2]->SetTexture(Item_GetShortDescription(descriptor, 1));
                text[3]->SetTexture(Item_GetShortDescription(descriptor, 2));
                groups[CHOICE_INFO]->SetAnimParamCached(RES_SYSFONT_DIGIT_0, RES_BLANK);
                groups[CHOICE_INFO]->SetAnimParamCached(RES_SYSFONT_DIGIT_0 + 2, RES_BLANK);
                groups[CHOICE_INFO]->SetAnimParamCached(RES_SYSFONT_DIGIT_0 + 4, RES_BLANK);
            }
            FadeInfo();
        }
    }
    if (groups[CHOICE_INFO] && (horizontal != 0 || vertical != 0)) {
        MoveInfo();
    }
    const float *xs;
    const float *ys = choiceY;
    xs = choiceX;
    for (int i = 0; i < 4; ++i) {
        if (groups[i]) {
            Sprite *sprite = groups[i]->sprite;
            sprite->SetPos(xs[column], ys[row]);
            groups[i]->sprite->AdvanceAnim(0.0165f);
        }
    }
}

/* The occupied test is written out here (AdvanceRow uses the
 * ChoiceOccupied helper): with it the function has 31 statements, one more
 * than automatic inlining takes, so its callers call it as the target does
 * (docs/thread_tips.md, the 30 statement rule). */
void RefillChoice::MoveCursor(int step) {
    if (step) {
        PlayerData *player = &g_playerData;
        unsigned char occupied;
        do {
            column += step;
            if (column < 0) { column = 10; --row; }
            if (column > 10) { column = 0; ++row; }
            if (row < 0) row = 5;
            if (row > 5) row = 0;
            occupied = 0;
            for (int i = 0; i < 2; i++) {
                if (slots[i][0] == column && slots[i][1] == row) {
                    occupied = 1;
                    break;
                }
            }
        } while (occupied == 1);
        done = player->unlockFlags[GridItem(g_itemGridIds, column, row)];
        int resource = (short)Item_GetIconSprite(player->ResolveUnlockedIdByIndex(GridItem(g_itemGridIds, column, row)));
        if (!done) resource = RES_ITEM_TILE_UNKNOWN;
        groups[CHOICE_ICON]->SetAnimParamCached(this->resource, resource);
        groups[CHOICE_ICON]->sprite->SetLoop(1);
        this->resource = resource;
    }
}

/* Makes the plate and the card texts, both hidden, and looks up the last items. */
ItemGridState::ItemGridState() {
    int row;
    int col;
    selected = 0;
    phase = PHASE_IDLE;
    done = 0;
    automatic = 0;
    groups[GRID_PLATE] = 0;
    groups[GRID_NEW] = 0;
    groups[GRID_LAST] = 0;
    groups[GRID_CARD] = 0;
    groups[GRID_CARD + 1] = 0;
    groups[GRID_CARD + 2] = 0;
    groups[GRID_CURSOR] = 0;
    PreloadResource(RES_PLATE_GREEN);
    PreloadResource(RES_ITEMSEL_USE_LAST);
    ResCtrl resource;
    resource.resId = RES_PLATE_GREEN;
    resource.centered = 1;
    resource.x = 320.0f;
    resource.y = 150.0f;
    resource.z = 1.0f;
    handle = resource.CreateHandle(6);
    SpriteHandle_SetActiveFlag(handle, 0);
    SpriteHandle_RecomputeCull(handle);

    for (row = 0; row < 3; ++row) {
        for (col = 0; col < 4; ++col) {
            texts[row][col] = new TextManager;
            texts[row][col]->SetTexture("");
            texts[row][col]->advance = -1.0f;
        }
    }

    int ids[3];
    int i;
    PlayerData *player = &g_playerData;
    ids[0] = player->selected[0];
    ids[1] = player->selected[1];
    ids[2] = player->selected[2];
    for (i = 0; i < 3; ++i) {
        InitializeItem(player, ids, i);
    }
}

/* The question slides in: its two answers fade in, then the cursor shows. */
inline void ItemGridState::TickOpen() {
    if (timer == 6) {
        groups[GRID_PLATE]->Flush();
        SpriteHandle_SetActiveFlag(handle, 1);
    }
    if (timer < 6) {
        float alpha = (float)((timer - 2) / 3);
        if (alpha < 0.0f) alpha = 0.0f;
        groups[GRID_NEW]->sprite->alpha = alpha;
        groups[GRID_LAST]->sprite->alpha = alpha;
    }
    if (timer >= 15) {
        groups[GRID_CURSOR]->sprite->alpha = 1.0f;
        phase = ItemGridState::PHASE_CHOOSE;
    }
}

/* The cards of the last items show only while the last items are chosen. */
inline void ItemGridState::FadeCards(float &alpha) {
    if (selected == 0) {
        Float_StepDown(&alpha, 0.1f, 0.0f);
    } else {
        alpha += 0.1f;
        if (alpha > 1.0f) alpha = 1.0f;
    }
}

/* One frame: the phases, then the animation of all sprites. With `automatic`
 * (time over) the last items are taken without a choice. */
void ItemGridState::Update() {
    clMenuInput *input = teSingleton<clMenuInput>::GetInstance();
    switch (phase) {
    case ItemGridState::PHASE_IDLE: break;
    case ItemGridState::PHASE_OPEN:
        TickOpen();
        break;
    case ItemGridState::PHASE_CHOOSE: {
        float alpha = groups[GRID_CARD]->sprite->alpha;
        int textAlpha = (int)(255.0f * alpha);
        int direction = teSingleton<clMenuInput>::GetInstance()->dir;
        if (automatic) {
            alpha = 0.0f;
            direction = 1;
            textAlpha = 0;
        }
        if (direction) {
            int previous = selected;
            selected += direction;
            if (selected < 0) selected = 0;
            if (selected > 1) selected = 1;
            if (previous != selected) UiSE_SelectChange();
            int other = (~selected) & 1;
            groups[GRID_NEW + selected]->Reload(SPR_TAB_ITEMSEL_PACKSEL_SEL);
            groups[GRID_NEW + other]->Reload(SPR_TAB_ITEMSEL_PACKSEL_NONSEL);
            groups[GRID_NEW + selected]->sprite->SetScale(1.0f);
            groups[GRID_NEW + other]->sprite->SetScale(0.8f);
            PresentationParams();
            if (selected == 0) groups[GRID_CURSOR]->sprite->rot = 0.0f;
            else groups[GRID_CURSOR]->sprite->rot = MTXDegToRad(sGridCursorFlipDeg);
        }
        FadeCards(alpha);
        if (!automatic) {
            for (int i = GRID_CARD; i < GRID_CARD + 3; i++) {
                groups[i]->sprite->alpha = alpha;
            }
            SetTextAlpha(textAlpha);
        }
        if (input->held == MENUCMD_DECIDE || automatic == 1) {
            UiSE_Decide2();
            groups[GRID_NEW + selected]->Reload(SPR_ANI_ITEMSEL_PACKSEL_OK);
            if (selected == 1) PresentationParams();
            timer = 0;
            phase = ItemGridState::PHASE_CLOSE;
        }
        break;
    }
    case ItemGridState::PHASE_CLOSE:
        if (timer >= 7 && timer <= 15 && selected == 1) {
            float k = 0.125f;
            int alpha = (int)(255.0f * (1.0f - (timer - 7) * k));
            unsigned char current = texts[0][0]->color;
            if ((unsigned char)alpha > current) alpha = current;
            SetTextAlpha(alpha);
        }
        if (timer == 15) {
            groups[GRID_PLATE]->Reload(SPR_ANI_GREEN_PLATE02_END);
            PresentationParams();
            SpriteHandle_SetActiveFlag(handle, 0);
        }
        if (timer == 22) {
            for (int k = 0; k < GRID_GROUPS; k++) groups[k]->sprite->alpha = 0.0f;
            SpriteHandle_SetActiveFlag(handle, 0);
            done = 1;
            phase = ItemGridState::PHASE_DONE;
        }
        break;
    }
    timer++;
    for (int i = 0; i < GRID_GROUPS; i++) {
        if (groups[i]) groups[i]->sprite->AdvanceAnim(0.0165f);
    }
    SpriteHandle_RecomputeCull(handle);
}

void ItemGridState::InitSprites() {
    SpriteGroup_CreateOrInit(&groups[GRID_PLATE], &sItemGridGroup0Id, 0, 320.0f, 150.0f);
    SpriteGroup_CreateOrInit(&groups[GRID_NEW], &sItemGridGroup1Id, 0, 210.0f, 148.0f);
    SpriteGroup_CreateOrInit(&groups[GRID_LAST], &sItemGridGroup2Id, 0, 430.0f, 148.0f);
    SpriteGroup_CreateOrInit(&groups[GRID_CARD], &sItemGridGroup3Id, 0, 117.0f, 326.0f);
    SpriteGroup_CreateOrInit(&groups[GRID_CARD + 1], &sItemGridGroup4Id, 0, 320.0f, 326.0f);
    SpriteGroup_CreateOrInit(&groups[GRID_CARD + 2], &sItemGridGroup5Id, 0, 522.0f, 326.0f);
    SpriteGroup_CreateOrInit(&groups[GRID_CURSOR], &sItemGridGroup6Id, 1, 310.0f, 163.0f);
    for (int k = 0; k < GRID_GROUPS; k++) groups[k]->sprite->layer = 6;
    groups[GRID_LAST]->sprite->SetScale(0.8f);
    groups[GRID_CURSOR]->sprite->SetScale(0.6f);
    groups[GRID_CARD]->SetAnimParamCached(RES_ITEM_TILE_MIDORI_KOURA, resources[0]);
    groups[GRID_CARD + 1]->SetAnimParamCached(RES_ITEM_TILE_MIDORI_KOURA, resources[1]);
    groups[GRID_CARD + 2]->SetAnimParamCached(RES_ITEM_TILE_MIDORI_KOURA, resources[2]);
    SpriteAnimSample pos;
    PlayerData *player = &g_playerData;
    for (int i = 0; i < 3; i++) {
        int group = i + 3;
        groups[group]->sprite->alpha = 0.0f;
        groups[group]->SetAnimParamCached(RES_ITEM_TILE_MIDORI_KOURA, resources[i]);
        int item = player->ResolveUnlockedIdByIndex(itemIndices[i]);
        int field = Item_GetOverlayIcon(item);
        groups[group]->SetAnimParamCached(RES_ITEM_OVERLAY_0, field < 0 ? -1 : field + RES_ITEM_OVERLAY_0);
        field = Item_GetTier(item);
        groups[group]->SetAnimParamCached(RES_ITEMINFO_PANEL_GREEN, field < 0 ? -1 : field + RES_ITEMINFO_PANEL_RED);
        PlaceText(groups[group], RES_BLANK, texts[i][0], pos);
        PlaceText(groups[group], RES_SYSFONT_DIGIT_0, texts[i][1], pos);
        PlaceText(groups[group], RES_SYSFONT_DIGIT_0 + 2, texts[i][2], pos);
        PlaceText(groups[group], RES_SYSFONT_DIGIT_0 + 4, texts[i][3], pos);
        texts[i][0]->SetTexture(Item_GetLocalizedName(item));
        texts[i][1]->SetTexture(Item_GetShortDescription(item, 0));
        texts[i][2]->SetTexture(Item_GetShortDescription(item, 1));
        texts[i][3]->SetTexture(Item_GetShortDescription(item, 2));
        groups[group]->SetAnimParamCached(RES_SYSFONT_DIGIT_0, RES_BLANK);
        groups[group]->SetAnimParamCached(RES_SYSFONT_DIGIT_0 + 2, RES_BLANK);
        groups[group]->SetAnimParamCached(RES_SYSFONT_DIGIT_0 + 4, RES_BLANK);
        for (int k = 0; k < 4; k++) texts[i][k]->color = 0xffffff00;
    }
    PresentationParams();
    timer = 0;
    phase = ItemGridState::PHASE_OPEN;
}

/* Makes the panel, the table of 6 x 11 item tiles (unknown until owned), the
 * character's head and the dimming sprite, all hidden. */
ItemSelectState::ItemSelectState() {

    refill = 0;
    prompt = 0;
    fadeAlpha = 0;
    slotIndex = 0;
    phaseFrames = 0;
    phase = PHASE_IDLE;
    doneFlag = 0;
    shownFlag = 0;
    for (int i = 0; i < SELECT_GROUPS; i++) groups[i] = 0;
    for (int i = 0; i < 66; i++) itemSprites[i] = -1;
    for (int i = 0; i < SPRITE_COUNT; i++) sprites[i] = -1;
    slots[0].item = -1;
    slots[1].item = -1;
    slots[2].item = -1;
    PreloadResource(RES_ITEMSEL_PANEL);
    PreloadResource(RES_HEAD_MARIO);
    PreloadResource(RES_ITEMSEL_OWN_ITEMS);
    PreloadResource(RES_ITEMSEL_BAR);
    ResCtrl res;
    res.resId = RES_ITEMSEL_PANEL;
    res.centered = 1;
    res.x = 322.0f;
    res.y = 290.0f;
    res.z = 1.0f;
    sprites[SPRITE_PANEL] = res.CreateHandle(5);
    res.Clear();
    res.resId = CharacterOrder(g_characterId) + RES_HEAD_MARIO;
    res.centered = 1;
    res.x = 532.0f;
    res.y = 186.0f;
    res.z = 1.0f;
    sprites[SPRITE_HEAD] = res.CreateHandle(6);
    for (int i = 0; i < SPRITE_COUNT; i++) {
        SpriteHandle_SetActiveFlag(sprites[i], 0);
        SpriteHandle_RecomputeCull(sprites[i]);
    }
    prompt = new TextManager;
    if (!isEnglishVersion())
        prompt->SetTexture("アイテムを３つ選んで下さい");
    else {
        prompt->advance = -4.7f;
        prompt->SetTexture("3 items will be selected");
    }
    prompt->font = 1;
    prompt->SetPos(123.0f, 194.0f);
    prompt->ApplyAlign();
    prompt->color = 0xffffff00;
    PlayerData *player;
    int row;
    int col;
    player = &g_playerData;
    for (row = 0; row < 6; row++) {
        for (col = 0; col < 11; col++) {
            int idx = row * 11 + col;
            unsigned int resource = RES_ITEM_TILE_UNKNOWN;
            int index = GridItem(g_itemGridIds, col, row);
            if (player->unlockFlags[index] == 1) resource = Item_GetIconSprite(player->ResolveUnlockedIdByIndex(index));
            itemSprites[idx] = MakeCell(resource, &choiceY[row]);
        }
    }
    res.Clear();
    res.blendMode = GX_BM_BLEND;
    res.blendSrc = GX_BL_ONE;
    res.blendDst = GX_BL_ONE;
    res.resId = RES_ITEMSEL_BAR;
    res.centered = 1;
    res.x = 320.0f;
    res.y = 230.0f;
    res.z = 1.0f;
    res.scaleX = 1.1f;
    res.scaleY = 1.0f;
    sprites[SPRITE_BAR] = res.CreateHandle(6);
    res.Clear();
    res.resId = RES_ITEMSEL_OWN_ITEMS;
    res.centered = 1;
    res.x = 532.0f;
    res.y = 207.0f;
    res.z = 1.0f;
    sprites[SPRITE_OWN_ITEMS] = res.CreateHandle(6);
    {
        ResCtrl last;
        last.mode = RESCTRL_TEV_COLOR;
        last.width = 640.0f;
        last.height = 480.0f;
        last.centered = 1;
        last.x = 320.0f;
        last.y = 240.0f;
        last.z = 1.0f;
        last.colors[0] = 0;
        last.colors[1] = 0;
        last.colors[2] = 0;
        last.colors[3] = 0;
        sprites[SPRITE_DIM] = last.CreateHandle(6);
        SpriteHandle_SetActiveFlag(sprites[SPRITE_DIM], 0);
        SpriteHandle_RecomputeCull(sprites[SPRITE_DIM]);
        refill = new RefillChoice;
    }
}

/* The slots are read through the pointer, so the first item is loaded again
 * for the first ResolveUnlockedIdByIndex call, as in the target. */
static void StoreSelection(PlayerData *p, const ItemSelectState::Slot *s) {
    for (int i = 0; i < 3; i++) p->selected[i] = s[i].item;
}

ItemSelectState::~ItemSelectState() {
    PlayerData *player = &g_playerData;
    StoreSelection(player, slots);
    g_roundItemChoices[0] = g_playerData.ResolveUnlockedIdByIndex(slots[0].item);
    g_roundItemChoices[1] = g_playerData.ResolveUnlockedIdByIndex(slots[1].item);
    g_roundItemChoices[2] = g_playerData.ResolveUnlockedIdByIndex(slots[2].item);
    if (refill) {
        delete refill;
        refill = 0;
    }
    if (prompt) {
        delete prompt;
        prompt = 0;
    }
    for (int i = 0; i < SELECT_GROUPS; i++)
        if (groups[i]) {
            delete groups[i];
            groups[i] = 0;
        }
    for (int i = 0; i < 66; i++) {
        SpriteHandle_Destroy(itemSprites[i]);
        ReleaseResource(Item_GetIconSprite(player->ResolveUnlockedIdByIndex(GridItem(g_itemGridIds, i % 11, i / 11))));
    }
    for (int i = 0; i < SPRITE_COUNT; i++) SpriteHandle_Destroy(sprites[i]);
    ReleaseResource(RES_ITEMSEL_PANEL);
    ReleaseResource(RES_HEAD_MARIO);
    ReleaseResource(RES_ITEMSEL_OWN_ITEMS);
    ReleaseResource(RES_ITEMSEL_BAR);
}

/* The "new" mark of the slotIndex-th picked item: N, E, W. */
static inline int NewTile(int slotIndex) {
    int tile = RES_ITEM_TILE_NEW_N;
    if (slotIndex == 1) tile = RES_ITEM_TILE_NEW_E;
    if (slotIndex == 2) tile = RES_ITEM_TILE_NEW_W;
    return tile;
}

/* The panel fades in and the item tiles slide in, one diagonal after the
 * other. */
inline void ItemSelectState::SlideIn(int &row, int &i) {
    if (phaseFrames >= 8 && phaseFrames <= 15) {
        float fade = (phaseFrames - 8) / 7.0f;
        if (fade < 0.0f) fade = 0.0f;
        ApplyFade(fade);
    }
    if (phaseFrames < 25) {
        for (row = 0; row < 6; ++row) {
            float y = choiceY[row];
            for (i = 0; i < 11; ++i) {
                int offset = 8 - (phaseFrames - (row + i));
                if (offset > 8) offset = 8;
                if (offset < 0) offset = 0;
                SpriteHandle_SetPos(itemSprites[row * 11 + i],
                    SlideX(offset, choiceX[i]), y);
            }
        }
    }
    if (phaseFrames >= 15) {
        SAFE_DELETE(groups[SELECT_OPENING]);
        SpriteHandle_SetActiveFlag(sprites[SPRITE_PANEL], 1);
    }
    if (phaseFrames >= 25) {
        shownFlag = 1;
        phase = ItemSelectState::PHASE_WAIT;
    }
}

/* The arrows beside the grid follow the chosen row. */
inline void ItemSelectState::MoveArrows() {
    if (groups[SELECT_ARROW_L]) {
        groups[SELECT_ARROW_L]->sprite->y = 30.0f * refill->row + 245.0f;
        groups[SELECT_ARROW_R]->sprite->y = 30.0f * refill->row + 245.0f;
    }
}

/* One frame: the phases, the chooser, then every sprite. */
void ItemSelectState::Update() {
    int row;
    int i;
    if (doneFlag == 1) return;
    clMenuInput *input = teSingleton<clMenuInput>::GetInstance();
    PlayerData *playerData = &g_playerData;
    switch (phase) {
    case ItemSelectState::PHASE_IDLE: break;
    case ItemSelectState::PHASE_WAIT: break;
    case ItemSelectState::PHASE_SLIDE_IN:
        SlideIn(row, i);
        break;
    case ItemSelectState::PHASE_DIM_IN:
        fadeAlpha = 128.0f * (phaseFrames / 5.0f);
        if (phaseFrames >= 5) phase = ItemSelectState::PHASE_WAIT;
        SetSpriteAlpha(sprites[SPRITE_DIM], fadeAlpha);
        break;
    case ItemSelectState::PHASE_DIM_OUT:
        fadeAlpha = 128.0f * (1.0f - phaseFrames / 5.0f);
        if (phaseFrames >= 5) {
            fadeAlpha = 0;
            phase = ItemSelectState::PHASE_PICK;
            SpriteHandle_SetActiveFlag(sprites[SPRITE_DIM], 0);
        }
        SetSpriteAlpha(sprites[SPRITE_DIM], fadeAlpha);
        break;
    case ItemSelectState::PHASE_PICK: {
        if (input->held == MENUCMD_DECIDE) {
            if (refill->selected == 0 && refill->done == 1) {
                i = refill->GetColumn();
                row = refill->row;
                slots[slotIndex].col = i;
                slots[slotIndex].row = row;
                slots[slotIndex].item = GridItem(g_itemGridIds, i, row);
                refill->SelectChoice(slotIndex, choiceResources);
                int item = Item_GetIconSprite(playerData->ResolveUnlockedIdByIndex(slots[slotIndex].item));
                groups[SELECT_PICK + slotIndex]->SetAnimParamCached(RES_ITEM_TILE_MIDORI_KOURA, item);
                Sprite *sprite = groups[SELECT_PICK + slotIndex]->sprite;
                sprite->SetPos(choiceX[i], choiceY[row]);
                SpriteHandle_SetActiveFlag(itemSprites[row * 11 + i], 0);
                groups[SELECT_PACK]->SetAnimParamCached(NewTile(slotIndex), item);
                ++slotIndex;
                if (slotIndex > 2) UiSE_Decide();
                UiSE_KeyPress();
            }
        }
        if (slotIndex > 2) {
            phase = ItemSelectState::PHASE_PICKED;
            phaseFrames = 0;
        }
        break;
    }
    case ItemSelectState::PHASE_PICKED:
        TimerDisp_GetOrCreate()->SetTime(-1.0f);
        if (phaseFrames == 90) doneFlag = 1;
        break;
    }
    ++phaseFrames;
    refill->Update();
    MoveArrows();
    SpriteHandle_SetPos(sprites[SPRITE_BAR], 320.0f, choiceY[refill->row]);
    for (int i = 0; i < SELECT_GROUPS; ++i) {
        if (groups[i]) groups[i]->sprite->AdvanceAnim(0.0165f);
    }
    for (int i = 0; i < 66; ++i)
        SpriteHandle_RecomputeCull(itemSprites[i]);
    for (int i = 0; i < SPRITE_COUNT; ++i)
        SpriteHandle_RecomputeCull(sprites[i]);
}

inline void RefillChoice::InitTexts() {
    for (int i = 0; i < 4; ++i) {
        text[i] = new TextManager;
        text[i]->SetTexture("");
        text[i]->advance = -1.0f;
        text[i]->ApplyAlign();
    }
}

/* Makes the sprites and texts of the choice; a player with item 63 is
 * offered the gold shell. */
inline void RefillChoice::Init() {
    SpriteGroup_CreateOrInit(&groups[CHOICE_ICON], &sRefillChoiceGroup1Id, 1, 0.0f, 0.0f);
    SpriteGroup_CreateOrInit(&groups[CHOICE_CURSOR_R], &sRefillChoiceGroup2Id, 1, 0.0f, 0.0f);
    SpriteGroup_CreateOrInit(&groups[CHOICE_CURSOR_L], &sRefillChoiceGroup3Id, 1, 0.0f, 0.0f);
    SpriteGroup_CreateOrInit(&groups[CHOICE_INFO], &sRefillChoiceGroup0Id, 0, -640.0f, -480.0f);
    for (int i = CHOICE_ICON; i <= CHOICE_CURSOR_L; i++) {
        groups[i]->sprite->layer = 6;
    }
    groups[CHOICE_INFO]->sprite->layer = 6;
    if (g_playerData.HasItem(63) == 1) {
        groups[CHOICE_ICON]->SetAnimParamCached(RES_ITEM_TILE_MIDORI_KOURA, RES_ITEM_TILE_GOLD_KOURA);
        resource = RES_ITEM_TILE_GOLD_KOURA;
    }
    groups[CHOICE_INFO]->sprite->alpha = 0.0f;
    InitTexts();
    phase = 0;
    active = 1;
}

/* Opens the choice: the row's arrows and bar, the chooser's cursor and texts,
 * the message, the character's frame and the three picks. */
void ItemSelectState::InitSprites() {
    SpriteGroup_CreateOrInit(&groups[SELECT_ARROW_L], &sItemSelectGroup8Id, 1, 55.0f, 245.0f);
    SpriteGroup_CreateOrInit(&groups[SELECT_ARROW_R], &sItemSelectGroup7Id, 1, 583.0f, 245.0f);
    groups[SELECT_ARROW_L]->sprite->layer = 6;
    groups[SELECT_ARROW_R]->sprite->layer = 6;
    SetSpriteAlpha(sprites[SPRITE_BAR], 255);
    SpriteHandle_SetActiveFlag(sprites[SPRITE_BAR], 1);
    refill->Init();
    phaseFrames = 0;
    phase = ItemSelectState::PHASE_DIM_OUT;
    SpriteGroup_CreateOrInit(&groups[SELECT_MESSAGE], &sItemSelectGroup1Id, 0, 0.0f, 192.0f);
    SpriteGroup_CreateOrInit(&groups[SELECT_FRAME], &sItemSelectGroup2Id, 0, 532.0f, 306.0f);
    SpriteGroup_CreateOrInit(&groups[SELECT_PACK], &sItemSelectGroup6Id, 0, 316.0f, 118.0f);
    SpriteGroup_CreateOrInit(&groups[SELECT_PICK], &sItemSelectGroup3Id, 0, -640.0f, -480.0f);
    SpriteGroup_CreateOrInit(&groups[SELECT_PICK + 1], &sItemSelectGroup4Id, 0, -640.0f, -480.0f);
    SpriteGroup_CreateOrInit(&groups[SELECT_PICK + 2], &sItemSelectGroup5Id, 0, -640.0f, -480.0f);
    int character = CharacterOrder(g_characterId) * 3;
    groups[SELECT_FRAME]->SetAnimParamCached(RES_ITEMSEL_FRAME_TOP, character + RES_ITEMSEL_FRAME_TOP);
    groups[SELECT_FRAME]->SetAnimParamCached(RES_ITEMSEL_FRAME_MIDDLE, character + RES_ITEMSEL_FRAME_MIDDLE);
    groups[SELECT_FRAME]->SetAnimParamCached(RES_ITEMSEL_FRAME_BOTTOM, character + RES_ITEMSEL_FRAME_BOTTOM);
    groups[SELECT_PICK + 1]->SetAnimParamCached(RES_ITEMSEL_SLOT_1, RES_ITEMSEL_SLOT_2);
    groups[SELECT_PICK + 2]->SetAnimParamCached(RES_ITEMSEL_SLOT_1, RES_ITEMSEL_SLOT_3);
    for (int k = SELECT_MESSAGE; k < SELECT_PACK; k++) groups[k]->sprite->layer = 5;
    for (int k = SELECT_PICK; k < SELECT_PACK; k++) {
        groups[k]->sprite->SetScale(0.6f);
    }
}

/* Time over: picks the next free items until there are three. */
void ItemSelectState::FillRemainingSlots() {
    PlayerData *playerData = &g_playerData;
    while (slotIndex < 3) {
        GetRefillChoice()->CompletePending(slotIndex);
        int row, item;
        int column = RecordRefill(playerData, refill, row, item);
        groups[SELECT_PICK + slotIndex]->SetAnimParamCached(RES_ITEM_TILE_MIDORI_KOURA, item);
        groups[SELECT_PICK + slotIndex]->sprite->SetPos(choiceX[column], choiceY[row]);
        SpriteHandle_SetActiveFlag(itemSprites[row * 11 + column], 0);
        groups[SELECT_PACK]->SetAnimParamCached(NewTile(slotIndex), item);
        ++slotIndex;
    }
}

/* Makes desc a clear black sheet over the whole screen. */
static inline void FillScreenBlack(ResCtrl &desc) {
    desc.mode = RESCTRL_TEV_COLOR;
    desc.SetSize(640.0f, 480.0f);
    desc.Show(320.0f, 240.0f);
    for (int k = 0; k < 4; k++) desc.colors[k] = 0;
}

/* The new-expressions carry the DELETEPOINTER guards, the ResCtrl local the
 * DESTROYLOCAL region, the ctor body the DESTROYBASE region. */
clFlowItem::clFlowItem() {
    frameCounter = 0;
    subState = ITEMFLOW_BEGIN;
    timeLeft = -1.0f;
    nextSceneId = -1;
    itemGrid = 0;
    itemSelection = 0;
    bgSpr[0] = 0;
    bgSpr[1] = 0;
    itemSelection = new ItemSelectState;
    itemGrid = new ItemGridState;
    SetSyncTarget(FLOW_ITEM + 1);
    MenuInput_Enable();
    InitBGM();
    SetupBgSprites(1);
    SpriteGroup_CreateOrInit(&bgSpr[1], &sFlowItemBg1Id, 1, 193.0f, 450.0f);
    SpriteGroup_CreateOrInit(&bgSpr[0], &sFlowItemBg0Id, 1, 346.0f, 454.0f);
    bgSpr[1]->sprite->layer = 6;
    bgSpr[0]->sprite->layer = 6;
    ResCtrl desc;
    desc.resId = RES_JOU_CAPTION_SELECT;
    desc.Show(244.0f, 450.0f);
    hudSpr[1] = desc.CreateHandle(6);
    desc.Clear();
    desc.resId = RES_JOU_CAPTION_OK;
    desc.Show(400.0f, 450.0f);
    hudSpr[0] = desc.CreateHandle(6);
    desc.Clear();
    FillScreenBlack(desc);
    hudSpr[2] = desc.CreateHandle(5);
    SpriteHandle_SetActiveFlag(hudSpr[2], 0);
    SpriteHandle_RecomputeCull(hudSpr[2]);
    desc.Clear();
    FillScreenBlack(desc);
    hudSpr[3] = desc.CreateHandle(7);
    SpriteHandle_SetActiveFlag(hudSpr[3], 0);
    SpriteHandle_RecomputeCull(hudSpr[3]);
    TimerDisp_GetOrCreate();
    TimerDisp_GetOrCreate()->prio = 6;
    ItemDisplay_GetOrCreate();
    ItemDisplay_GetOrCreate()->Start(RES_TITLE_ITEM_SELECT);
    InitRumbleController(1);
}

/* clFlowItem::~clFlowItem @ 0x802381B8: shut the message window and item
 * display down, tear down every sprite resource. The selection is deleted
 * through its out-of-line dtor (one beq); the grid's inline dtor expands in
 * place, and its null check pairs with the guard (double beq on one cr0). */
clFlowItem::~clFlowItem() {
    DestroyRumbleController();
    TimerDisp_GetOrCreate()->prio = 4;
    TimerDisp_Destroy();
    ItemDisplay_Destroy();
    for (int i = 0; i < 2; i++) {
        SAFE_DELETE(bgSpr[i]);
    }
    SAFE_DELETE(itemSelection);
    SAFE_DELETE(itemGrid);
    for (int i = 0; i < 4; i++) {
        SpriteHandle_Destroy(hudSpr[i]);
    }
    SpriteHandle_ResetAll();
}

/* Back to choosing, with 30 seconds on the clock. */
static inline void OpenSelection(ItemSelectState *selection, float &timeLeft) {
    selection->InitSprites();
    timeLeft = 30.0f;
    SetRumbleOutput(1, 1);
}

/* The clock runs; at the end it is taken off the screen. */
inline void clFlowItem::TickTimer() {
    if (timeLeft > 0.0f) {
        timeLeft -= 1.0f / 60.0f;
        if (timeLeft < 0.0f) {
            timeLeft = -1.0f;
        }
        TimerDisp_GetOrCreate()->SetTime(timeLeft);
    }
}

/* The captions: animation, then culling of the plain sprites. */
inline void clFlowItem::TickSprites(int &i) {
    for (i = 0; i < 2; i++) {
        if (bgSpr[i]) {
            bgSpr[i]->sprite->AdvanceAnim(0.0165f);
        }
    }
    for (i = 0; i < 4; i++) {
        SpriteHandle_RecomputeCull(hudSpr[i]);
    }
}

/* The screen fades to black in 40 frames, then the next scene is set. */
inline void clFlowItem::TickDone() {
    StopRumble();
    timeLeft = -1.0f;
    TimerDisp_GetOrCreate()->SetTime(-1.0f);
    SetSpriteAlpha(hudSpr[3], 255.0f * ((float)frameCounter / 40.0f));
    if (frameCounter >= 40) {
        if (g_gameMode == GAMEMODE_VS) {
            nextSceneId = FLOW_BT_PLEASE;
        } else {
            nextSceneId = FLOW_GP_PLEASE;
        }
        SpriteHandle_SetActiveFlag(hudSpr[1], 0);
        SpriteHandle_SetActiveFlag(hudSpr[0], 0);
    }
}

/* Rumble bookkeeping, the 5-state award flow state machine, sprite anim
 * advance, and the display/message window updates. Returns the next scene id
 * (-1 = stay). */
int clFlowItem::Update() {
    PlayerData *pd = &g_playerData;
    int alpha;
    int flag;
    unsigned char ok;
    int i;
    int id;

    if (teSingleton<clMenuInput>::GetInstance()->held == MENUCMD_DECIDE) {
        SetRumbleMode(0, RUMBLE_FLASH, 1);
    }
    if (teSingleton<clMenuInput>::GetInstance()->held == MENUCMD_CANCEL && subState == ITEMFLOW_SELECT) {
        SetRumbleMode(1, RUMBLE_FLASH, 1);
    }
    RumbleUpdate();
    switch (subState) {
    case ITEMFLOW_BEGIN:
        itemSelection->Begin();
        subState = ITEMFLOW_INTRO;
        frameCounter = 0;
        break;
    case ITEMFLOW_INTRO:
        if (frameCounter <= 10) {
            SpriteHandle_SetActiveFlag(hudSpr[1], 1);
            SpriteHandle_SetActiveFlag(hudSpr[0], 1);
            unsigned char alpha = 255.0f * ((float)frameCounter / 10.0f);
            SetSpriteAlpha(hudSpr[1], alpha);
            SetSpriteAlpha(hudSpr[0], alpha);
        }
        if (itemSelection->shownFlag == 1) {
            for (i = 0; i < 3; i++) {
                id = pd->ResolveUnlockedIdByIndex(pd->selected[0]);
                ok = pd->HasItem(id);
                if (ok == 0) {
                    break;
                }
            }
            if (ok == 0) {
                subState = ITEMFLOW_SELECT;
                OpenSelection(itemSelection, timeLeft);
            } else {
                subState = ITEMFLOW_GRID;
                itemGrid->InitSprites();
                itemSelection->Ready();
                timeLeft = 10.0f;
            }
            SetRumbleOutput(0, 1);
        }
        break;
    case ITEMFLOW_GRID:
        flag = itemGrid->selected;
        if (timeLeft <= 0.0f) {
            flag = 1;
            itemGrid->automatic = 1;
        }
        if (itemGrid->done == 1) {
            if (flag == 0) {
                subState = ITEMFLOW_SELECT;
                OpenSelection(itemSelection, timeLeft);
            } else {
                subState = ITEMFLOW_DONE;
                frameCounter = 0;
                SpriteHandle_SetActiveFlag(hudSpr[3], 1);
                for (int j = 0; j < 3; j++) {
                    itemSelection->slots[j].item = itemGrid->itemIndices[j];
                }
            }
            SAFE_DELETE(itemGrid);
        }
        break;
    case ITEMFLOW_SELECT:
        if (timeLeft <= 0.0f) {
            itemSelection->FillRemainingSlots();
        }
        if (itemSelection->doneFlag == 1) {
            subState = ITEMFLOW_DONE;
            frameCounter = 0;
            SpriteHandle_SetActiveFlag(hudSpr[3], 1);
        }
        break;
    case ITEMFLOW_DONE:
        TickDone();
        break;
    }
    frameCounter++;
    TickSprites(i);
    itemSelection->Update();
    if (itemGrid) {
        itemGrid->Update();
    }
    TickTimer();
    ItemDisplay_GetOrCreate()->Update();
    return nextSceneId;
}

/* Background sprite groups, the selection HUD, the icon pack and the roulette
 * grid, then the item display and the message window. */
void clFlowItem::Draw() {
    for (int i = 0; i < 2; i++) {
        if (bgSpr[i]) {
            bgSpr[i]->sprite->Draw();
        }
    }
    itemSelection->DrawItems();
    if (itemGrid) {
        itemGrid->DrawGrid();
    }
    ItemDisplay_GetOrCreate()->Draw();
    TimerDisp_GetOrCreate()->Draw();
}
