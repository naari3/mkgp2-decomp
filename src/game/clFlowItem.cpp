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
   ItemSelect_Update and the ItemSelectState ctor only match with the data owned
   here. */
#include "game/types/clTimerDisp.h"
#include "game/SpriteAnimParamBlock.h"
#include "game/GameIds.h"
#include "game/TextRenderer_Draw.h"
#include "game/ItemDisplay.h"
#include "game/sprite/Sprite.h"
#include "game/Rumble.h"
#include "game/types/size_t.h"
#ifdef __MWERKS__
#include "libc/stddef.h"
#endif
#include "game/singleton.h"
#include "game/ItemSelectState.h"
#include "game/SpriteAnimTraversal_private.h"

void operator delete(void *) throw();

#include "game/types/Sprite.h"
#define SPRITE_HANDLE_OUTLINE
#include "game/SpriteAnimHandle_private.h"
#include "game/types/RefillChoice.h"
struct ItemGridState {
    SpriteAnimHandle *groups[7];
    int handle;
    TextManager *texts[3][4];
    int selected, timer, phase;
    unsigned char done, automatic, pad5e[2];
    int itemIndices[3];
    int resources[3];
    ItemGridState();
    ~ItemGridState();
};
#include "game/types/ResCtrl.h"
#include "game/types/PlayerData.h"
#include "game/types/InputState.h"
#include "game/types/clTimerDisp.h"

extern "C" {
// Shared item-selection palette and default item IDs.
const int ItemSelectState_rodata_803DC0C0[15][3] = {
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
}
static const float choiceX[11] = {102.0f, 144.0f, 185.0f, 227.0f, 269.0f, 310.0f, 352.0f, 394.0f, 435.0f, 477.0f, 532.0f};
static const float choiceY[6] = {230.0f, 261.0f, 292.0f, 323.0f, 354.0f, 385.0f};
static const int choiceResources[3] = {0x1424, 0x1423, 0x1425};

extern "C" {
extern PlayerData g_playerData;
/* s32 (long) in the original: the conversion into the int local gives
 * RefillItem a fresh read that keeps the selection stores in order. */
extern long g_characterId;
extern unsigned char g_roundItemChoices[3];
extern InputState *g_pInputState;
clTimerDisp *g_flowCardFader;
#include "game/ItemTables.h"
unsigned char ItemUnlock_Contains(int);
int ItemUnlock_FindColumn(int);
int PlayerData_ResolveUnlockedIdByIndex(PlayerData *, int);

void SpriteGroup_CreateOrInit(void *, const void *, int, float, float);
unsigned char PreloadResource(int);
void ResCtrl_Clear(ResCtrl *);
unsigned int SpriteHandle_CreateDefault(ResCtrl *, int);
void SpriteHandle_SetActiveFlag(int, int);
void SpriteHandle_SetCornerAlpha(int, int);
void SpriteHandle_RecomputeCull(int);
void SpriteHandle_Destroy(unsigned int);
void SpriteHandle_SetPos(int, float, float);
int ReleaseResource(int);
unsigned char PlayerData_HasItem(PlayerData *, int, int);
#include "game/BootDispatcher.h"
void UiSE_Decide();
void UiSE_KeyPress();
#include "game/UISeHelpers.h"
#include "game/TimerDisp.h"
// Sprite-group descriptors (.sdata 0x806D0728..0x806D0784), in address order.
int sRefillChoiceGroup1Id = 81;
int sRefillChoiceGroup2Id = 88;
int sRefillChoiceGroup3Id = 87;
int sRefillChoiceGroup0Id = 419;
float sGridCursorFlipDeg = 180.0f;
int sItemGridGroup0Id = 73;
int sItemGridGroup1Id = 424;
int sItemGridGroup2Id = 423;
int sItemGridGroup3Id = 415;
int sItemGridGroup4Id = 415;
int sItemGridGroup5Id = 415;
int sItemGridGroup6Id = 156;
int sFlowItemSelGroup0Id = 77;
int sItemSelectGroup8Id = 63;
int sItemSelectGroup7Id = 63;
int sItemSelectGroup1Id = 421;
int sItemSelectGroup2Id = 417;
int sItemSelectGroup6Id = 425;
int sItemSelectGroup3Id = 414;
int sItemSelectGroup4Id = 414;
int sItemSelectGroup5Id = 414;
int sFlowItemBg1Id = 74;
int sFlowItemBg0Id = 116;
}

inline ItemGridState::~ItemGridState() {
    int j;
    int i;
    for (j = 0; j < 3; j++) {
        for (i = 0; i < 4; i++) {
            if (this->texts[j][i]) {
                delete this->texts[j][i];
                this->texts[j][i] = 0;
            }
        }
    }
    for (i = 0; i < 7; i++) {
        if (this->groups[i]) {
            delete this->groups[i];
            this->groups[i] = 0;
        }
    }
    SpriteHandle_Destroy(this->handle);
    ReleaseResource(0x192A);
    ReleaseResource(0x192C);
}

static inline int ChoiceColumn(const RefillChoice *choice) { return choice->column; }
static inline Sprite *GroupSprite(void *group) { return ((SpriteAnimHandle *)group)->sprite; }
static inline int RefillItem(int column, int row) {
    int character = g_characterId;
    if (character < 0) character = 0;
    if (character >= 13) character = 0;
    if (column >= 10) return ItemUnlock_Get(character, row);
    const int (*items)[10] = g_itemGridIds;
    return items[row][column];
}
static inline RefillChoice *GetRefillChoice(ItemSelectState *self) {
    return self->iconArray;
}
static inline int GridItem(const int (*items)[10], int column, int row) {
    int character = g_characterId;
    if (character < 0) character = 0;
    if (character >= 13) character = 0;
    if (column >= 10) return ItemUnlock_Get(character, row);
    return items[row][column];
}
static inline void SelectChoice(RefillChoice *choice, int slot, const int *resources) {
    PlayerData *playerData = &g_playerData;
    choice->selected = 1;
    choice->timer = 0;
    choice->groups[1]->Reload(slot + 0x4e);
    int resource = (short)Item_GetIconSprite(PlayerData_ResolveUnlockedIdByIndex(playerData,
        GridItem(g_itemGridIds, choice->column, choice->row)), 0);
    SpriteAnimParamBlock_SetAnimParamCached(choice->groups[1], resources[slot], resource);
    SpriteAnimParamBlock_SetAnimParamCached(choice->groups[1], 0x13b9, resource);
    choice->slots[slot][0] = choice->column;
    choice->slots[slot][1] = choice->row;
    choice->count = slot + 1;
    choice->phase = 0;
}
static inline void WaitChoice(RefillChoice *choice) {
    if (choice->selected == 1) choice->MoveCursor(1);
    while (true) {
        if (choice->done == 1) break;
        choice->MoveCursor(1);
    }
}
static inline void SetRefillPosition(Sprite *sprite, float x, float y) {
    sprite->x = x;
    sprite->y = y;
}
static inline void CompletePending(RefillChoice *choice, int slot) {
    WaitChoice(choice);
    SelectChoice(choice, slot, choiceResources);
    choice->done = 0;
}

static inline int RecordRefill(ItemSelectState *self, PlayerData *playerData,
                              const RefillChoice *choice, int &row, int &item) {
    int column = choice->column;
    row = choice->row;
    self->slots[self->slotIndex].col = column;
    self->slots[self->slotIndex].row = row;
    self->slots[self->slotIndex].item = RefillItem(column, row);
    int unlocked = PlayerData_ResolveUnlockedIdByIndex(playerData, self->slots[self->slotIndex].item);
    item = Item_GetIconSprite(unlocked, 0);
    return column;
}

static inline int CharacterOrder(int id) {
    if (id == 0) return 0;
    if (id == 1) return 1;
    if (id == 8) return 2;
    if (id == 11) return 3;
    if (id == 3) return 4;
    if (id == 7) return 5;
    if (id == 10) return 6;
    if (id == 12) return 7;
    if (id == 9) return 8;
    if (id == 5) return 9;
    if (id == 2) return 10;
    if (id == 6) return 11;
    if (id == 4) return 12;
    return 0;
}
static inline float SlideX(int offset, float x) {
    float k = 0.125f;
    float slide = 640.0f * (offset * k);
    return slide + x;
}
static inline clTimerDisp *GetTimerDisp() {
    return g_flowCardFader ? g_flowCardFader : (g_flowCardFader = new clTimerDisp);
}
static inline void ApplyFade(ItemSelectState *self, float fade) {
    int alpha = 255.0f * fade;
    SpriteHandle_SetCornerAlpha(self->sprites[1], alpha);
    SpriteHandle_SetCornerAlpha(self->sprites[2], alpha);
    SpriteHandle_SetActiveFlag(self->sprites[1], 1);
    SpriteHandle_SetActiveFlag(self->sprites[2], 1);
    unsigned int color = -256;
    color = (color & ~0xffU) | (alpha & 0xff);
    self->auxBuffer->color = color;
}
static inline int characterId() {
 int id=g_characterId; if(id<0) id=0; if(id>=13) id=0; return id;
}
static inline int portraitIndex() {
 if(g_characterId==CHARA_MARIO)return 0;
 else if(g_characterId==CHARA_LUIGI)return 1;
 else if(g_characterId==CHARA_PACMAN)return 2;
 else if(g_characterId==CHARA_WALUIGI)return 3;
 else if(g_characterId==CHARA_PEACH)return 4;
 else if(g_characterId==CHARA_YOSHI)return 5;
 else if(g_characterId==CHARA_BLINKY)return 6;
 else if(g_characterId==CHARA_MAMETCH)return 7;
 else if(g_characterId==CHARA_MSPACMAN)return 8;
 else if(g_characterId==CHARA_TOAD)return 9;
 else if(g_characterId==CHARA_WARIO)return 10;
 else if(g_characterId==CHARA_DK)return 11;
 else if(g_characterId==CHARA_BOWSER)return 12;
 else return 0;
}
static inline unsigned int MakeCell(unsigned int resource,const float *y) {
 ResCtrl cell;
 cell.resId=resource;cell.flag=1;cell.x=(-640.0f);cell.y=*y;cell.z=1.0f;
 cell.colors[0]=0xc3cdf0ff;cell.colors[1]=0xc3cdf0ff;cell.colors[2]=0xc3cdf0ff;cell.colors[3]=0xc3cdf0ff;
 cell.scaleX=0.6f;cell.scaleY=0.6f;
 return SpriteHandle_CreateDefault(&cell,6);
}
static inline void PresentationScale(Sprite *sprite, float scale) {
    sprite->scaleX = scale;
    sprite->scaleY = scale;
}
static inline void PresentationParams(ItemGridState *self) {
    if (self->groups[2]) {
        SpriteAnimParamBlock_SetAnimParamCached(self->groups[2], 0x1424, self->resources[0]);
        SpriteAnimParamBlock_SetAnimParamCached(self->groups[2], 0x1423, self->resources[1]);
        SpriteAnimParamBlock_SetAnimParamCached(self->groups[2], 0x1425, self->resources[2]);
        SpriteAnimParamBlock_SetAnimParamCached(self->groups[2], 0x192b, 0x192c);
    }
}
static inline void SetTextAlpha(ItemGridState *self, int alpha) {
    unsigned char a = alpha;
    unsigned int color = 0xffffff00 | a;
    unsigned int title = 0xe0202000 | a;
    for (int i = 0; i < 3; i++) {
        self->texts[i][0]->color = title;
        self->texts[i][1]->color = color;
        self->texts[i][2]->color = color;
        self->texts[i][3]->color = color;
    }
}
static inline void InitializeGridItem(ItemGridState *self, PlayerData *player, int *ids, int i) {
    int id;
    unsigned char found;
    if(ItemUnlock_Contains(player->selected[i])==1) {
        int character=g_characterId;
        id=ItemUnlock_Get(character,ItemUnlock_FindColumn(player->selected[i]));
        if(player->unlockFlags[id]==0) {
            int j;
            const int *p=g_itemGridFallbackIds;
            for(j=0;j<3;++p,++j) {
                int candidate;
                candidate=*p;
                found=0;
                for (int k=0;k<3;++k) {
                    if (candidate==ids[k]) { found=1; break; }
                }
                if (!found) {id=g_itemGridFallbackIds[j];break;}
            }
        }
    } else id=player->selected[i];
    ids[i]=id;
    self->itemIndices[i]=id;
    self->resources[i]=Item_GetIconSprite(PlayerData_ResolveUnlockedIdByIndex(player,id),0);
}
static inline int ChoiceItem(RefillChoice *self) {
    int character = g_characterId;
    int row = self->row;
    int column = self->column;
    if (character < 0) character = 0;
    if (character >= 13) character = 0;
    if (column >= 10) return ItemUnlock_Get(character, row);
    return g_itemGridIds[row][column];
}
static inline unsigned char ChoiceOccupied(RefillChoice *self) {
    unsigned char occupied = 0;
    for (int i = 0; i < 2; i++) {
        if (self->slots[i][0] == self->column && self->slots[i][1] == self->row) {
            occupied = 1;
            break;
        }
    }
    return occupied;
}

struct ChoicePoint { float x, y; char rest[0x28]; };
static inline PlayerData *ChoicePlayerData() {
    PlayerData *player = &g_playerData;
    return player;
}
static inline int ChoiceAdvanceRow(RefillChoice *self) {
    int resource;
    do {
        ++self->row;
        if (self->row >= 6) self->row = 0;
    } while (ChoiceOccupied(self) == 1);
    PlayerData *player = ChoicePlayerData();
    self->done = player->unlockFlags[ChoiceItem(self)];
    resource = (short)Item_GetIconSprite(
        PlayerData_ResolveUnlockedIdByIndex(player, ChoiceItem(self)), 0);
    if (!self->done) resource = 0x1422;
    SpriteAnimParamBlock_SetAnimParamCached(self->groups[1], self->resource, resource);
    SpriteAnim_SetFlag(self->groups[1]->sprite, 1);
    self->resource = resource;
    return 1;
}
// ChoiceItem with the cursor read into locals by the caller (RefillChoice::Update phase 40).
static inline int ChoiceItemRC(int row, int column) {
    int character = g_characterId;
    if (character < 0) character = 0;
    if (character >= 13) character = 0;
    if (column >= 10) return ItemUnlock_Get(character, row);
    return g_itemGridIds[row][column];
}

/* ------------------------------------------------------------------ */
/* clFlowItem: the item-award flow scene that owns the selection.      */
/* ------------------------------------------------------------------ */

#include "game/types/clFlowProcess.h"

extern "C" {
extern int g_gameMode;



extern void SpriteHandle_ResetAll(void);
extern void SetSyncTarget(int id);
}

#include "game/types/clFlowItem.h"
#include "game/clFlow.h"

static inline void ItemMsg_Destroy(void) {
    if (g_flowCardFader != 0) {
        delete g_flowCardFader;
        g_flowCardFader = 0;
    }
}

static inline InputState *GetInput(void) {
    /* inverted-cond spelling: false arm (li 0) lays out first, matching the
     * target's bne-to-value branch shape */
    return SINGLETON_INSTANCE(g_pInputState);
}

/* Each sub-object draw is its own inline (RefillChoice / ItemGrid / ItemSelect):
 * the strength-reduced walker of a loop that is the last use of the inline's
 * parameter then reuses the parameter's register (no `mr` copy), as in the
 * target. Loop counters of later loops are separately scoped (`int k`): one
 * shared `i` merges their webs and shifts the callee-saved coloring. */
inline void RefillChoice::Draw() {
    if (count < 3) {
        int i;
        for (i = 0; i < 4; i++) {
            if (groups[i]) {
                SpriteAnim_Draw(GroupSprite(groups[i]));
            }
        }
        void *ctx = TextRenderer_GetInstance();
        for (int k = 0; k < 4; k++) {
            if (text[k]) {
                TextRenderer_Draw(ctx, text[k], 6);
            }
        }
    }
}

static inline void ItemGrid_Draw(ItemGridState *grid) {
    int i;
    int j;
    void *ctx;

    for (i = 0; i < 7; i++) {
        if (grid->groups[i]) {
            if (GroupSprite(grid->groups[i])->alpha > 0.0f) {
                SpriteAnim_Draw(GroupSprite(grid->groups[i]));
            }
        }
    }
    ctx = TextRenderer_GetInstance();
    for (j = 0; j < 3; j++) {
        for (int k = 0; k < 4; k++) {
            if (grid->texts[j][k]) {
                TextRenderer_Draw(ctx, grid->texts[j][k], 6);
            }
        }
    }
}

static inline void ItemSelect_Draw(ItemSelectState *sel) {
    int i;

    for (i = 0; i < 9; i++) {
        if (sel->groups[i]) {
            SpriteAnim_Draw(GroupSprite(sel->groups[i]));
        }
    }
    TextRenderer_Draw(TextRenderer_GetInstance(), sel->auxBuffer, 5);
    sel->iconArray->Draw();
}

/* The two selection-state updates are inline helpers taking the selection
 * pointer: a plain local `sel` gets its own web colored r24, while the
 * inlined parameter shares r31 with the &g_playerData cursor as in the
 * target. */
static inline void ItemSel_Begin(ItemSelectState *sel) {
    SpriteGroup_CreateOrInit(&sel->groups[0], &sFlowItemSelGroup0Id, 0, 322.0f, 290.0f);
    GroupSprite(sel->groups[0])->layer = 5;
    sel->resultCode = 0;
    sel->phase = 1;
}
static inline void ItemSel_Ready(ItemSelectState *sel) {
    SpriteHandle_SetActiveFlag(sel->sprites[4], 1);
    sel->resultCode = 0;
    sel->phase = 3;
}

/* Function definitions in reverse address order: under -inline deferred
 * the compiler generates them last to first. */

/* RefillChoice's constructor, the file's last function in the binary
 * (0x8023B1A8) and so its first definition: besides the fields it loads
 * the two texts of every item the player has unlocked. */
extern "C" const char *Item_GetLocalizedAsset(int, int);
static inline int ChoiceCharacter() {
    int character = g_characterId;
    if (character < 0) character = 0;
    if (character >= 13) character = 0;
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
    resource = 0x13b9;
    count = 0;
    for (int i = 0; i < 4; i++) {
        groups[i] = 0;
    }
    slots[0][0] = -1;
    slots[0][1] = -1;
    slots[1][0] = -1;
    slots[1][1] = -1;
    slots[2][0] = -1;
    slots[2][1] = -1;
    for (int i = 0; i < 4; i++) {
        text[i] = 0;
    }
    TextManager text;
    PlayerData *player = &g_playerData;
    int row;
    int column;
    for (row = 0; row < 6; ++row) {
        for (column = 0; column < 11; ++column) {
            int character = ChoiceCharacter();
            int id;
            if (column >= 10) id = ItemUnlock_Get(character, row);
            else id = g_itemGridIds[row][column];
            if (player->unlockFlags[id] == 1) {
                int descriptor = PlayerData_ResolveUnlockedIdByIndex(player, id);
                TexMgr_SetTexture(&text, Item_GetLocalizedAsset(descriptor, 0));
                TexMgr_Apply(&text);
                TexMgr_SetTexture(&text, Item_GetLocalizedAsset(descriptor, 1));
            }
        }
    }
}

void RefillChoice::Update() {
    if (!active) return;
    if (count >= 3) return;
    int horizontal = 0;
    int vertical = 0;
    if (selected) {
        if (++timer == 15) {
            horizontal = 1;
            groups[1]->Reload(0x51);
            SpriteAnim_SetFlag(groups[1]->sprite, 1);
            SpriteAnimParamBlock_SetAnimParamCached(groups[1], 0x17e4, count + 0x17e4);
            resource = 0x13b9;
            selected = 0;
        }
        phase = 0;
    } else {
        InputState *input = SINGLETON_INSTANCE(g_pInputState);
        horizontal = input->dir;
        if (input->held == 3) {
            vertical = ChoiceAdvanceRow(this);
        }
        if (horizontal + vertical) UiSE_CursorMove();
    }
    MoveCursor(horizontal);
    if (done == 1) {
        if (++phase >= 40) {
            if (phase == 40) {
                PlayerData *player = ChoicePlayerData();
                ChoicePoint pos;
                // `group` (named, low vreg) and the named row/column locals are pushed
                // before `player` in the first simplify sweep, so `player` is coloured
                // after ChoiceAdvanceRow's `resource` and resource keeps r28.
                SpriteAnimHandle *group;
                SpriteAnim_Sample(groups[0]->sprite, 0x1ecd, (SpriteAnimSample *)(&pos));
                TexMgr_SetPos(text[0], pos.x, pos.y);
                group = groups[0];
                SpriteAnim_Sample(group->sprite, 0x1ecf, (SpriteAnimSample *)(&pos));
                TexMgr_SetPos(text[1], pos.x, pos.y);
                group = groups[0];
                SpriteAnim_Sample(group->sprite, 0x1ed1, (SpriteAnimSample *)(&pos));
                TexMgr_SetPos(text[2], pos.x, pos.y);
                group = groups[0];
                SpriteAnim_Sample(group->sprite, 0x1ed3, (SpriteAnimSample *)(&pos));
                TexMgr_SetPos(text[3], pos.x, pos.y);
                int row = this->row;
                int column = this->column;
                int descriptor = PlayerData_ResolveUnlockedIdByIndex(player, ChoiceItemRC(row, column));
                TexMgr_SetTexture(text[0], Item_GetLocalizedName(descriptor));
                TexMgr_SetTexture(text[1], Item_GetLocalizedAsset(descriptor, 0));
                TexMgr_SetTexture(text[2], Item_GetLocalizedAsset(descriptor, 1));
                TexMgr_SetTexture(text[3], Item_GetLocalizedAsset(descriptor, 2));
                SpriteAnimParamBlock_SetAnimParamCached(groups[0], 0x1ecf, 0x1ecd);
                SpriteAnimParamBlock_SetAnimParamCached(groups[0], 0x1ed1, 0x1ecd);
                SpriteAnimParamBlock_SetAnimParamCached(groups[0], 0x1ed3, 0x1ecd);
            }
            if (phase >= 45) phase = 45;
            float fade = (phase - 40.0f) / 5.0f;
            groups[0]->sprite->alpha = fade;
            int alpha = 255.0f * fade;
            unsigned int color = 0xffffff00 | (alpha & 0xff);
            text[0]->color = color;
            text[1]->color = color;
            text[2]->color = color;
            text[3]->color = color;
            text[0]->color = 0xe0202000 | (alpha & 0xff);
        }
    }
    if (groups[0] && (horizontal != 0 || vertical != 0)) {
        if (row > 2) groups[0]->Reload(0x1a4);
        else groups[0]->Reload(0x1a3);
        phase = 0;
        groups[0]->sprite->alpha = 0.0f;
        text[0]->color = 0xffffff00;
        text[1]->color = 0xffffff00;
        text[2]->color = 0xffffff00;
        text[3]->color = 0xffffff00;
    }
    RefillChoice *cursor;
    const float *xs;
    const float *ys;
    int i;
    cursor = this;
    ys = choiceY;
    xs = choiceX;
    for (i = 0; i < 4; ++i, cursor = (RefillChoice *)((char *)cursor + 4)) {
        if (cursor->groups[0]) {
            Sprite *sprite = cursor->groups[0]->sprite;
            float y = ys[row];
            float x = xs[column];
            sprite->x = x;
            sprite->y = y;
            Sprite_AdvanceAnim(cursor->groups[0]->sprite, 0.0165f);
        }
    }
}

/* The occupied test is written out here (ChoiceAdvanceRow uses the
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
        done = player->unlockFlags[ChoiceItem(this)];
        int resource = (short)Item_GetIconSprite(PlayerData_ResolveUnlockedIdByIndex(player,
            ChoiceItem(this)), 0);
        if (!done) resource = 0x1422;
        SpriteAnimParamBlock_SetAnimParamCached(groups[1], this->resource, resource);
        SpriteAnim_SetFlag(groups[1]->sprite, 1);
        this->resource = resource;
    }
}

ItemGridState::ItemGridState() {
    int row;
    int col;
    this->selected=0;
    this->phase=0;
    this->done=0;
    this->automatic=0;
    this->groups[0]=0; this->groups[1]=0; this->groups[2]=0;
    this->groups[3]=0; this->groups[4]=0; this->groups[5]=0; this->groups[6]=0;
    PreloadResource(0x192a); PreloadResource(0x192c);
    ResCtrl resource;
    resource.resId=0x192a;
    resource.flag=1;
    resource.x=320.0f; resource.y=150.0f; resource.z=1.0f;
    this->handle=SpriteHandle_CreateDefault(&resource,6);
    SpriteHandle_SetActiveFlag(this->handle,0);
    SpriteHandle_RecomputeCull(this->handle);

    for (row=0;row<3;++row) {
        for (col=0;col<4;++col) {
            this->texts[row][col]=new TextManager;
            TexMgr_SetTexture(this->texts[row][col],"");
            this->texts[row][col]->advance=(-1.0f);
        }
    }

    int ids[3];
    int i;
    PlayerData *player=&g_playerData;
    ids[0]=player->selected[0]; ids[1]=player->selected[1]; ids[2]=player->selected[2];
    for(i=0;i<3;++i) {
        InitializeGridItem(this,player,ids,i);
    }
}

extern "C" void ItemGrid_Update(ItemGridState *self) {
    InputState *input = SINGLETON_INSTANCE(g_pInputState);
    switch (self->phase) {
    case 0: break;
    case 1:
        if (self->timer == 6) {
            SpriteAnimHandle_Flush(self->groups[0]);
            SpriteHandle_SetActiveFlag(self->handle, 1);
        }
        if (self->timer < 6) {
            float alpha = (float)((self->timer - 2) / 3);
            if (alpha < 0.0f) alpha = 0.0f;
            self->groups[1]->sprite->alpha = alpha;
            self->groups[2]->sprite->alpha = alpha;
        }
        if (self->timer >= 15) {
            self->groups[6]->sprite->alpha = 1.0f;
            self->phase = 2;
        }
        break;
    case 2: {
        float alpha = self->groups[3]->sprite->alpha;
        int textAlpha = (int)(255.0f * alpha);
        int direction = SINGLETON_INSTANCE(g_pInputState)->dir;
        if (self->automatic) {
            alpha = 0.0f;
            direction = 1;
            textAlpha = 0;
        }
        if (direction) {
            int previous = self->selected;
            self->selected += direction;
            if (self->selected < 0) self->selected = 0;
            if (self->selected > 1) self->selected = 1;
            if (previous != self->selected) UiSE_SelectChange();
            int other = (~self->selected) & 1;
            self->groups[self->selected + 1]->Reload(0x1a8);
            self->groups[other + 1]->Reload(0x1a7);
            PresentationScale(self->groups[self->selected + 1]->sprite, 1.0f);
            PresentationScale(self->groups[other + 1]->sprite, 0.8f);
            PresentationParams(self);
            if (self->selected == 0) self->groups[6]->sprite->rot = 0.0f;
            else self->groups[6]->sprite->rot = 0.017453292f * sGridCursorFlipDeg;
        }
        if (self->selected == 0) {
            alpha -= 0.1f;
            if (alpha < 0.0f) alpha = 0.0f;
        } else {
            alpha += 0.1f;
            if (alpha > 1.0f) alpha = 1.0f;
        }
        if (!self->automatic) {
            self->groups[3]->sprite->alpha = alpha;
            self->groups[4]->sprite->alpha = alpha;
            self->groups[5]->sprite->alpha = alpha;
            SetTextAlpha(self, textAlpha);
        }
        if (input->held == 1 || self->automatic == 1) {
            UiSE_Decide2();
            self->groups[self->selected + 1]->Reload(0x59);
            if (self->selected == 1) PresentationParams(self);
            self->timer = 0;
            self->phase = 3;
        }
        break;
    }
    case 3:
        if (self->timer >= 7 && self->timer <= 15 && self->selected == 1) {
            float k = 0.125f;
            int alpha = (int)(255.0f * (1.0f - (self->timer - 7) * k));
            unsigned char current = self->texts[0][0]->color;
            if ((unsigned char)alpha > current) alpha = current;
            SetTextAlpha(self, alpha);
        }
        if (self->timer == 15) {
            self->groups[0]->Reload(0x48);
            PresentationParams(self);
            SpriteHandle_SetActiveFlag(self->handle, 0);
        }
        if (self->timer == 22) {
            self->groups[0]->sprite->alpha = 0.0f;
            self->groups[1]->sprite->alpha = 0.0f;
            self->groups[2]->sprite->alpha = 0.0f;
            self->groups[3]->sprite->alpha = 0.0f;
            self->groups[4]->sprite->alpha = 0.0f;
            self->groups[5]->sprite->alpha = 0.0f;
            self->groups[6]->sprite->alpha = 0.0f;
            SpriteHandle_SetActiveFlag(self->handle, 0);
            self->done = 1;
            self->phase = -1;
        }
        break;
    }
    self->timer++;
    for (int i = 0; i < 7; i++) {
        if (self->groups[i]) Sprite_AdvanceAnim(self->groups[i]->sprite, 0.0165f);
    }
    SpriteHandle_RecomputeCull(self->handle);
}

extern "C" void ItemGrid_InitSprites(ItemGridState *self) {
    SpriteGroup_CreateOrInit(&self->groups[0], &sItemGridGroup0Id, 0, 320.0f, 150.0f);
    SpriteGroup_CreateOrInit(&self->groups[1], &sItemGridGroup1Id, 0, 210.0f, 148.0f);
    SpriteGroup_CreateOrInit(&self->groups[2], &sItemGridGroup2Id, 0, 430.0f, 148.0f);
    SpriteGroup_CreateOrInit(&self->groups[3], &sItemGridGroup3Id, 0, 117.0f, 326.0f);
    SpriteGroup_CreateOrInit(&self->groups[4], &sItemGridGroup4Id, 0, 320.0f, 326.0f);
    SpriteGroup_CreateOrInit(&self->groups[5], &sItemGridGroup5Id, 0, 522.0f, 326.0f);
    SpriteGroup_CreateOrInit(&self->groups[6], &sItemGridGroup6Id, 1, 310.0f, 163.0f);
    self->groups[0]->sprite->layer = 6;
    self->groups[1]->sprite->layer = 6;
    self->groups[2]->sprite->layer = 6;
    self->groups[3]->sprite->layer = 6;
    self->groups[4]->sprite->layer = 6;
    self->groups[5]->sprite->layer = 6;
    self->groups[6]->sprite->layer = 6;
    PresentationScale(self->groups[2]->sprite, 0.8f);
    PresentationScale(self->groups[6]->sprite, 0.6f);
    SpriteAnimParamBlock_SetAnimParamCached(self->groups[3], 0x13b9, self->resources[0]);
    SpriteAnimParamBlock_SetAnimParamCached(self->groups[4], 0x13b9, self->resources[1]);
    SpriteAnimParamBlock_SetAnimParamCached(self->groups[5], 0x13b9, self->resources[2]);
    SpriteAnimSample pos;
    PlayerData *player = &g_playerData;
    for (int i = 0; i < 3; i++) {
        int group = i + 3;
        self->groups[group]->sprite->alpha = 0.0f;
        SpriteAnimParamBlock_SetAnimParamCached(self->groups[group], 0x13b9, self->resources[i]);
        int item = PlayerData_ResolveUnlockedIdByIndex(player, self->itemIndices[i]);
        int field = Item_GetOverlayIcon(item);
        SpriteAnimParamBlock_SetAnimParamCached(self->groups[group], 0x1e1d, field < 0 ? -1 : field + 0x1e1d);
        field = Item_GetTier(item);
        SpriteAnimParamBlock_SetAnimParamCached(self->groups[group], 0x17a4, field < 0 ? -1 : field + 0x17a3);
        SpriteAnim_Sample(self->groups[group]->sprite, 0x1ecd, &pos);
        TexMgr_SetPos(self->texts[i][0], pos.x, pos.y);
        SpriteAnim_Sample(self->groups[group]->sprite, 0x1ecf, &pos);
        TexMgr_SetPos(self->texts[i][1], pos.x, pos.y);
        SpriteAnim_Sample(self->groups[group]->sprite, 0x1ed1, &pos);
        TexMgr_SetPos(self->texts[i][2], pos.x, pos.y);
        SpriteAnim_Sample(self->groups[group]->sprite, 0x1ed3, &pos);
        TexMgr_SetPos(self->texts[i][3], pos.x, pos.y);
        TexMgr_SetTexture(self->texts[i][0], Item_GetLocalizedName(item));
        TexMgr_SetTexture(self->texts[i][1], Item_GetLocalizedAsset(item, 0));
        TexMgr_SetTexture(self->texts[i][2], Item_GetLocalizedAsset(item, 1));
        TexMgr_SetTexture(self->texts[i][3], Item_GetLocalizedAsset(item, 2));
        SpriteAnimParamBlock_SetAnimParamCached(self->groups[group], 0x1ecf, 0x1ecd);
        SpriteAnimParamBlock_SetAnimParamCached(self->groups[group], 0x1ed1, 0x1ecd);
        SpriteAnimParamBlock_SetAnimParamCached(self->groups[group], 0x1ed3, 0x1ecd);
        self->texts[i][0]->color = 0xffffff00;
        self->texts[i][1]->color = 0xffffff00;
        self->texts[i][2]->color = 0xffffff00;
        self->texts[i][3]->color = 0xffffff00;
    }
    PresentationParams(self);
    self->timer = 0;
    self->phase = 1;
}

ItemSelectState::ItemSelectState() {

 iconArray=0;auxBuffer=0;fadeAlpha=0;slotIndex=0;resultCode=0;phase=0;doneFlag=0;shownFlag=0;
 for(int i=0;i<9;i++)groups[i]=0;
 for(int i=0;i<66;i++)itemSprites[i]=-1;
 for(int i=0;i<5;i++)sprites[i]=-1;
 slots[0].item=-1;slots[1].item=-1;slots[2].item=-1;
 PreloadResource(0x17bb);PreloadResource(0x1d23);PreloadResource(0x17ed);PreloadResource(0x1e3d);
 ResCtrl res;
 res.resId=0x17bb;res.flag=1;res.x=322.0f;res.y=290.0f;res.z=1.0f;
 sprites[0]=SpriteHandle_CreateDefault(&res,5);
 ResCtrl_Clear(&res);
 res.resId=portraitIndex()+0x1d23;res.flag=1;res.x=532.0f;res.y=186.0f;res.z=1.0f;
 sprites[1]=SpriteHandle_CreateDefault(&res,6);
 for(int i=0;i<5;i++){SpriteHandle_SetActiveFlag(sprites[i],0);SpriteHandle_RecomputeCull(sprites[i]);}
 auxBuffer=new TextManager;
 if(!isJapanese())TexMgr_SetTexture(auxBuffer,"アイテムを３つ選んで下さい");
 else {auxBuffer->advance=(-4.7f);TexMgr_SetTexture(auxBuffer,"3 items will be selected");}
 auxBuffer->font=1;
 TexMgr_SetPos(auxBuffer,123.0f,194.0f);TexMgr_ApplyAlign(auxBuffer);
 auxBuffer->color=0xffffff00;
 unsigned int *table; float *ys; PlayerData *player; int row; int col;
 table=(unsigned int *)g_itemGridIds;
 ys=(float *)choiceY;
 player=&g_playerData;
 for(row=0;row<6;row++,table+=10,ys++) {
 for(col=0;col<11;col++){
   int idx=row*11+col;
   long character=g_characterId;
   unsigned int resource=0x1422;
   if(character<0)character=0;if(character>=13)character=0;
   int index;
   if(col>=10)index=ItemUnlock_Get(character,row);else index=table[col];
   if(player->unlockFlags[index]==1)resource=Item_GetIconSprite(PlayerData_ResolveUnlockedIdByIndex(player,index),0);
   itemSprites[idx]=MakeCell(resource,ys);
 }
 }
 ResCtrl_Clear(&res);
 res.blendMode=1;res.blendSrc=1;res.blendDst=1;
 res.resId=0x1e3d;res.flag=1;res.x=320.0f;res.y=230.0f;res.z=1.0f;
 res.scaleX=1.1f;res.scaleY=1.0f;
 sprites[3]=SpriteHandle_CreateDefault(&res,6);
 ResCtrl_Clear(&res);
 res.resId=0x17ed;res.flag=1;res.x=532.0f;res.y=207.0f;res.z=1.0f;
 sprites[2]=SpriteHandle_CreateDefault(&res,6);
 {ResCtrl last;
 last.mode=2;last.width=640.0f;last.height=480.0f;last.flag=1;
 last.x=320.0f;last.y=240.0f;last.z=1.0f;
 last.colors[0]=0;last.colors[1]=0;last.colors[2]=0;last.colors[3]=0;
 sprites[4]=SpriteHandle_CreateDefault(&last,6);
 SpriteHandle_SetActiveFlag(sprites[4],0);SpriteHandle_RecomputeCull(sprites[4]);
 iconArray=new RefillChoice;}
}

/* The slots are read through the pointer, so the first item is loaded again
 * for the first ResolveUnlockedIdByIndex call, as in the target. */
static inline void StoreSelection(PlayerData *p, const ItemSelectState::Slot *s) {
    for (int i = 0; i < 3; i++) p->selected[i] = s[i].item;
}

ItemSelectState::~ItemSelectState() {
    PlayerData *player=&g_playerData;
    StoreSelection(player, slots);
    g_roundItemChoices[0]=PlayerData_ResolveUnlockedIdByIndex(&g_playerData,slots[0].item);
    g_roundItemChoices[1]=PlayerData_ResolveUnlockedIdByIndex(&g_playerData,slots[1].item);
    g_roundItemChoices[2]=PlayerData_ResolveUnlockedIdByIndex(&g_playerData,slots[2].item);
    if(iconArray) {delete iconArray;iconArray=0;}
    if(auxBuffer) {delete auxBuffer;auxBuffer=0;}
    for(int i=0;i<9;i++) if(groups[i]) {delete groups[i];groups[i]=0;}
    for(int i=0;i<66;i++) {
        SpriteHandle_Destroy(itemSprites[i]);
        int character=characterId();
        int index;
        if(i%11>=10) index=ItemUnlock_Get(character,i/11);
        else index=g_itemGridIds[i/11][i%11];
        ReleaseResource(Item_GetIconSprite(PlayerData_ResolveUnlockedIdByIndex(player,index),0));
    }
    for(int i=0;i<5;i++) SpriteHandle_Destroy(sprites[i]);
    ReleaseResource(0x17bb);ReleaseResource(0x1d23);ReleaseResource(0x17ed);ReleaseResource(0x1e3d);
}

extern "C" void ItemSelect_Update(ItemSelectState *self) {
    int row;
    int i;
    int k;
    int m;
    int q;
    if (self->doneFlag == 1) return;
    InputState *input = SINGLETON_INSTANCE(g_pInputState);
    PlayerData *playerData = &g_playerData;
    switch (self->phase) {
    case 0: break;
    case 2: break;
    case 1: {
        if (self->resultCode >= 8 && self->resultCode <= 15) {
            float fade = (self->resultCode - 8) / 7.0f;
            if (fade < 0.0f) fade = 0.0f;
            ApplyFade(self, fade);
        }
        if (self->resultCode < 25) {
            const float *ys = choiceY;
            for (row = 0; row < 6; ++row) {
                float y = ys[row];
                const float *xs = choiceX;
                for (i = 0; i < 11; ++i) {
                    int offset = 8 - (self->resultCode - (row + i));
                    if (offset > 8) offset = 8;
                    if (offset < 0) offset = 0;
                    SpriteHandle_SetPos(self->itemSprites[row * 11 + i],
                        SlideX(offset, xs[i]), y);
                }
            }
        }
        if (self->resultCode >= 15) {
            if (self->groups[0]) {
                delete self->groups[0];
                self->groups[0] = 0;
            }
            SpriteHandle_SetActiveFlag(self->sprites[0], 1);
        }
        if (self->resultCode >= 25) {
            self->shownFlag = 1;
            self->phase = 2;
        }
        break;
    }
    case 3:
        self->fadeAlpha = 128.0f * (self->resultCode / 5.0f);
        if (self->resultCode >= 5) self->phase = 2;
        SpriteHandle_SetCornerAlpha(self->sprites[4], (unsigned char)self->fadeAlpha);
        break;
    case 4:
        self->fadeAlpha = 128.0f * (1.0f - self->resultCode / 5.0f);
        if (self->resultCode >= 5) {
            self->fadeAlpha = 0;
            self->phase = 5;
            SpriteHandle_SetActiveFlag(self->sprites[4], 0);
        }
        SpriteHandle_SetCornerAlpha(self->sprites[4], (unsigned char)self->fadeAlpha);
        break;
    case 5: {
        if (input->held == 1) {
            RefillChoice *choice = self->iconArray;
            if (choice->selected == 0 && choice->done == 1) {
                i = ChoiceColumn(choice);
                row = choice->row;
                self->slots[self->slotIndex].col = i;
                self->slots[self->slotIndex].row = row;
                self->slots[self->slotIndex].item = GridItem(g_itemGridIds, i, row);
                SelectChoice(self->iconArray, self->slotIndex, choiceResources);
                int item = Item_GetIconSprite(PlayerData_ResolveUnlockedIdByIndex(playerData,
                    self->slots[self->slotIndex].item), 0);
                SpriteAnimParamBlock_SetAnimParamCached(self->groups[self->slotIndex + 3], 0x13b9, item);
                Sprite *sprite = GroupSprite(self->groups[self->slotIndex + 3]);
                sprite->x = choiceX[i];
                sprite->y = choiceY[row];
                SpriteHandle_SetActiveFlag(self->itemSprites[row * 11 + i], 0);
                int resource = 0x1424;
                if (self->slotIndex == 1) resource = 0x1423;
                if (self->slotIndex == 2) resource = 0x1425;
                SpriteAnimParamBlock_SetAnimParamCached(self->groups[6], resource, item);
                ++self->slotIndex;
                if (self->slotIndex > 2) UiSE_Decide();
                UiSE_KeyPress();
            }
        }
        if (self->slotIndex > 2) {
            self->phase = 6;
            self->resultCode = 0;
        }
        break;
    }
    case 6:
        clTimerDisp_SetTime(GetTimerDisp(), (-1.0f));
        if (self->resultCode == 90) self->doneFlag = 1;
        break;
    }
    ++self->resultCode;
    self->iconArray->Update();
    if (self->groups[8]) {
        GroupSprite(self->groups[8])->y = 30.0f * self->iconArray->row + 245.0f;
        GroupSprite(self->groups[7])->y = 30.0f * self->iconArray->row + 245.0f;
    }
    SpriteHandle_SetPos(self->sprites[3], 320.0f, choiceY[self->iconArray->row]);
    /* the sprite-advance loops were written out here: separate counters
       declared last (k, m, q) give the target's saved-register order */
    for (k = 0; k < 9; ++k) {
        if (self->groups[k]) Sprite_AdvanceAnim(GroupSprite(self->groups[k]), 0.0165f);
    }
    for (m = 0; m < 66; ++m)
        SpriteHandle_RecomputeCull(self->itemSprites[m]);
    for (q = 0; q < 5; ++q)
        SpriteHandle_RecomputeCull(self->sprites[q]);
}

extern "C" void ItemSelect_InitSprites(ItemSelectState *self) {
    SpriteGroup_CreateOrInit(&self->groups[8], &sItemSelectGroup8Id, 1, 55.0f, 245.0f);
    SpriteGroup_CreateOrInit(&self->groups[7], &sItemSelectGroup7Id, 1, 583.0f, 245.0f);
    GroupSprite(self->groups[8])->layer = 6;
    GroupSprite(self->groups[7])->layer = 6;
    SpriteHandle_SetCornerAlpha(self->sprites[3], 255);
    SpriteHandle_SetActiveFlag(self->sprites[3], 1);
    RefillChoice *choice = self->iconArray;
    SpriteGroup_CreateOrInit(&choice->groups[1], &sRefillChoiceGroup1Id, 1, 0.0f, 0.0f);
    SpriteGroup_CreateOrInit(&choice->groups[2], &sRefillChoiceGroup2Id, 1, 0.0f, 0.0f);
    SpriteGroup_CreateOrInit(&choice->groups[3], &sRefillChoiceGroup3Id, 1, 0.0f, 0.0f);
    SpriteGroup_CreateOrInit(&choice->groups[0], &sRefillChoiceGroup0Id, 0, (-640.0f), (-480.0f));
    choice->groups[1]->sprite->layer = 6;
    choice->groups[2]->sprite->layer = 6;
    choice->groups[3]->sprite->layer = 6;
    choice->groups[0]->sprite->layer = 6;
    if (PlayerData_HasItem(&g_playerData, 63, 0) == 1) {
        SpriteAnimParamBlock_SetAnimParamCached(choice->groups[1], 0x13b9, 0x13be);
        choice->resource = 0x13be;
    }
    choice->groups[0]->sprite->alpha = 0.0f;
    int i;
    RefillChoice *cursor = choice;
    for (i = 0; i < 4; ++i, cursor = (RefillChoice *)((char *)cursor + 4)) {
        cursor->text[0] = new TextManager;
        TexMgr_SetTexture(cursor->text[0], "");
        cursor->text[0]->advance = (-1.0f);
        TexMgr_ApplyAlign(cursor->text[0]);
    }
    choice->phase = 0;
    choice->active = 1;
    self->resultCode = 0;
    self->phase = 4;
    SpriteGroup_CreateOrInit(&self->groups[1], &sItemSelectGroup1Id, 0, 0.0f, 192.0f);
    SpriteGroup_CreateOrInit(&self->groups[2], &sItemSelectGroup2Id, 0, 532.0f, 306.0f);
    SpriteGroup_CreateOrInit(&self->groups[6], &sItemSelectGroup6Id, 0, 316.0f, 118.0f);
    SpriteGroup_CreateOrInit(&self->groups[3], &sItemSelectGroup3Id, 0, (-640.0f), (-480.0f));
    SpriteGroup_CreateOrInit(&self->groups[4], &sItemSelectGroup4Id, 0, (-640.0f), (-480.0f));
    SpriteGroup_CreateOrInit(&self->groups[5], &sItemSelectGroup5Id, 0, (-640.0f), (-480.0f));
    int character = CharacterOrder(g_characterId) * 3;
    SpriteAnimParamBlock_SetAnimParamCached(self->groups[2], 0x17bc, character + 0x17bc);
    SpriteAnimParamBlock_SetAnimParamCached(self->groups[2], 0x17bd, character + 0x17bd);
    SpriteAnimParamBlock_SetAnimParamCached(self->groups[2], 0x17be, character + 0x17be);
    SpriteAnimParamBlock_SetAnimParamCached(self->groups[4], 0x17e4, 0x17e5);
    SpriteAnimParamBlock_SetAnimParamCached(self->groups[5], 0x17e4, 0x17e6);
    GroupSprite(self->groups[1])->layer = 5;
    GroupSprite(self->groups[2])->layer = 5;
    GroupSprite(self->groups[3])->layer = 5;
    GroupSprite(self->groups[4])->layer = 5;
    GroupSprite(self->groups[5])->layer = 5;
    Sprite *sprite = GroupSprite(self->groups[3]);
    sprite->scaleX = 0.6f; sprite->scaleY = 0.6f;
    sprite = GroupSprite(self->groups[4]);
    sprite->scaleX = 0.6f; sprite->scaleY = 0.6f;
    sprite = GroupSprite(self->groups[5]);
    sprite->scaleX = 0.6f; sprite->scaleY = 0.6f;
}

extern "C" void ItemSelect_FillRemainingSlots(ItemSelectState *self) {
    PlayerData *playerData = &g_playerData;
    while (self->slotIndex < 3) {
        int slot = self->slotIndex;
        RefillChoice *pending = GetRefillChoice(self);
        CompletePending(pending, slot);
        const RefillChoice *choice = self->iconArray;
        int row, item;
        int column = RecordRefill(self, playerData, choice, row, item);
        SpriteAnimParamBlock_SetAnimParamCached(self->groups[self->slotIndex + 3], 0x13b9, item);
        SetRefillPosition(((SpriteAnimHandle *)self->groups[self->slotIndex + 3])->sprite,
            choiceX[column], choiceY[row]);
        SpriteHandle_SetActiveFlag(self->itemSprites[row * 11 + column], 0);
        int oldResource = 0x1424;
        if (self->slotIndex == 1) oldResource = 0x1423;
        if (self->slotIndex == 2) oldResource = 0x1425;
        SpriteAnimParamBlock_SetAnimParamCached(self->groups[6], oldResource, item);
        ++self->slotIndex;
    }
}

/* clFlowItem::clFlowItem @ 0x802383A0 - the new-expressions carry the
 * DELETEPOINTER guards, the ResCtrl local the DESTROYLOCAL region, the ctor
 * body the DESTROYBASE region. */
clFlowItem::clFlowItem() {
    this->frameCounter = 0;
    this->subState = 0;
    this->fadeAlpha = (-1.0f);
    this->nextSceneId = -1;
    this->itemGrid = 0;
    this->itemSelection = 0;
    this->bgSpr[0] = 0;
    this->bgSpr[1] = 0;
    this->itemSelection = new ItemSelectState;
    this->itemGrid = new ItemGridState;
    SetSyncTarget(0x22);
    if (GetInput() != 0) {
        InputState *in = GetInput();
        in->enabled = 1;
        in->held = 0;
        in->edge = 0;
    }
    InitBGM();
    SetupBgSprites(1);
    SpriteGroup_CreateOrInit(&this->bgSpr[1], &sFlowItemBg1Id, 1, 193.0f, 450.0f);
    SpriteGroup_CreateOrInit(&this->bgSpr[0], &sFlowItemBg0Id, 1, 346.0f, 454.0f);
    GroupSprite(this->bgSpr[1])->layer = 6;
    GroupSprite(this->bgSpr[0])->layer = 6;
    {
        ResCtrl desc;
        desc.resId = 0x1875;
        desc.flag = 1;
        desc.x = 244.0f;
        desc.y = 450.0f;
        desc.z = 1.0f;
        this->hudSpr[1] = SpriteHandle_CreateDefault(&desc, 6);
        ResCtrl_Clear(&desc);
        desc.resId = 0x1874;
        desc.flag = 1;
        desc.x = 400.0f;
        desc.y = 450.0f;
        desc.z = 1.0f;
        this->hudSpr[0] = SpriteHandle_CreateDefault(&desc, 6);
        ResCtrl_Clear(&desc);
        desc.mode = 2;
        desc.width = 640.0f;
        desc.height = 480.0f;
        desc.flag = 1;
        desc.x = 320.0f;
        desc.y = 240.0f;
        desc.z = 1.0f;
        desc.colors[0] = 0;
        desc.colors[1] = 0;
        desc.colors[2] = 0;
        desc.colors[3] = 0;
        this->hudSpr[2] = SpriteHandle_CreateDefault(&desc, 5);
        SpriteHandle_SetActiveFlag(this->hudSpr[2], 0);
        SpriteHandle_RecomputeCull(this->hudSpr[2]);
        ResCtrl_Clear(&desc);
        desc.mode = 2;
        desc.width = 640.0f;
        desc.height = 480.0f;
        desc.flag = 1;
        desc.x = 320.0f;
        desc.y = 240.0f;
        desc.z = 1.0f;
        desc.colors[0] = 0;
        desc.colors[1] = 0;
        desc.colors[2] = 0;
        desc.colors[3] = 0;
        this->hudSpr[3] = SpriteHandle_CreateDefault(&desc, 7);
        SpriteHandle_SetActiveFlag(this->hudSpr[3], 0);
        SpriteHandle_RecomputeCull(this->hudSpr[3]);
        GetTimerDisp();
        GetTimerDisp()->prio = 6;
        ItemDisplay_GetOrCreate();
        ItemDisplay_GetOrCreate()->Start(0x1AE6);
        InitRumbleController(1);
    }
}

/* clFlowItem::~clFlowItem @ 0x802381B8: shut the message window and item
 * display down, tear down every sprite resource. The selection is deleted
 * through its out-of-line dtor (one beq); the grid's inline dtor expands in
 * place, and its null check pairs with the guard (double beq on one cr0). */
clFlowItem::~clFlowItem() {
    int i;

    DestroyRumbleController();
    GetTimerDisp()->prio = 4;
    ItemMsg_Destroy();
    ItemDisplay_Destroy();
    for (i = 0; i < 2; i++) {
        if (this->bgSpr[i]) {
            SpriteAnimHandle_Destroy(this->bgSpr[i], 1);
            this->bgSpr[i] = 0;
        }
    }
    if (this->itemSelection) {
        delete this->itemSelection;
        this->itemSelection = 0;
    }
    if (this->itemGrid) {
        delete this->itemGrid;
        this->itemGrid = 0;
    }
    for (i = 0; i < 4; i++) {
        SpriteHandle_Destroy(this->hudSpr[i]);
    }
    SpriteHandle_ResetAll();
}

/* clFlowItem::Update @ 0x80237BE0: rumble bookkeeping, the 5-state award
 * flow state machine, sprite anim advance, and the display/message window
 * updates. Returns the next scene id (-1 = stay). */
int clFlowItem::Update() {
    PlayerData *pd = &g_playerData;
    int alpha;
    int flag;
    unsigned char ok;
    int i;
    int id;

    if (GetInput()->held == 1) {
        SetRumbleMode(0, 1, 1);
    }
    if (GetInput()->held == 3 && this->subState == 3) {
        SetRumbleMode(1, 1, 1);
    }
    RumbleUpdate();
    switch (this->subState) {
    case 0:
        ItemSel_Begin(this->itemSelection);
        this->subState = 1;
        this->frameCounter = 0;
        break;
    case 1:
        if (this->frameCounter <= 10) {
            SpriteHandle_SetActiveFlag(this->hudSpr[1], 1);
            SpriteHandle_SetActiveFlag(this->hudSpr[0], 1);
            alpha = (int)(255.0f * ((float)this->frameCounter / 10.0f));
            SpriteHandle_SetCornerAlpha(this->hudSpr[1], alpha);
            SpriteHandle_SetCornerAlpha(this->hudSpr[0], alpha);
        }
        if (this->itemSelection->shownFlag == 1) {
            i = 0;
            do {
                id = PlayerData_ResolveUnlockedIdByIndex(pd, pd->selected[0]);
                ok = PlayerData_HasItem(pd, id, 0);
                if (ok == 0) {
                    break;
                }
                i++;
            } while (i < 3);
            if (ok == 0) {
                this->subState = 3;
                ItemSelect_InitSprites(this->itemSelection);
                this->fadeAlpha = 30.0f;
                SetRumbleOutput(1, 1);
            } else {
                this->subState = 2;
                ItemGrid_InitSprites(this->itemGrid);
                ItemSel_Ready(this->itemSelection);
                this->fadeAlpha = 10.0f;
            }
            SetRumbleOutput(0, 1);
        }
        break;
    case 2:
        flag = this->itemGrid->selected;
        if (this->fadeAlpha <= 0.0f) {
            flag = 1;
            this->itemGrid->automatic = 1;
        }
        if (this->itemGrid->done == 1) {
            if (flag == 0) {
                this->subState = 3;
                ItemSelect_InitSprites(this->itemSelection);
                this->fadeAlpha = 30.0f;
                SetRumbleOutput(1, 1);
            } else {
                this->subState = 4;
                this->frameCounter = 0;
                SpriteHandle_SetActiveFlag(this->hudSpr[3], 1);
                this->itemSelection->slots[0].item = this->itemGrid->itemIndices[0];
                this->itemSelection->slots[1].item = this->itemGrid->itemIndices[1];
                this->itemSelection->slots[2].item = this->itemGrid->itemIndices[2];
            }
            if (this->itemGrid) {
                delete this->itemGrid;
                this->itemGrid = 0;
            }
        }
        break;
    case 3:
        if (this->fadeAlpha <= 0.0f) {
            ItemSelect_FillRemainingSlots(this->itemSelection);
        }
        if (this->itemSelection->doneFlag == 1) {
            this->subState = 4;
            this->frameCounter = 0;
            SpriteHandle_SetActiveFlag(this->hudSpr[3], 1);
        }
        break;
    case 4:
        SetRumbleOutput(0, 0);
        SetRumbleOutput(1, 0);
        this->fadeAlpha = (-1.0f);
        clTimerDisp_SetTime(GetTimerDisp(), (-1.0f));
        SpriteHandle_SetCornerAlpha(this->hudSpr[3],
                                    (int)(255.0f * ((float)this->frameCounter / 40.0f)));
        if (this->frameCounter >= 0x28) {
            if (g_gameMode == GAMEMODE_VS) {
                this->nextSceneId = 0x27;
            } else {
                this->nextSceneId = 0x25;
            }
            SpriteHandle_SetActiveFlag(this->hudSpr[1], 0);
            SpriteHandle_SetActiveFlag(this->hudSpr[0], 0);
        }
        break;
    }
    this->frameCounter = this->frameCounter + 1;
    for (i = 0; i < 2; i++) {
        if (this->bgSpr[i]) {
            Sprite_AdvanceAnim(GroupSprite(this->bgSpr[i]), 0.0165f);
        }
    }
    for (i = 0; i < 4; i++) {
        SpriteHandle_RecomputeCull(this->hudSpr[i]);
    }
    ItemSelect_Update(this->itemSelection);
    if (this->itemGrid) {
        ItemGrid_Update(this->itemGrid);
    }
    if (this->fadeAlpha > 0.0f) {
        this->fadeAlpha = this->fadeAlpha - 0.016666668f;
        if (this->fadeAlpha < 0.0f) {
            this->fadeAlpha = (-1.0f);
        }
        clTimerDisp_SetTime(GetTimerDisp(), this->fadeAlpha);
    }
    ItemDisplay_GetOrCreate()->Update();
    return this->nextSceneId;
}

/* clFlowItem::Draw @ 0x802379F8: background sprite groups, the selection
 * HUD, the icon pack and the roulette grid, then the item display and the
 * message window. */
void clFlowItem::Draw() {
    int i;

    for (i = 0; i < 2; i++) {
        if (this->bgSpr[i]) {
            SpriteAnim_Draw(GroupSprite(this->bgSpr[i]));
        }
    }
    ItemSelect_Draw(this->itemSelection);
    if (this->itemGrid) {
        ItemGrid_Draw(this->itemGrid);
    }
    ItemDisplay_GetOrCreate()->Draw();
    clTimerDisp_Draw(GetTimerDisp());
}
