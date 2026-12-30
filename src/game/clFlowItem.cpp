#include "game/SpriteAnimIds.h"
#include "game/clFlowItem.h"
#include "game/clGame.h"
#include "game/DegToRad.h"
#include "game/types/SpriteAnimSample.h"
#include "game/types/clTimerDisp.h"
#include "game/GameIds.h"
#include "game/TextRenderer_Draw.h"
#include "game/TitleDisplay.h"
#include "game/sprite/Sprite.h"
#include "game/Rumble.h"
#include "game/ItemSelectState.h"
#include "game/SpriteAnimTraversal.h"
#include "game/types/operator_new.h"
#include "game/types/SpriteAnimHandle.h"
#include "game/types/ItemPicker.h"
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
#include "game/KeepWithin.h"
#include <dolphin/gx/GXEnum.h>
/* clFlowItem: the item select scene before a race (a clFlowProcess), with the
 * question whether to use the last three items again (LastItemsPrompt), the
 * item table (ItemSelectState) and the cursor in it (ItemPicker). Built with
 * -inline deferred,auto, which generates the functions last to first. */

/* The question before the item table: choose new items (selected 0) or use
 * the last ones again (1), which are shown on three cards. */
struct LastItemsPrompt {
    /* groups[]: the plate, the two answers, the last items' cards, the cursor. */
    enum Group { ASK_PLATE, ASK_NEW, ASK_LAST, ASK_CARD, ASK_CURSOR = ASK_CARD + 3, ASK_GROUPS };
    SpriteAnimHandle *groups[ASK_GROUPS];
    int handle;
    TextManager *texts[3][4];
    /* phase: OPEN brings the question in, CHOOSE moves the cursor, CLOSE plays the decision and ends in DONE (with done set). */
    enum Phase { PHASE_DONE = -1, PHASE_IDLE, PHASE_OPEN, PHASE_CHOOSE, PHASE_CLOSE };
    int selected, timer, phase;
    unsigned char done, automatic, pad5e[2];
    int itemIndices[3];
    int resources[3];
    LastItemsPrompt();
    ~LastItemsPrompt();
    void Update();
    void TickOpen();
    void FadeCards(float &alpha);
    void InitSprites();
    void InitializeItem(PlayerData *player, int *ids, int i);
    void PresentationParams();
    void SetTextAlpha(int alpha);
    void Draw();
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
/* Both tables hold unlock slots (kItemBaseIdTable's index), not item ids. */
const int g_lastItemFallbackIds[3] = {6, 1, 0};
extern const int g_itemGridIds[6][10] = {
    {6, 2, 1, 0, 11, 8, 10, 9, 13, 12},
    {7, 3, 4, 5, 22, 23, 44, 27, 43, 59},
    {42, 15, 30, 14, 41, 45, 19, 25, 29, 20},
    {38, 40, 39, 58, 28, 32, 21, 36, 26, 17},
    {24, 31, 35, 34, 33, 18, 37, 16, 47, 51},
    {46, 54, 48, 50, 53, 57, 55, 56, 49, 52},
};

static const float choiceX[11] = {102.0f, 144.0f, 185.0f, 227.0f, 269.0f, 310.0f, 352.0f, 394.0f,
    435.0f, 477.0f, 532.0f};
static const float choiceY[6] = {230.0f, 261.0f, 292.0f, 323.0f, 354.0f, 385.0f};
static const int choiceResources[3] = {RES_ITEM_TILE_NEW_N, RES_ITEM_TILE_NEW_E, RES_ITEM_TILE_NEW_W};

clTimerDisp *g_timerDisp;

// Sprite-group descriptors, in address order.
int sPickerIconId = SPR_ANI_ITEMICON_SEL_LOOP;
int sPickerCursorRId = SPR_ANI_ITEMSEL_CURSOL_R;
int sPickerCursorLId = SPR_ANI_ITEMSEL_CURSOL_L;
int sPickerInfoId = SPR_TAB_ITEMSEL_INFOBASE_B;
float sAskCursorFlipDeg = 180.0f;
int sAskPlateId = SPR_ANI_GREEN_PLATE02_START;
int sAskNewId = SPR_TAB_ITEMSEL_PACKSEL_SEL;
int sAskLastId = SPR_TAB_ITEMSEL_PACKSEL_NONSEL;
int sAskCard1Id = SPR_TAB_ITEMINFO_CARD;
int sAskCard2Id = SPR_TAB_ITEMINFO_CARD;
int sAskCard3Id = SPR_TAB_ITEMINFO_CARD;
int sAskCursorId = SPR_ANI_SP_CURSOL_LOOP;
int sSelectOpeningId = SPR_ANI_ITEMICON_BASE_START;
int sSelectArrowLId = SPR_ANI_DOWN_CURSOL;
int sSelectArrowRId = SPR_ANI_DOWN_CURSOL;
int sSelectMessageId = SPR_TAB_ITEMSEL_MSGBASE;
int sSelectFrameId = SPR_TAB_ITEMSEL_ICONBASE;
int sSelectPackId = SPR_TAB_ITEMSEL_PACK_STD;
int sSelectPick1Id = SPR_TAB_ITEMICON_SEL_STD;
int sSelectPick2Id = SPR_TAB_ITEMICON_SEL_STD;
int sSelectPick3Id = SPR_TAB_ITEMICON_SEL_STD;
int sHandleIconId = SPR_ANI_HANDLE_ROT;
int sPedalIconId = SPR_ANI_PEDAL_A;

inline LastItemsPrompt::~LastItemsPrompt() {
    int j;
    int i;
    for (j = 0; j < 3; j++) {
        for (i = 0; i < 4; i++) {
            SAFE_DELETE(texts[j][i]);
        }
    }
    for (i = 0; i < ASK_GROUPS; i++) {
        SAFE_DELETE(groups[i]);
    }
    SpriteHandle_Destroy(handle);
    ReleaseResource(RES_PLATE_GREEN);
    ReleaseResource(RES_ITEMSEL_USE_LAST);
}

static int GridItem(const int (*items)[10], int column, int row) {
    int character = g_characterId;
    KeepAtLeast(character, 0);
    if (character >= CHARA_COUNT) character = 0;
    if (column >= 10) return ItemUnlock_Get(character, row);
    return items[row][column];
}

/* Takes the item under the cursor for this slot. */
inline void ItemPicker::Pick(int slot, const int *resources) {
    PlayerData *playerData = &g_playerData;
    picked = 1;
    pickedFrames = 0;
    groups[CHOICE_ICON]->Reload(slot + SPR_ANI_ITEMICON_SEL_1_OK);
    short resource = Item_GetIconSprite(playerData->ResolveUnlockedIdByIndex(GridItem(g_itemGridIds, column, row)));
    groups[CHOICE_ICON]->SetAnimParamCached(resources[slot], resource);
    groups[CHOICE_ICON]->SetAnimParamCached(RES_ITEM_TILE_MIDORI_KOURA, resource);
    picks[slot][0] = column;
    picks[slot][1] = row;
    count = slot + 1;
    stillFrames = 0;
}

inline void ItemPicker::SeekOwned() {
    if (picked == 1) MoveCursor(1);
    while (true) {
        if (owned == 1) break;
        MoveCursor(1);
    }
}

inline void ItemPicker::PickNextOwned(int slot) {
    SeekOwned();
    Pick(slot, choiceResources);
    owned = 0;
}

inline int ItemSelectState::RecordPick(PlayerData *playerData,
                              const ItemPicker *choice, int &row, int &item) {
    int column = choice->column;
    row = choice->row;
    slots[slotIndex].col = column;
    slots[slotIndex].row = row;
    slots[slotIndex].item = GridItem(g_itemGridIds, column, row);
    item = Item_GetIconSprite(playerData->ResolveUnlockedIdByIndex(slots[slotIndex].item));
    return column;
}

/* The character's index in the order this screen's character sprites use
 * (RES_HEAD_MARIO + index). */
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
    SpriteHandle_SetVisible(sprites[SPRITE_HEAD], 1);
    SpriteHandle_SetVisible(sprites[SPRITE_OWN_ITEMS], 1);
    prompt->color = 0xffffff00 | alpha;
}

/* A pale blue sprite at 0.6 of its size, one screen width (640) to the left
 * of the screen's edge, at height *y. */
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

inline void LastItemsPrompt::PresentationParams() {
    if (groups[ASK_LAST]) {
        groups[ASK_LAST]->SetAnimParamCached(RES_ITEM_TILE_NEW_N, resources[0]);
        groups[ASK_LAST]->SetAnimParamCached(RES_ITEM_TILE_NEW_E, resources[1]);
        groups[ASK_LAST]->SetAnimParamCached(RES_ITEM_TILE_NEW_W, resources[2]);
        groups[ASK_LAST]->SetAnimParamCached(RES_ITEMSEL_CHOOSE_NEW, RES_ITEMSEL_USE_LAST);
    }
}

/* The first text of each row is red, the other three white. */
inline void LastItemsPrompt::SetTextAlpha(int alpha) {
    unsigned char bits = alpha;
    unsigned int color = 0xffffff00 | bits;
    unsigned int title = 0xe0202000 | bits;
    for (int i = 0; i < 3; i++) {
        texts[i][0]->color = title;
        for (int j = 1; j < 4; j++) {
            texts[i][j]->color = color;
        }
    }
}

/* Card i's item: the one used last time or, if it is an unlock the player no
 * longer has, the first of the fallback items that no card shows yet. */
inline void LastItemsPrompt::InitializeItem(PlayerData *player, int *ids, int i) {
    int id;
    unsigned char found;
    if (ItemUnlock_Contains(player->selected[i]) == 1) {
        int character = g_characterId;
        id = ItemUnlock_Get(character, ItemUnlock_FindColumn(player->selected[i]));
        if (player->unlockFlags[id] == 0) {
            int j;
            const int *fallback = g_lastItemFallbackIds;
            for (j = 0; j < 3; ++fallback, ++j) {
                int candidate = *fallback;
                found = 0;
                for (int k = 0; k < 3; ++k) {
                    if (candidate == ids[k]) {
                        found = 1;
                        break;
                    }
                }
                if (!found) {
                    id = g_lastItemFallbackIds[j];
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

inline unsigned char ItemPicker::IsPicked() {
    unsigned char occupied = 0;
    for (int i = 0; i < 2; i++) {
        if (picks[i][0] == column && picks[i][1] == row) {
            occupied = 1;
            break;
        }
    }
    return occupied;
}

/* Taken through this inline, not &g_playerData in place: in
 * ItemPicker::Update the plain address changes the code. */
static PlayerData *ChoicePlayerData() {
    PlayerData *player = &g_playerData;
    return player;
}

/* Steps to the next row whose item no other choice holds and shows its icon,
 * or the unknown tile while the item is still locked. */
int ItemPicker::AdvanceRow() {
    do {
        ++row;
        if (row >= 6) row = 0;
    } while (IsPicked() == 1);
    PlayerData *player = ChoicePlayerData();
    owned = player->unlockFlags[GridItem(g_itemGridIds, column, row)];
    int resource = (short)Item_GetIconSprite(
        player->ResolveUnlockedIdByIndex(GridItem(g_itemGridIds, column, row)));
    if (!owned) resource = RES_ITEM_TILE_UNKNOWN;
    groups[CHOICE_ICON]->SetAnimParamCached(this->shownTile, resource);
    groups[CHOICE_ICON]->sprite->SetLoop(1);
    this->shownTile = resource;
    return 1;
}

/* ------------------------------------------------------------------ */
/* clFlowItem: the item select scene that owns the selection.      */
/* ------------------------------------------------------------------ */

/* Not drawn any more once three items are picked. */
inline void ItemPicker::Draw() {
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

/* Draws the visible sprites, then the texts on the cards. */
inline void LastItemsPrompt::Draw() {
    int j;

    for (int i = 0; i < ASK_GROUPS; i++) {
        if (groups[i] && groups[i]->sprite->alpha > 0.0f) {
            groups[i]->sprite->Draw();
        }
    }
    TextRenderer *text = TextRenderer::GetInstance();
    for (j = 0; j < 3; j++) {
        for (int k = 0; k < 4; k++) {
            if (texts[j][k]) {
                text->Draw(texts[j][k], 6);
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
    picker->Draw();
}

/* Starts the item table sliding in. */
void ItemSelectState::Begin() {
    SpriteGroup_CreateOrInit(&groups[SELECT_OPENING], &sSelectOpeningId, 0, 322.0f, 290.0f);
    groups[SELECT_OPENING]->sprite->layer = 5;
    phaseFrames = 0;
    phase = PHASE_SLIDE_IN;
}

inline void ItemSelectState::Ready() {
    SpriteHandle_SetVisible(sprites[SPRITE_DIM], 1);
    phaseFrames = 0;
    phase = ItemSelectState::PHASE_DIM_IN;
}

/* Function definitions in reverse address order: under -inline deferred
 * the compiler generates them last to first. */

/* ItemPicker's constructor, the file's last function in the binary and so
 * its first definition: besides the fields it loads the two texts of every
 * item the player has unlocked. */
static int ChoiceCharacter() {
    int character = g_characterId;
    KeepAtLeast(character, 0);
    if (character >= CHARA_COUNT) character = 0;
    return character;
}

/* Starts with nothing chosen and loads the descriptions of the unlocked
 * items. */
ItemPicker::ItemPicker() {
    stillFrames = 0;
    pickedFrames = 0;
    row = 0;
    column = 0;
    active = 0;
    picked = 0;
    owned = 1;
    shownTile = RES_ITEM_TILE_MIDORI_KOURA;
    count = 0;
    for (int i = 0; i < 4; i++) {
        groups[i] = 0;
    }
    for (int i = 0; i < 3; i++) {
        picks[i][0] = -1;
        picks[i][1] = -1;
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

/* Frames without a move before the info panel shows, and of its fade. */
enum { INFO_DELAY = 40, INFO_FADE = 5 };

/* The item's name and description fade in over 5 frames. */
inline void ItemPicker::FadeInfo() {
    if (stillFrames >= INFO_DELAY + INFO_FADE) stillFrames = INFO_DELAY + INFO_FADE;
    float fade = (stillFrames - 40.0f) / 5.0f;
    groups[CHOICE_INFO]->sprite->alpha = fade;
    int alpha = 255.0f * fade;
    unsigned int color = 0xffffff00 | (alpha & 0xff);
    for (int k = 0; k < 4; k++) text[k]->color = color;
    text[0]->color = 0xe0202000 | (alpha & 0xff);
}

/* The info panel goes above or below the grid, away from the cursor, and
 * starts clear again. */
inline void ItemPicker::MoveInfo() {
    if (row > 2) groups[CHOICE_INFO]->Reload(SPR_TAB_ITEMSEL_INFOBASE_T);
    else groups[CHOICE_INFO]->Reload(SPR_TAB_ITEMSEL_INFOBASE_B);
    stillFrames = 0;
    groups[CHOICE_INFO]->sprite->alpha = 0.0f;
    for (int k = 0; k < 4; k++) text[k]->color = 0xffffff00;
}

/* On to the next item: a new number in the cursor, one tile to the right. */
inline void ItemPicker::NextItem(int &horizontal) {
    horizontal = 1;
    groups[CHOICE_ICON]->Reload(SPR_ANI_ITEMICON_SEL_LOOP);
    groups[CHOICE_ICON]->sprite->SetLoop(1);
    groups[CHOICE_ICON]->SetAnimParamCached(RES_ITEMSEL_SLOT_1, count + RES_ITEMSEL_SLOT_1);
    shownTile = RES_ITEM_TILE_MIDORI_KOURA;
    picked = 0;
}

/* Moves the cursor (15 frames after a pick it goes on to the next item) and,
 * 40 frames after the last move, fades in the item's name and description. */
void ItemPicker::Update() {
    if (!active) return;
    if (count >= 3) return;
    int horizontal = 0;
    int vertical = 0;
    if (picked) {
        if (++pickedFrames == 15) {
            NextItem(horizontal);
        }
        stillFrames = 0;
    } else {
        clMenuInput *input = teSingleton<clMenuInput>::GetInstance();
        horizontal = input->dir;
        if (input->command == MENUCMD_CANCEL) {
            vertical = AdvanceRow();
        }
        if (horizontal + vertical) UiSE_CursorMove();
    }
    MoveCursor(horizontal);
    if (owned == 1) {
        if (++stillFrames >= INFO_DELAY) {
            if (stillFrames == INFO_DELAY) {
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
 * IsPicked helper): with it the function has 31 statements, one more
 * than automatic inlining takes, so its callers call it as the target does
 * (docs/thread_tips.md, the 30 statement rule). */
void ItemPicker::MoveCursor(int step) {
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
                if (picks[i][0] == column && picks[i][1] == row) {
                    occupied = 1;
                    break;
                }
            }
        } while (occupied == 1);
        owned = player->unlockFlags[GridItem(g_itemGridIds, column, row)];
        int resource = (short)Item_GetIconSprite(player->ResolveUnlockedIdByIndex(GridItem(g_itemGridIds, column, row)));
        if (!owned) resource = RES_ITEM_TILE_UNKNOWN;
        groups[CHOICE_ICON]->SetAnimParamCached(this->shownTile, resource);
        groups[CHOICE_ICON]->sprite->SetLoop(1);
        this->shownTile = resource;
    }
}

/* Makes the plate and the card texts, both hidden, and looks up the last
 * items. */
LastItemsPrompt::LastItemsPrompt() {
    selected = 0;
    phase = PHASE_IDLE;
    done = 0;
    automatic = 0;
    groups[ASK_PLATE] = 0;
    groups[ASK_NEW] = 0;
    groups[ASK_LAST] = 0;
    groups[ASK_CARD] = 0;
    groups[ASK_CARD + 1] = 0;
    groups[ASK_CARD + 2] = 0;
    groups[ASK_CURSOR] = 0;
    PreloadResource(RES_PLATE_GREEN);
    PreloadResource(RES_ITEMSEL_USE_LAST);
    ResCtrl resource;
    resource.resId = RES_PLATE_GREEN;
    resource.centered = 1;
    resource.x = 320.0f;
    resource.y = 150.0f;
    resource.z = 1.0f;
    handle = resource.CreateHandle(6);
    SpriteHandle_SetVisible(handle, 0);
    SpriteHandle_RecomputeCull(handle);

    for (int row = 0; row < 3; ++row) {
        for (int col = 0; col < 4; ++col) {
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

/* The plate opens and the two answers show on frame 5 (the fade is an integer
 * division, so it is 0 or 1), then the cursor on frame 15. */
inline void LastItemsPrompt::TickOpen() {
    if (timer == 6) {
        groups[ASK_PLATE]->Flush();
        SpriteHandle_SetVisible(handle, 1);
    }
    if (timer < 6) {
        float alpha = (float)((timer - 2) / 3);
        KeepAtLeast(alpha, 0.0f);
        groups[ASK_NEW]->sprite->alpha = alpha;
        groups[ASK_LAST]->sprite->alpha = alpha;
    }
    if (timer >= 15) {
        groups[ASK_CURSOR]->sprite->alpha = 1.0f;
        phase = LastItemsPrompt::PHASE_CHOOSE;
    }
}

/* The cards of the last items show only while the last items are chosen. */
inline void LastItemsPrompt::FadeCards(float &alpha) {
    if (selected == 0) {
        Float_StepDown(&alpha, 0.1f, 0.0f);
    } else {
        alpha += 0.1f;
        if (alpha > 1.0f) alpha = 1.0f;
    }
}

/* One frame: the phases, then the animation of all sprites. With `automatic`
 * (time over) the last items are taken without a choice. */
void LastItemsPrompt::Update() {
    clMenuInput *input = teSingleton<clMenuInput>::GetInstance();
    switch (phase) {
    case LastItemsPrompt::PHASE_IDLE: break;
    case LastItemsPrompt::PHASE_OPEN:
        TickOpen();
        break;
    case LastItemsPrompt::PHASE_CHOOSE: {
        float alpha = groups[ASK_CARD]->sprite->alpha;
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
            KeepWithin(selected, 0, 1);
            if (previous != selected) UiSE_SelectChange();
            int other = (~selected) & 1;
            groups[ASK_NEW + selected]->Reload(SPR_TAB_ITEMSEL_PACKSEL_SEL);
            groups[ASK_NEW + other]->Reload(SPR_TAB_ITEMSEL_PACKSEL_NONSEL);
            groups[ASK_NEW + selected]->sprite->SetScale(1.0f);
            groups[ASK_NEW + other]->sprite->SetScale(0.8f);
            PresentationParams();
            if (selected == 0) groups[ASK_CURSOR]->sprite->rot = 0.0f;
            else groups[ASK_CURSOR]->sprite->rot = MTXDegToRad(sAskCursorFlipDeg);
        }
        FadeCards(alpha);
        if (!automatic) {
            for (int i = ASK_CARD; i < ASK_CARD + 3; i++) {
                groups[i]->sprite->alpha = alpha;
            }
            SetTextAlpha(textAlpha);
        }
        if (input->command == MENUCMD_DECIDE || automatic == 1) {
            UiSE_Decide2();
            groups[ASK_NEW + selected]->Reload(SPR_ANI_ITEMSEL_PACKSEL_OK);
            if (selected == 1) PresentationParams();
            timer = 0;
            phase = LastItemsPrompt::PHASE_CLOSE;
        }
        break;
    }
    case LastItemsPrompt::PHASE_CLOSE:
        if (timer >= 7 && timer <= 15 && selected == 1) {
            float perFrame = 0.125f;
            int alpha = (int)(255.0f * (1.0f - (timer - 7) * perFrame));
            unsigned char current = texts[0][0]->color;
            if ((unsigned char)alpha > current) alpha = current;
            SetTextAlpha(alpha);
        }
        if (timer == 15) {
            groups[ASK_PLATE]->Reload(SPR_ANI_GREEN_PLATE02_END);
            PresentationParams();
            SpriteHandle_SetVisible(handle, 0);
        }
        if (timer == 22) {
            for (int k = 0; k < ASK_GROUPS; k++) groups[k]->sprite->alpha = 0.0f;
            SpriteHandle_SetVisible(handle, 0);
            done = 1;
            phase = LastItemsPrompt::PHASE_DONE;
        }
        break;
    }
    timer++;
    for (int i = 0; i < ASK_GROUPS; i++) {
        if (groups[i]) groups[i]->sprite->AdvanceAnim(0.0165f);
    }
    SpriteHandle_RecomputeCull(handle);
}

/* Makes the plate, the two answers, the three cards with their icon, name and
 * description, and the cursor. The cards start out transparent. */
void LastItemsPrompt::InitSprites() {
    SpriteGroup_CreateOrInit(&groups[ASK_PLATE], &sAskPlateId, 0, 320.0f, 150.0f);
    SpriteGroup_CreateOrInit(&groups[ASK_NEW], &sAskNewId, 0, 210.0f, 148.0f);
    SpriteGroup_CreateOrInit(&groups[ASK_LAST], &sAskLastId, 0, 430.0f, 148.0f);
    SpriteGroup_CreateOrInit(&groups[ASK_CARD], &sAskCard1Id, 0, 117.0f, 326.0f);
    SpriteGroup_CreateOrInit(&groups[ASK_CARD + 1], &sAskCard2Id, 0, 320.0f, 326.0f);
    SpriteGroup_CreateOrInit(&groups[ASK_CARD + 2], &sAskCard3Id, 0, 522.0f, 326.0f);
    SpriteGroup_CreateOrInit(&groups[ASK_CURSOR], &sAskCursorId, 1, 310.0f, 163.0f);
    for (int k = 0; k < ASK_GROUPS; k++) groups[k]->sprite->layer = 6;
    groups[ASK_LAST]->sprite->SetScale(0.8f);
    groups[ASK_CURSOR]->sprite->SetScale(0.6f);
    groups[ASK_CARD]->SetAnimParamCached(RES_ITEM_TILE_MIDORI_KOURA, resources[0]);
    groups[ASK_CARD + 1]->SetAnimParamCached(RES_ITEM_TILE_MIDORI_KOURA, resources[1]);
    groups[ASK_CARD + 2]->SetAnimParamCached(RES_ITEM_TILE_MIDORI_KOURA, resources[2]);
    PlayerData *player = &g_playerData;
    for (int i = 0; i < 3; i++) {
        SpriteAnimSample pos;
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
    phase = LastItemsPrompt::PHASE_OPEN;
}

/* The panel and the head of the player's character. */
inline void ItemSelectState::CreatePanel(ResCtrl &plate) {
    plate.resId = RES_ITEMSEL_PANEL;
    plate.centered = 1;
    plate.x = 322.0f;
    plate.y = 290.0f;
    plate.z = 1.0f;
    sprites[SPRITE_PANEL] = plate.CreateHandle(5);
    plate.Clear();
    plate.resId = CharacterOrder(g_characterId) + RES_HEAD_MARIO;
    plate.centered = 1;
    plate.x = 532.0f;
    plate.y = 186.0f;
    plate.z = 1.0f;
    sprites[SPRITE_HEAD] = plate.CreateHandle(6);
}

/* The line that asks for three items, transparent at first. */
inline void ItemSelectState::CreatePrompt() {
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
}

/* The bar over the cursor's row and the heading of the own items. */
inline void ItemSelectState::CreateBar(ResCtrl &plate) {
    plate.Clear();
    plate.blendMode = GX_BM_BLEND;
    plate.blendSrc = GX_BL_ONE;
    plate.blendDst = GX_BL_ONE;
    plate.resId = RES_ITEMSEL_BAR;
    plate.centered = 1;
    plate.x = 320.0f;
    plate.y = 230.0f;
    plate.z = 1.0f;
    plate.scaleX = 1.1f;
    plate.scaleY = 1.0f;
    sprites[SPRITE_BAR] = plate.CreateHandle(6);
    plate.Clear();
    plate.resId = RES_ITEMSEL_OWN_ITEMS;
    plate.centered = 1;
    plate.x = 532.0f;
    plate.y = 207.0f;
    plate.z = 1.0f;
    sprites[SPRITE_OWN_ITEMS] = plate.CreateHandle(6);
}

/* Makes the panel, the table of 6 x 11 item tiles (unknown until owned), the
 * character's head and the dimming sprite, all hidden. */
ItemSelectState::ItemSelectState() {
    picker = 0;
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
    ResCtrl plate;
    CreatePanel(plate);
    for (int i = 0; i < SPRITE_COUNT; i++) {
        SpriteHandle_SetVisible(sprites[i], 0);
        SpriteHandle_RecomputeCull(sprites[i]);
    }
    CreatePrompt();
    PlayerData *player = &g_playerData;
    for (int row = 0; row < 6; row++) {
        for (int col = 0; col < 11; col++) {
            int idx = row * 11 + col;
            unsigned int resource = RES_ITEM_TILE_UNKNOWN;
            int index = GridItem(g_itemGridIds, col, row);
            if (player->unlockFlags[index] == 1) resource = Item_GetIconSprite(player->ResolveUnlockedIdByIndex(index));
            itemSprites[idx] = MakeCell(resource, &choiceY[row]);
        }
    }
    CreateBar(plate);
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
        SpriteHandle_SetVisible(sprites[SPRITE_DIM], 0);
        SpriteHandle_RecomputeCull(sprites[SPRITE_DIM]);
        picker = new ItemPicker;
    }
}

/* The slots are read through the pointer, so the first item is loaded again
 * for the first ResolveUnlockedIdByIndex call, as in the target. */
static void StoreSelection(PlayerData *player, const ItemSelectState::Slot *slot) {
    for (int i = 0; i < 3; i++) player->selected[i] = slot[i].item;
}

/* Stores the three chosen items in the player data and as the round's
 * choices, then deletes the groups, icons and sprites. */
ItemSelectState::~ItemSelectState() {
    PlayerData *player = &g_playerData;
    StoreSelection(player, slots);
    g_roundItemChoices[0] = g_playerData.ResolveUnlockedIdByIndex(slots[0].item);
    g_roundItemChoices[1] = g_playerData.ResolveUnlockedIdByIndex(slots[1].item);
    g_roundItemChoices[2] = g_playerData.ResolveUnlockedIdByIndex(slots[2].item);
    if (picker) {
        delete picker;
        picker = 0;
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

/* The arrows beside the grid follow the chosen row. */
inline void ItemSelectState::MoveArrows() {
    if (groups[SELECT_ARROW_L]) {
        groups[SELECT_ARROW_L]->sprite->y = 30.0f * picker->row + 245.0f;
        groups[SELECT_ARROW_R]->sprite->y = 30.0f * picker->row + 245.0f;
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
        if (phaseFrames >= 8 && phaseFrames <= 15) {
            float fade = (phaseFrames - 8) / 7.0f;
            KeepAtLeast(fade, 0.0f);
            ApplyFade(fade);
        }
        if (phaseFrames < 25) {
            for (row = 0; row < 6; ++row) {
                float y = choiceY[row];
                for (i = 0; i < 11; ++i) {
                    int offset = 8 - (phaseFrames - (row + i));
                    KeepAtMost(offset, 8);
                    KeepAtLeast(offset, 0);
                    SpriteHandle_SetPos(itemSprites[row * 11 + i],
                        SlideX(offset, choiceX[i]), y);
                }
            }
        }
        if (phaseFrames >= 15) {
            SAFE_DELETE(groups[SELECT_OPENING]);
            SpriteHandle_SetVisible(sprites[SPRITE_PANEL], 1);
        }
        if (phaseFrames >= 25) {
            shownFlag = 1;
            phase = ItemSelectState::PHASE_WAIT;
        }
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
            SpriteHandle_SetVisible(sprites[SPRITE_DIM], 0);
        }
        SetSpriteAlpha(sprites[SPRITE_DIM], fadeAlpha);
        break;
    case ItemSelectState::PHASE_PICK: {
        if (input->command == MENUCMD_DECIDE && picker->picked == 0 && picker->owned == 1) {
            i = picker->GetColumn();
            row = picker->row;
            slots[slotIndex].col = i;
            slots[slotIndex].row = row;
            slots[slotIndex].item = GridItem(g_itemGridIds, i, row);
            picker->Pick(slotIndex, choiceResources);
            int item = Item_GetIconSprite(playerData->ResolveUnlockedIdByIndex(slots[slotIndex].item));
            groups[SELECT_PICK + slotIndex]->SetAnimParamCached(RES_ITEM_TILE_MIDORI_KOURA, item);
            Sprite *sprite = groups[SELECT_PICK + slotIndex]->sprite;
            sprite->SetPos(choiceX[i], choiceY[row]);
            SpriteHandle_SetVisible(itemSprites[row * 11 + i], 0);
            groups[SELECT_PACK]->SetAnimParamCached(NewTile(slotIndex), item);
            ++slotIndex;
            if (slotIndex > 2) UiSE_Decide();
            UiSE_KeyPress();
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
    picker->Update();
    MoveArrows();
    SpriteHandle_SetPos(sprites[SPRITE_BAR], 320.0f, choiceY[picker->row]);
    for (int i = 0; i < SELECT_GROUPS; ++i) {
        if (groups[i]) groups[i]->sprite->AdvanceAnim(0.0165f);
    }
    for (int i = 0; i < 66; ++i)
        SpriteHandle_RecomputeCull(itemSprites[i]);
    for (int i = 0; i < SPRITE_COUNT; ++i)
        SpriteHandle_RecomputeCull(sprites[i]);
}

inline void ItemPicker::InitTexts() {
    for (int i = 0; i < 4; ++i) {
        text[i] = new TextManager;
        text[i]->SetTexture("");
        text[i]->advance = -1.0f;
        text[i]->ApplyAlign();
    }
}

/* Makes the sprites and texts of the choice; for a player with the gold shell
 * the cursor starts on its icon. */
inline void ItemPicker::Init() {
    SpriteGroup_CreateOrInit(&groups[CHOICE_ICON], &sPickerIconId, 1, 0.0f, 0.0f);
    SpriteGroup_CreateOrInit(&groups[CHOICE_CURSOR_R], &sPickerCursorRId, 1, 0.0f, 0.0f);
    SpriteGroup_CreateOrInit(&groups[CHOICE_CURSOR_L], &sPickerCursorLId, 1, 0.0f, 0.0f);
    SpriteGroup_CreateOrInit(&groups[CHOICE_INFO], &sPickerInfoId, 0, -640.0f, -480.0f);
    for (int i = CHOICE_ICON; i <= CHOICE_CURSOR_L; i++) {
        groups[i]->sprite->layer = 6;
    }
    groups[CHOICE_INFO]->sprite->layer = 6;
    if (g_playerData.HasItem(ITEM_GOLD_KOURA) == 1) {
        groups[CHOICE_ICON]->SetAnimParamCached(RES_ITEM_TILE_MIDORI_KOURA, RES_ITEM_TILE_GOLD_KOURA);
        shownTile = RES_ITEM_TILE_GOLD_KOURA;
    }
    groups[CHOICE_INFO]->sprite->alpha = 0.0f;
    InitTexts();
    stillFrames = 0;
    active = 1;
}

/* Opens the choice: the row's arrows and bar, the chooser's cursor and texts,
 * the message, the character's frame and the three picks. */
void ItemSelectState::InitSprites() {
    SpriteGroup_CreateOrInit(&groups[SELECT_ARROW_L], &sSelectArrowLId, 1, 55.0f, 245.0f);
    SpriteGroup_CreateOrInit(&groups[SELECT_ARROW_R], &sSelectArrowRId, 1, 583.0f, 245.0f);
    groups[SELECT_ARROW_L]->sprite->layer = 6;
    groups[SELECT_ARROW_R]->sprite->layer = 6;
    SetSpriteAlpha(sprites[SPRITE_BAR], 255);
    SpriteHandle_SetVisible(sprites[SPRITE_BAR], 1);
    picker->Init();
    phaseFrames = 0;
    phase = ItemSelectState::PHASE_DIM_OUT;
    SpriteGroup_CreateOrInit(&groups[SELECT_MESSAGE], &sSelectMessageId, 0, 0.0f, 192.0f);
    SpriteGroup_CreateOrInit(&groups[SELECT_FRAME], &sSelectFrameId, 0, 532.0f, 306.0f);
    SpriteGroup_CreateOrInit(&groups[SELECT_PACK], &sSelectPackId, 0, 316.0f, 118.0f);
    SpriteGroup_CreateOrInit(&groups[SELECT_PICK], &sSelectPick1Id, 0, -640.0f, -480.0f);
    SpriteGroup_CreateOrInit(&groups[SELECT_PICK + 1], &sSelectPick2Id, 0, -640.0f, -480.0f);
    SpriteGroup_CreateOrInit(&groups[SELECT_PICK + 2], &sSelectPick3Id, 0, -640.0f, -480.0f);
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
        GetPicker()->PickNextOwned(slotIndex);
        int row, item;
        int column = RecordPick(playerData, picker, row, item);
        groups[SELECT_PICK + slotIndex]->SetAnimParamCached(RES_ITEM_TILE_MIDORI_KOURA, item);
        groups[SELECT_PICK + slotIndex]->sprite->SetPos(choiceX[column], choiceY[row]);
        SpriteHandle_SetVisible(itemSprites[row * 11 + column], 0);
        groups[SELECT_PACK]->SetAnimParamCached(NewTile(slotIndex), item);
        ++slotIndex;
    }
}

/* Makes desc a clear black sheet over the whole screen. */
static inline void FillScreenBlack(ResCtrl &desc) {
    desc.FillScreen();
    for (int k = 0; k < 4; k++) desc.colors[k] = 0;
}

/* The new-expressions carry the DELETEPOINTER guards, the ResCtrl local the
 * DESTROYLOCAL region, the ctor body the DESTROYBASE region. */
clFlowItem::clFlowItem() {
    frameCounter = 0;
    subState = ITEMFLOW_BEGIN;
    timeLeft = -1.0f;
    nextSceneId = -1;
    lastItems = 0;
    itemSelection = 0;
    controlSpr[CONTROL_PEDAL] = 0;
    controlSpr[CONTROL_HANDLE] = 0;
    itemSelection = new ItemSelectState;
    lastItems = new LastItemsPrompt;
    SetSyncTarget(FLOW_ITEM + 1);
    MenuInput_Enable();
    InitBGM();
    SetupBgSprites(1);
    SpriteGroup_CreateOrInit(&controlSpr[CONTROL_HANDLE], &sHandleIconId, 1, 193.0f, 450.0f);
    SpriteGroup_CreateOrInit(&controlSpr[CONTROL_PEDAL], &sPedalIconId, 1, 346.0f, 454.0f);
    controlSpr[CONTROL_HANDLE]->sprite->layer = 6;
    controlSpr[CONTROL_PEDAL]->sprite->layer = 6;
    ResCtrl desc;
    desc.resId = RES_JOU_CAPTION_SELECT;
    desc.Show(244.0f, 450.0f);
    hudSpr[HUD_SELECT] = desc.CreateHandle(6);
    desc.Clear();
    desc.resId = RES_JOU_CAPTION_OK;
    desc.Show(400.0f, 450.0f);
    hudSpr[HUD_OK] = desc.CreateHandle(6);
    desc.Clear();
    FillScreenBlack(desc);
    hudSpr[HUD_BLACK] = desc.CreateHandle(5);
    SpriteHandle_SetVisible(hudSpr[HUD_BLACK], 0);
    SpriteHandle_RecomputeCull(hudSpr[HUD_BLACK]);
    desc.Clear();
    FillScreenBlack(desc);
    hudSpr[HUD_FADE] = desc.CreateHandle(7);
    SpriteHandle_SetVisible(hudSpr[HUD_FADE], 0);
    SpriteHandle_RecomputeCull(hudSpr[HUD_FADE]);
    TimerDisp_GetOrCreate();
    TimerDisp_GetOrCreate()->prio = 6;
    TitleDisplay_GetOrCreate();
    TitleDisplay_GetOrCreate()->Start(RES_TITLE_ITEM_SELECT);
    InitRumbleController(1);
}

/* Takes the clock and the title down and deletes every sprite. The selection is
 * deleted through its out-of-line dtor (one beq); the grid's inline dtor
 * expands in place, and its null check pairs with the guard (double beq on one
 * cr0). */
clFlowItem::~clFlowItem() {
    DestroyRumbleController();
    TimerDisp_GetOrCreate()->prio = 4;
    TimerDisp_Destroy();
    TitleDisplay_Destroy();
    for (int i = 0; i < 2; i++) {
        SAFE_DELETE(controlSpr[i]);
    }
    SAFE_DELETE(itemSelection);
    SAFE_DELETE(lastItems);
    for (int i = 0; i < HUD_SPRITES; i++) {
        SpriteHandle_Destroy(hudSpr[i]);
    }
    SpriteHandle_ResetAll();
}

/* Opens the item table for picking, with 30 seconds on the clock. */
static inline void OpenSelection(ItemSelectState *selection, float &timeLeft) {
    selection->InitSprites();
    timeLeft = 30.0f;
    SetRumbleOutput(1, 1);
}

/* The clock runs; at the end it is set to -1, which hides it. */
inline void clFlowItem::TickTimer() {
    if (timeLeft > 0.0f) {
        timeLeft -= 1.0f / 60.0f;
        if (timeLeft < 0.0f) {
            timeLeft = -1.0f;
        }
        TimerDisp_GetOrCreate()->SetTime(timeLeft);
    }
}

/* The screen fades to black in 40 frames, then the next scene is set. */
inline void clFlowItem::TickDone() {
    StopRumble();
    timeLeft = -1.0f;
    TimerDisp_GetOrCreate()->SetTime(-1.0f);
    SetSpriteAlpha(hudSpr[HUD_FADE], 255.0f * ((float)frameCounter / 40.0f));
    if (frameCounter >= 40) {
        if (g_gameMode == GAMEMODE_VS) {
            nextSceneId = FLOW_BT_PLEASE;
        } else {
            nextSceneId = FLOW_GP_PLEASE;
        }
        SpriteHandle_SetVisible(hudSpr[HUD_SELECT], 0);
        SpriteHandle_SetVisible(hudSpr[HUD_OK], 0);
    }
}

/* One frame: the rumble, the scene's steps (ItemFlowStep), then the sprites,
 * the question or the table, and the clock. Returns the next scene id (-1 =
 * stay). */
int clFlowItem::Update() {
    PlayerData *player = &g_playerData;
    int alpha;
    int decided;
    unsigned char ok;
    int id;

    if (teSingleton<clMenuInput>::GetInstance()->command == MENUCMD_DECIDE) {
        SetRumbleMode(0, RUMBLE_FLASH, 1);
    }
    if (teSingleton<clMenuInput>::GetInstance()->command == MENUCMD_CANCEL && subState == ITEMFLOW_SELECT) {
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
            SpriteHandle_SetVisible(hudSpr[HUD_SELECT], 1);
            SpriteHandle_SetVisible(hudSpr[HUD_OK], 1);
            unsigned char alpha = 255.0f * ((float)frameCounter / 10.0f);
            SetSpriteAlpha(hudSpr[HUD_SELECT], alpha);
            SetSpriteAlpha(hudSpr[HUD_OK], alpha);
        }
        if (itemSelection->shownFlag == 1) {
            for (int i = 0; i < 3; i++) {
                id = player->ResolveUnlockedIdByIndex(player->selected[0]);
                ok = player->HasItem(id);
                if (ok == 0) {
                    break;
                }
            }
            if (ok == 0) {
                subState = ITEMFLOW_SELECT;
                OpenSelection(itemSelection, timeLeft);
            } else {
                subState = ITEMFLOW_ASK_LAST;
                lastItems->InitSprites();
                itemSelection->Ready();
                timeLeft = 10.0f;
            }
            SetRumbleOutput(0, 1);
        }
        break;
    case ITEMFLOW_ASK_LAST:
        decided = lastItems->selected;
        if (timeLeft <= 0.0f) {
            decided = 1;
            lastItems->automatic = 1;
        }
        if (lastItems->done == 1) {
            if (decided == 0) {
                subState = ITEMFLOW_SELECT;
                OpenSelection(itemSelection, timeLeft);
            } else {
                subState = ITEMFLOW_DONE;
                frameCounter = 0;
                SpriteHandle_SetVisible(hudSpr[HUD_FADE], 1);
                for (int j = 0; j < 3; j++) {
                    itemSelection->slots[j].item = lastItems->itemIndices[j];
                }
            }
            SAFE_DELETE(lastItems);
        }
        break;
    case ITEMFLOW_SELECT:
        if (timeLeft <= 0.0f) {
            itemSelection->FillRemainingSlots();
        }
        if (itemSelection->doneFlag == 1) {
            subState = ITEMFLOW_DONE;
            frameCounter = 0;
            SpriteHandle_SetVisible(hudSpr[HUD_FADE], 1);
        }
        break;
    case ITEMFLOW_DONE:
        TickDone();
        break;
    }
    frameCounter++;
    for (int i = 0; i < 2; i++) {
        if (controlSpr[i]) {
            controlSpr[i]->sprite->AdvanceAnim(0.0165f);
        }
    }
    for (int i = 0; i < HUD_SPRITES; i++) {
        SpriteHandle_RecomputeCull(hudSpr[i]);
    }
    itemSelection->Update();
    if (lastItems) {
        lastItems->Update();
    }
    TickTimer();
    TitleDisplay_GetOrCreate()->Update();
    return nextSceneId;
}

/* The handle and pedal icons, the item table, the question over it, then the
 * title and the clock. */
void clFlowItem::Draw() {
    for (int i = 0; i < 2; i++) {
        if (controlSpr[i]) {
            controlSpr[i]->sprite->Draw();
        }
    }
    itemSelection->DrawItems();
    if (lastItems) {
        lastItems->Draw();
    }
    TitleDisplay_GetOrCreate()->Draw();
    TimerDisp_GetOrCreate()->Draw();
}
