/* clFlowItem: the item-award flow scene (a clFlowProcess) and the item-select
   screen it owns: item grid choice cursor, three-item selection and the result
   presentation. One original TU, 0x802379F8..0x8023B1A8: the clFlowItem
   methods first, then ItemSelectState and ItemGridState. The RTTI names
   "clFlowItem"/"clFlowProcess" sit in this TU's .rodata pool between the
   tables and the two message strings, and its .sdata holds the sprite-group
   descriptors of both halves followed by the two RTTI records, so the halves
   were one file. Built with -RTTI on -rostr -inline deferred,auto: the
   compiler emits the __vt__9clCGameKP, base list and RTTI, and generates the functions
   last to first, so they are defined below in reverse address order.

   Every table and string below is in the .rodata pool (0x803DC0C0..
   0x803DC318), reached off one section anchor. Split apart, the anchor
   offsets turn into separate lis/addi pairs, and a pointer past the end of a
   sized array gets a worst-case alias (optimizer/Alias.c make_alias), so
   ItemSelect_Update and the ItemSelectState ctor only match with the data owned
   here. */
#include "game/types/size_t.h"
#ifdef __MWERKS__
#include "libc/stddef.h"
#endif
#include "game/singleton.h"
#include "game/ItemSelectState.h"
#include "game/SpriteAnimTraversal_private.h"

void *operator new(size_t);
void operator delete(void *) throw();

#include "game/types/RefillSprite.h"
#include "game/types/RefillGroup.h"
#include "game/types/RefillChoice.h"
struct ItemGridState {
    RefillGroup *groups[7];
    int handle;
    TextManager *texts[3][4];
    int selected, timer, phase;
    unsigned char done, automatic, pad5e[2];
    int itemIndices[3];
    int resources[3];
    ItemGridState();
    ~ItemGridState();
};
struct ResCtrl {
    int resId; int pad_4, mode, pad_c; unsigned char flag, pad11[3];
    float x, y, z, width, height, rotation, scaleX, scaleY;
    unsigned int colors[4]; int tail[5];
    ResCtrl(); ~ResCtrl() {}
};
#include "game/types/PlayerData.h"
#include "game/types/InputState.h"
struct RefillSingleton { int state; char opaque[0x58]; RefillSingleton(); };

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
const int ItemGridState_Init_rodata_803DC174[3] = {6, 1, 0};
extern const int ItemSelectState_rodata_803DC180[6][10] = {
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
extern RefillSingleton *g_flowCardFader;
void RefillChoice_MoveCursor(RefillChoice *, int);
void RefillChoice_Update(RefillChoice *);
int ItemUnlock_Get(int, int);
unsigned char ItemUnlock_Contains(int);
int ItemUnlock_FindColumn(int);
int PlayerData_ResolveUnlockedIdByIndex(PlayerData *, int);
int Item_GetDescriptorField0(int, void *);
int Item_GetDescriptorFieldC(int);
int Item_GetDescriptorField8(int);
const char *Item_GetLocalizedName(int);
const char *Item_GetLocalizedAsset(int, int);
void SpriteAnimParamBlock_Reload(void *, int);
void SpriteAnimParamBlock_SetAnimParamCached(void *, int, int);
void SpriteGroup_CreateOrInit(void *, const void *, int, float, float);
void SpriteAnimHandle_Destroy(void *, int);
void PreloadResource(int);
void ResCtrl_Clear(ResCtrl *);
unsigned int SpriteHandle_CreateDefault(ResCtrl *, int);
void SpriteHandle_SetActiveFlag(int, int);
void SpriteHandle_SetCornerAlpha(int, int);
void SpriteHandle_RecomputeCull(int);
void SpriteHandle_Destroy(unsigned int);
int Sprite_AdvanceAnim(RefillSprite *, float);
void SpriteHandle_SetPos(int, float, float);
void ReleaseResource(int);
void SpriteAnim_SetFlag(RefillSprite *, int);
unsigned char SpriteAnim_Sample(RefillSprite *, int, void *);
unsigned char PlayerData_HasItem(PlayerData *, int, int);
int isJapanese();
void TexMgr_SetTexture(TextManager *, const char *, ...);
void TexMgr_SetPos(TextManager *, float, float);
void TexMgr_ApplyAlign(TextManager *);
void UiSE_Decide();
void UiSE_KeyPress();
void UiSE_Decide2();
void UiSE_CursorMove();
void UiSE_SelectChange();
void clTimerDisp_SetTime(RefillSingleton *, float);
void SpriteAnimHandle_Flush(void *);
// Sprite-group descriptors (.sdata 0x806D0728..0x806D0784), in address order.
int ItemSelectState_data_806D0728 = 81;
int ItemSelectState_data_806D072C = 88;
int ItemSelectState_data_806D0730 = 87;
int ItemSelectState_data_806D0734 = 419;
float ItemSelectState_data_806D0738 = 180.0f;
int ItemSelectState_data_806D073C = 73;
int ItemSelectState_data_806D0740 = 424;
int ItemSelectState_data_806D0744 = 423;
int ItemSelectState_data_806D0748 = 415;
int ItemSelectState_data_806D074C = 415;
int ItemSelectState_data_806D0750 = 415;
int ItemSelectState_data_806D0754 = 156;
int clFlowItem_Update_data_806D0758 = 77;
int ItemSelectState_data_806D075C = 63;
int ItemSelectState_data_806D0760 = 63;
int ItemSelectState_data_806D0764 = 421;
int ItemSelectState_data_806D0768 = 417;
int ItemSelectState_data_806D076C = 425;
int ItemSelectState_data_806D0770 = 414;
int ItemSelectState_data_806D0774 = 414;
int ItemSelectState_data_806D0778 = 414;
int clFlowItem_Init_data_806D077C = 74;
int clFlowItem_Init_data_806D0780 = 116;
extern const float lbl_806DB888, lbl_806DB88C, lbl_806DB890, lbl_806DB894, lbl_806DB89C;
extern const float lbl_806DB8A0, lbl_806DB8A4, lbl_806DB8A8, lbl_806DB8CC, lbl_806DB8D4;
extern const float lbl_806DB8D8, lbl_806DB8DC, lbl_806DB8E0, lbl_806DB8E4, lbl_806DB8E8;
extern const float lbl_806DB8EC, lbl_806DB8F0, lbl_806DB8F4, lbl_806DB8FC, lbl_806DB900;
extern const float lbl_806DB904, lbl_806DB908, lbl_806DB90C, lbl_806DB910, lbl_806DB914;
extern const float lbl_806DB918, lbl_806DB91C, lbl_806DB920, lbl_806DB924, lbl_806DB928;
extern const float lbl_806DB92C, lbl_806DB930, lbl_806DB934, lbl_806DB938, lbl_806DB93C;
extern const float lbl_806DB940, lbl_806DB944, lbl_806DB948, lbl_806DB94C, lbl_806DB950;
extern const float lbl_806DB954, lbl_806DB958, lbl_806DB95C, lbl_806DB960, lbl_806DB964;
extern const float lbl_806DB968;
extern const char lbl_806DB8F8[4];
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
            SpriteAnimHandle_Destroy(this->groups[i], 1);
            this->groups[i] = 0;
        }
    }
    SpriteHandle_Destroy(this->handle);
    ReleaseResource(0x192A);
    ReleaseResource(0x192C);
}

static inline int ChoiceColumn(const RefillChoice *choice) { return choice->column; }
static inline RefillSprite *GroupSprite(void *group) { return ((RefillGroup *)group)->sprite; }
static inline int RefillItem(int column, int row) {
    int character = g_characterId;
    if (character < 0) character = 0;
    if (character >= 13) character = 0;
    if (column >= 10) return ItemUnlock_Get(character, row);
    const int (*items)[10] = ItemSelectState_rodata_803DC180;
    return items[row][column];
}
static inline RefillChoice *GetRefillChoice(ItemSelectState *self) {
    return reinterpret_cast<RefillChoice *>(self->iconArray);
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
    SpriteAnimParamBlock_Reload(choice->groups[1], slot + 0x4e);
    int resource = (short)Item_GetDescriptorField0(PlayerData_ResolveUnlockedIdByIndex(playerData,
        GridItem(ItemSelectState_rodata_803DC180, choice->column, choice->row)), 0);
    SpriteAnimParamBlock_SetAnimParamCached(choice->groups[1], resources[slot], resource);
    SpriteAnimParamBlock_SetAnimParamCached(choice->groups[1], 0x13b9, resource);
    choice->slots[slot][0] = choice->column;
    choice->slots[slot][1] = choice->row;
    choice->count = slot + 1;
    choice->phase = 0;
}
static inline void WaitChoice(RefillChoice *choice) {
    if (choice->selected == 1) RefillChoice_MoveCursor(choice, 1);
    while (true) {
        if (choice->done == 1) break;
        RefillChoice_MoveCursor(choice, 1);
    }
}
static inline void SetRefillPosition(RefillSprite *sprite, float x, float y) {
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
    self->slots[self->slotIndex].row = column;
    self->slots[self->slotIndex].col = row;
    self->slots[self->slotIndex].item = RefillItem(column, row);
    int unlocked = PlayerData_ResolveUnlockedIdByIndex(playerData, self->slots[self->slotIndex].item);
    item = Item_GetDescriptorField0(unlocked, 0);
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
    float slide = lbl_806DB8D4 * (offset * lbl_806DB918);
    return slide + x;
}
static inline RefillSingleton *GetRefillSingleton() {
    return g_flowCardFader ? g_flowCardFader : (g_flowCardFader = new RefillSingleton);
}
static inline void ApplyFade(ItemSelectState *self, float fade) {
    int alpha = 255.0f * fade;
    SpriteHandle_SetCornerAlpha(self->sprites[1], alpha);
    SpriteHandle_SetCornerAlpha(self->sprites[2], alpha);
    SpriteHandle_SetActiveFlag(self->sprites[1], 1);
    SpriteHandle_SetActiveFlag(self->sprites[2], 1);
    unsigned int color = -256;
    color = (color & ~0xffU) | (alpha & 0xff);
    *(unsigned int *)(self->auxBuffer->data + 0x20) = color;
}
static inline int characterId() {
 int id=g_characterId; if(id<0) id=0; if(id>=13) id=0; return id;
}
static inline int portraitIndex() {
 if(g_characterId==0)return 0;
 else if(g_characterId==1)return 1;
 else if(g_characterId==8)return 2;
 else if(g_characterId==11)return 3;
 else if(g_characterId==3)return 4;
 else if(g_characterId==7)return 5;
 else if(g_characterId==10)return 6;
 else if(g_characterId==12)return 7;
 else if(g_characterId==9)return 8;
 else if(g_characterId==5)return 9;
 else if(g_characterId==2)return 10;
 else if(g_characterId==6)return 11;
 else if(g_characterId==4)return 12;
 else return 0;
}
static inline unsigned int MakeCell(unsigned int resource,const float *y) {
 ResCtrl cell;
 cell.resId=resource;cell.flag=1;cell.x=lbl_806DB8F0;cell.y=*y;cell.z=lbl_806DB8CC;
 cell.colors[0]=0xc3cdf0ff;cell.colors[1]=0xc3cdf0ff;cell.colors[2]=0xc3cdf0ff;cell.colors[3]=0xc3cdf0ff;
 cell.scaleX=lbl_806DB910;cell.scaleY=lbl_806DB910;
 return SpriteHandle_CreateDefault(&cell,6);
}
static inline void PresentationScale(RefillSprite *sprite, float scale) {
    sprite->sx = scale;
    sprite->sy = scale;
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
        *(unsigned int *)(self->texts[i][0]->data + 0x20) = title;
        *(unsigned int *)(self->texts[i][1]->data + 0x20) = color;
        *(unsigned int *)(self->texts[i][2]->data + 0x20) = color;
        *(unsigned int *)(self->texts[i][3]->data + 0x20) = color;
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
            const int *p=ItemGridState_Init_rodata_803DC174;
            for(j=0;j<3;++p,++j) {
                int candidate;
                candidate=*p;
                found=0;
                for (int k=0;k<3;++k) {
                    if (candidate==ids[k]) { found=1; break; }
                }
                if (!found) {id=ItemGridState_Init_rodata_803DC174[j];break;}
            }
        }
    } else id=player->selected[i];
    ids[i]=id;
    self->itemIndices[i]=id;
    self->resources[i]=Item_GetDescriptorField0(PlayerData_ResolveUnlockedIdByIndex(player,id),0);
}
static inline int ChoiceItem(RefillChoice *self) {
    int character = g_characterId;
    int row = self->row;
    int column = self->column;
    if (character < 0) character = 0;
    if (character >= 13) character = 0;
    if (column >= 10) return ItemUnlock_Get(character, row);
    return ItemSelectState_rodata_803DC180[row][column];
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
    resource = (short)Item_GetDescriptorField0(
        PlayerData_ResolveUnlockedIdByIndex(player, ChoiceItem(self)), 0);
    if (!self->done) resource = 0x1422;
    SpriteAnimParamBlock_SetAnimParamCached(self->groups[1], self->resource, resource);
    SpriteAnim_SetFlag(self->groups[1]->sprite, 1);
    self->resource = resource;
    return 1;
}
// ChoiceItem with the cursor read into locals by the caller (RefillChoice_Update phase 40).
static inline int ChoiceItemRC(int row, int column) {
    int character = g_characterId;
    if (character < 0) character = 0;
    if (character >= 13) character = 0;
    if (column >= 10) return ItemUnlock_Get(character, row);
    return ItemSelectState_rodata_803DC180[row][column];
}

/* ------------------------------------------------------------------ */
/* clFlowItem: the item-award flow scene that owns the selection.      */
/* ------------------------------------------------------------------ */

#include "game/types/clFlowProcess.h"

extern "C" {
extern int g_gameMode;
extern void SpriteAnim_Draw(void *obj);
extern void *TextRenderer_GetInstance(void);
extern void TextRenderer_Draw(void *ctx, void *item, int mode);
extern void *ItemDisplay_GetOrCreate(void);
extern void ItemDisplay_Draw(void *);
extern void ItemDisplay_Update(void *disp);
extern void ItemDisplay_Start(void *disp, int id);
extern void ItemDisplay_Destroy(void);
extern void clTimerDisp_Draw(RefillSingleton *wnd);
extern void clTimerDisp_dtor(RefillSingleton *wnd, int flag);
extern void SpriteHandle_ResetAll(void);
extern void DestroyRumbleController(void);
extern void SetRumbleOutput(int a, int b);
extern void SetRumbleMode(int a, int b, int c);
extern void RumbleUpdate(void);
extern void InitRumbleController(int mode);
extern void SetSyncTarget(int id);
extern void InitBGM(void);
extern void SetupBgSprites(int mode);
extern const float lbl_806DB898, lbl_806DB8AC, lbl_806DB8B8, lbl_806DB8BC;
extern const float lbl_806DB8C0, lbl_806DB8C4, lbl_806DB8C8, lbl_806DB8D0;
}

class clFlowItem : public clFlowProcess {
public:
    int frameCounter;                /* 0x04 */
    int subState;                    /* 0x08 */
    float fadeAlpha;                 /* 0x0C */
    int nextSceneId;                 /* 0x10 */
    ItemGridState *itemGrid;         /* 0x14 */
    ItemSelectState *itemSelection;  /* 0x18 */
    void *bgSpr[2];                  /* 0x1C */
    unsigned int hudSpr[4];          /* 0x24 */

    clFlowItem();
    virtual ~clFlowItem();
    virtual int Update();
    virtual void Draw();
}; /* size 0x34 */

static inline void ItemMsg_Destroy(void) {
    if (g_flowCardFader != 0) {
        clTimerDisp_dtor(g_flowCardFader, 1);
        g_flowCardFader = 0;
    }
}

static inline InputState *GetInput(void) {
    /* inverted-cond spelling: false arm (li 0) lays out first, matching the
     * target's bne-to-value branch shape */
    return SINGLETON_INSTANCE(g_pInputState);
}

/* Each sub-object draw is its own inline (IconPack / ItemGrid / ItemSelect):
 * the strength-reduced walker of a loop that is the last use of the inline's
 * parameter then reuses the parameter's register (no `mr` copy), as in the
 * target. Loop counters of later loops are separately scoped (`int k`): one
 * shared `i` merges their webs and shifts the callee-saved coloring. */
static inline void IconPack_Draw(IconPack *icons) {
    if (icons->mode < 3) {
        int i;
        for (i = 0; i < 4; i++) {
            if (icons->handles[i]) {
                SpriteAnim_Draw(GroupSprite(icons->handles[i]));
            }
        }
        void *ctx = TextRenderer_GetInstance();
        for (int k = 0; k < 4; k++) {
            if (icons->values[k]) {
                TextRenderer_Draw(ctx, icons->values[k], 6);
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
            if (GroupSprite(grid->groups[i])->alpha > lbl_806DB888) {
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
    IconPack_Draw(sel->iconArray);
}

/* The two selection-state updates are inline helpers taking the selection
 * pointer: a plain local `sel` gets its own web colored r24, while the
 * inlined parameter shares r31 with the &g_playerData cursor as in the
 * target. */
static inline void ItemSel_Begin(ItemSelectState *sel) {
    SpriteGroup_CreateOrInit(&sel->groups[0], &clFlowItem_Update_data_806D0758, 0, lbl_806DB88C, lbl_806DB890);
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

extern "C" void RefillChoice_Update(RefillChoice *self) {
    if (!self->active) return;
    if (self->count >= 3) return;
    int horizontal = 0;
    int vertical = 0;
    if (self->selected) {
        if (++self->timer == 15) {
            horizontal = 1;
            SpriteAnimParamBlock_Reload(self->groups[1], 0x51);
            SpriteAnim_SetFlag(self->groups[1]->sprite, 1);
            SpriteAnimParamBlock_SetAnimParamCached(self->groups[1], 0x17e4, self->count + 0x17e4);
            self->resource = 0x13b9;
            self->selected = 0;
        }
        self->phase = 0;
    } else {
        InputState *input = SINGLETON_INSTANCE(g_pInputState);
        horizontal = input->dir;
        if (input->held == 3) {
            vertical = ChoiceAdvanceRow(self);
        }
        if (horizontal + vertical) UiSE_CursorMove();
    }
    RefillChoice_MoveCursor(self, horizontal);
    if (self->done == 1) {
        if (++self->phase >= 40) {
            if (self->phase == 40) {
                PlayerData *player = ChoicePlayerData();
                ChoicePoint pos;
                // `group` (named, low vreg) and the named row/column locals are pushed
                // before `player` in the first simplify sweep, so `player` is coloured
                // after ChoiceAdvanceRow's `resource` and resource keeps r28.
                RefillGroup *group;
                SpriteAnim_Sample(self->groups[0]->sprite, 0x1ecd, &pos);
                TexMgr_SetPos(self->text[0], pos.x, pos.y);
                group = self->groups[0];
                SpriteAnim_Sample(group->sprite, 0x1ecf, &pos);
                TexMgr_SetPos(self->text[1], pos.x, pos.y);
                group = self->groups[0];
                SpriteAnim_Sample(group->sprite, 0x1ed1, &pos);
                TexMgr_SetPos(self->text[2], pos.x, pos.y);
                group = self->groups[0];
                SpriteAnim_Sample(group->sprite, 0x1ed3, &pos);
                TexMgr_SetPos(self->text[3], pos.x, pos.y);
                int row = self->row;
                int column = self->column;
                int descriptor = PlayerData_ResolveUnlockedIdByIndex(player, ChoiceItemRC(row, column));
                TexMgr_SetTexture(self->text[0], Item_GetLocalizedName(descriptor));
                TexMgr_SetTexture(self->text[1], Item_GetLocalizedAsset(descriptor, 0));
                TexMgr_SetTexture(self->text[2], Item_GetLocalizedAsset(descriptor, 1));
                TexMgr_SetTexture(self->text[3], Item_GetLocalizedAsset(descriptor, 2));
                SpriteAnimParamBlock_SetAnimParamCached(self->groups[0], 0x1ecf, 0x1ecd);
                SpriteAnimParamBlock_SetAnimParamCached(self->groups[0], 0x1ed1, 0x1ecd);
                SpriteAnimParamBlock_SetAnimParamCached(self->groups[0], 0x1ed3, 0x1ecd);
            }
            if (self->phase >= 45) self->phase = 45;
            float fade = (self->phase - lbl_806DB8A4) / lbl_806DB920;
            self->groups[0]->sprite->alpha = fade;
            int alpha = lbl_806DB894 * fade;
            unsigned int color = 0xffffff00 | (alpha & 0xff);
            *(unsigned int *)(self->text[0]->data + 0x20) = color;
            *(unsigned int *)(self->text[1]->data + 0x20) = color;
            *(unsigned int *)(self->text[2]->data + 0x20) = color;
            *(unsigned int *)(self->text[3]->data + 0x20) = color;
            *(unsigned int *)(self->text[0]->data + 0x20) = 0xe0202000 | (alpha & 0xff);
        }
    }
    if (self->groups[0] && (horizontal != 0 || vertical != 0)) {
        if (self->row > 2) SpriteAnimParamBlock_Reload(self->groups[0], 0x1a4);
        else SpriteAnimParamBlock_Reload(self->groups[0], 0x1a3);
        self->phase = 0;
        self->groups[0]->sprite->alpha = lbl_806DB888;
        *(unsigned int *)(self->text[0]->data + 0x20) = 0xffffff00;
        *(unsigned int *)(self->text[1]->data + 0x20) = 0xffffff00;
        *(unsigned int *)(self->text[2]->data + 0x20) = 0xffffff00;
        *(unsigned int *)(self->text[3]->data + 0x20) = 0xffffff00;
    }
    RefillChoice *cursor;
    const float *xs;
    const float *ys;
    int i;
    cursor = self;
    ys = choiceY;
    xs = choiceX;
    for (i = 0; i < 4; ++i, cursor = (RefillChoice *)((char *)cursor + 4)) {
        if (cursor->groups[0]) {
            RefillSprite *sprite = cursor->groups[0]->sprite;
            float y = ys[self->row];
            float x = xs[self->column];
            sprite->x = x;
            sprite->y = y;
            Sprite_AdvanceAnim(cursor->groups[0]->sprite, lbl_806DB8A8);
        }
    }
}

#pragma auto_inline off
extern "C" void RefillChoice_MoveCursor(RefillChoice *self, int step) {
    if (step) {
        PlayerData *player = &g_playerData;
        unsigned char occupied;
        do {
            self->column += step;
            if (self->column < 0) { self->column = 10; --self->row; }
            if (self->column > 10) { self->column = 0; ++self->row; }
            if (self->row < 0) self->row = 5;
            if (self->row > 5) self->row = 0;
            occupied = ChoiceOccupied(self);
        } while (occupied == 1);
        self->done = player->unlockFlags[ChoiceItem(self)];
        int resource = (short)Item_GetDescriptorField0(PlayerData_ResolveUnlockedIdByIndex(player,
            ChoiceItem(self)), 0);
        if (!self->done) resource = 0x1422;
        SpriteAnimParamBlock_SetAnimParamCached(self->groups[1], self->resource, resource);
        SpriteAnim_SetFlag(self->groups[1]->sprite, 1);
        self->resource = resource;
    }
}
#pragma auto_inline reset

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
    resource.x=lbl_806DB8DC; resource.y=lbl_806DB940; resource.z=lbl_806DB8CC;
    this->handle=SpriteHandle_CreateDefault(&resource,6);
    SpriteHandle_SetActiveFlag(this->handle,0);
    SpriteHandle_RecomputeCull(this->handle);

    for (row=0;row<3;++row) {
        for (col=0;col<4;++col) {
            this->texts[row][col]=new TextManager;
            TexMgr_SetTexture(this->texts[row][col],lbl_806DB8F8);
            *(float *)(this->texts[row][col]->data+0x22c)=lbl_806DB8A0;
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
            SpriteAnimParamBlock_Reload(self->groups[self->selected + 1], 0x1a8);
            SpriteAnimParamBlock_Reload(self->groups[other + 1], 0x1a7);
            PresentationScale(self->groups[self->selected + 1]->sprite, 1.0f);
            PresentationScale(self->groups[other + 1]->sprite, lbl_806DB964);
            PresentationParams(self);
            if (self->selected == 0) self->groups[6]->sprite->field1c = 0.0f;
            else self->groups[6]->sprite->field1c = lbl_806DB968 * ItemSelectState_data_806D0738;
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
            SpriteAnimParamBlock_Reload(self->groups[self->selected + 1], 0x59);
            if (self->selected == 1) PresentationParams(self);
            self->timer = 0;
            self->phase = 3;
        }
        break;
    }
    case 3:
        if (self->timer >= 7 && self->timer <= 15 && self->selected == 1) {
            int alpha = (int)(255.0f * (1.0f - (self->timer - 7) * lbl_806DB918));
            unsigned char current = *(unsigned int *)(self->texts[0][0]->data + 0x20);
            if ((unsigned char)alpha > current) alpha = current;
            SetTextAlpha(self, alpha);
        }
        if (self->timer == 15) {
            SpriteAnimParamBlock_Reload(self->groups[0], 0x48);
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
        if (self->groups[i]) Sprite_AdvanceAnim(self->groups[i]->sprite, lbl_806DB8A8);
    }
    SpriteHandle_RecomputeCull(self->handle);
}

extern "C" void ItemGrid_InitSprites(ItemGridState *self) {
    SpriteGroup_CreateOrInit(&self->groups[0], &ItemSelectState_data_806D073C, 0, lbl_806DB8DC, lbl_806DB940);
    SpriteGroup_CreateOrInit(&self->groups[1], &ItemSelectState_data_806D0740, 0, lbl_806DB944, lbl_806DB948);
    SpriteGroup_CreateOrInit(&self->groups[2], &ItemSelectState_data_806D0744, 0, lbl_806DB94C, lbl_806DB948);
    SpriteGroup_CreateOrInit(&self->groups[3], &ItemSelectState_data_806D0748, 0, lbl_806DB950, lbl_806DB954);
    SpriteGroup_CreateOrInit(&self->groups[4], &ItemSelectState_data_806D074C, 0, lbl_806DB8DC, lbl_806DB954);
    SpriteGroup_CreateOrInit(&self->groups[5], &ItemSelectState_data_806D0750, 0, lbl_806DB958, lbl_806DB954);
    SpriteGroup_CreateOrInit(&self->groups[6], &ItemSelectState_data_806D0754, 1, lbl_806DB95C, lbl_806DB960);
    self->groups[0]->sprite->layer = 6;
    self->groups[1]->sprite->layer = 6;
    self->groups[2]->sprite->layer = 6;
    self->groups[3]->sprite->layer = 6;
    self->groups[4]->sprite->layer = 6;
    self->groups[5]->sprite->layer = 6;
    self->groups[6]->sprite->layer = 6;
    PresentationScale(self->groups[2]->sprite, lbl_806DB964);
    PresentationScale(self->groups[6]->sprite, lbl_806DB910);
    SpriteAnimParamBlock_SetAnimParamCached(self->groups[3], 0x13b9, self->resources[0]);
    SpriteAnimParamBlock_SetAnimParamCached(self->groups[4], 0x13b9, self->resources[1]);
    SpriteAnimParamBlock_SetAnimParamCached(self->groups[5], 0x13b9, self->resources[2]);
    SpriteAnimSample pos;
    PlayerData *player = &g_playerData;
    for (int i = 0; i < 3; i++) {
        int group = i + 3;
        self->groups[group]->sprite->alpha = lbl_806DB888;
        SpriteAnimParamBlock_SetAnimParamCached(self->groups[group], 0x13b9, self->resources[i]);
        int item = PlayerData_ResolveUnlockedIdByIndex(player, self->itemIndices[i]);
        int field = Item_GetDescriptorFieldC(item);
        SpriteAnimParamBlock_SetAnimParamCached(self->groups[group], 0x1e1d, field < 0 ? -1 : field + 0x1e1d);
        field = Item_GetDescriptorField8(item);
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
        *(unsigned int *)(self->texts[i][0]->data + 0x20) = 0xffffff00;
        *(unsigned int *)(self->texts[i][1]->data + 0x20) = 0xffffff00;
        *(unsigned int *)(self->texts[i][2]->data + 0x20) = 0xffffff00;
        *(unsigned int *)(self->texts[i][3]->data + 0x20) = 0xffffff00;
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
 res.resId=0x17bb;res.flag=1;res.x=lbl_806DB88C;res.y=lbl_806DB890;res.z=lbl_806DB8CC;
 sprites[0]=SpriteHandle_CreateDefault(&res,5);
 ResCtrl_Clear(&res);
 res.resId=portraitIndex()+0x1d23;res.flag=1;res.x=lbl_806DB900;res.y=lbl_806DB924;res.z=lbl_806DB8CC;
 sprites[1]=SpriteHandle_CreateDefault(&res,6);
 for(int i=0;i<5;i++){SpriteHandle_SetActiveFlag(sprites[i],0);SpriteHandle_RecomputeCull(sprites[i]);}
 auxBuffer=new TextManager;
 if(!isJapanese())TexMgr_SetTexture(auxBuffer,"\x83\x41\x83\x43\x83\x65\x83\x80\x82\xf0\x82\x52\x82\xc2\x91\x49\x82\xf1\x82\xc5\x89\xba\x82\xb3\x82\xa2");
 else {*(float *)(auxBuffer->data+0x22c)=lbl_806DB928;TexMgr_SetTexture(auxBuffer,"3 items will be selected");}
 *(int *)(auxBuffer->data+0x18)=1;
 TexMgr_SetPos(auxBuffer,lbl_806DB92C,lbl_806DB930);TexMgr_ApplyAlign(auxBuffer);
 *(unsigned int *)(auxBuffer->data+0x20)=0xffffff00;
 unsigned int *table; float *ys; PlayerData *player; int row; int col;
 table=(unsigned int *)ItemSelectState_rodata_803DC180;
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
   if(player->unlockFlags[index]==1)resource=Item_GetDescriptorField0(PlayerData_ResolveUnlockedIdByIndex(player,index),0);
   itemSprites[idx]=MakeCell(resource,ys);
 }
 }
 ResCtrl_Clear(&res);
 res.tail[1]=1;res.tail[2]=1;res.tail[3]=1;
 res.resId=0x1e3d;res.flag=1;res.x=lbl_806DB8DC;res.y=lbl_806DB934;res.z=1.0f;
 res.scaleX=lbl_806DB938;res.scaleY=1.0f;
 sprites[3]=SpriteHandle_CreateDefault(&res,6);
 ResCtrl_Clear(&res);
 res.resId=0x17ed;res.flag=1;res.x=lbl_806DB900;res.y=lbl_806DB93C;res.z=lbl_806DB8CC;
 sprites[2]=SpriteHandle_CreateDefault(&res,6);
 {ResCtrl last;
 last.mode=2;last.width=lbl_806DB8D4;last.height=lbl_806DB8D8;last.flag=1;
 last.x=lbl_806DB8DC;last.y=lbl_806DB8E0;last.z=lbl_806DB8CC;
 last.colors[0]=0;last.colors[1]=0;last.colors[2]=0;last.colors[3]=0;
 sprites[4]=SpriteHandle_CreateDefault(&last,6);
 SpriteHandle_SetActiveFlag(sprites[4],0);SpriteHandle_RecomputeCull(sprites[4]);
 iconArray=new IconPack;}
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
    for(int i=0;i<9;i++) if(groups[i]) {SpriteAnimHandle_Destroy(groups[i],1);groups[i]=0;}
    for(int i=0;i<66;i++) {
        SpriteHandle_Destroy(itemSprites[i]);
        int character=characterId();
        int index;
        if(i%11>=10) index=ItemUnlock_Get(character,i/11);
        else index=ItemSelectState_rodata_803DC180[i/11][i%11];
        ReleaseResource(Item_GetDescriptorField0(PlayerData_ResolveUnlockedIdByIndex(player,index),0));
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
                SpriteAnimHandle_Destroy(self->groups[0], 1);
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
        self->fadeAlpha = lbl_806DB91C * (self->resultCode / lbl_806DB920);
        if (self->resultCode >= 5) self->phase = 2;
        SpriteHandle_SetCornerAlpha(self->sprites[4], (unsigned char)self->fadeAlpha);
        break;
    case 4:
        self->fadeAlpha = lbl_806DB91C * (lbl_806DB8CC - self->resultCode / lbl_806DB920);
        if (self->resultCode >= 5) {
            self->fadeAlpha = 0;
            self->phase = 5;
            SpriteHandle_SetActiveFlag(self->sprites[4], 0);
        }
        SpriteHandle_SetCornerAlpha(self->sprites[4], (unsigned char)self->fadeAlpha);
        break;
    case 5: {
        if (input->held == 1) {
            RefillChoice *choice = (RefillChoice *)self->iconArray;
            if (choice->selected == 0 && choice->done == 1) {
                i = ChoiceColumn(choice);
                row = choice->row;
                struct SlotsView { char padding[0x15c]; int slots[3][3]; };
                SlotsView *view = (SlotsView *)self;
                view->slots[self->slotIndex][0] = i;
                view->slots[self->slotIndex][1] = row;
                view->slots[self->slotIndex][2] = GridItem(ItemSelectState_rodata_803DC180, i, row);
                SelectChoice((RefillChoice *)self->iconArray, self->slotIndex, choiceResources);
                int item = Item_GetDescriptorField0(PlayerData_ResolveUnlockedIdByIndex(playerData,
                    view->slots[self->slotIndex][2]), 0);
                SpriteAnimParamBlock_SetAnimParamCached(self->groups[self->slotIndex + 3], 0x13b9, item);
                RefillSprite *sprite = GroupSprite(self->groups[self->slotIndex + 3]);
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
        clTimerDisp_SetTime(GetRefillSingleton(), lbl_806DB8A0);
        if (self->resultCode == 90) self->doneFlag = 1;
        break;
    }
    ++self->resultCode;
    RefillChoice_Update((RefillChoice *)self->iconArray);
    if (self->groups[8]) {
        GroupSprite(self->groups[8])->y = lbl_806DB89C * ((RefillChoice *)self->iconArray)->row + lbl_806DB8E8;
        GroupSprite(self->groups[7])->y = lbl_806DB89C * ((RefillChoice *)self->iconArray)->row + lbl_806DB8E8;
    }
    SpriteHandle_SetPos(self->sprites[3], lbl_806DB8DC, choiceY[((RefillChoice *)self->iconArray)->row]);
    /* the sprite-advance loops were written out here: separate counters
       declared last (k, m, q) give the target's saved-register order */
    for (k = 0; k < 9; ++k) {
        if (self->groups[k]) Sprite_AdvanceAnim(GroupSprite(self->groups[k]), lbl_806DB8A8);
    }
    for (m = 0; m < 66; ++m)
        SpriteHandle_RecomputeCull(self->itemSprites[m]);
    for (q = 0; q < 5; ++q)
        SpriteHandle_RecomputeCull(self->sprites[q]);
}

extern "C" void ItemSelect_InitSprites(ItemSelectState *self) {
    SpriteGroup_CreateOrInit(&self->groups[8], &ItemSelectState_data_806D075C, 1, lbl_806DB8E4, lbl_806DB8E8);
    SpriteGroup_CreateOrInit(&self->groups[7], &ItemSelectState_data_806D0760, 1, lbl_806DB8EC, lbl_806DB8E8);
    GroupSprite(self->groups[8])->layer = 6;
    GroupSprite(self->groups[7])->layer = 6;
    SpriteHandle_SetCornerAlpha(self->sprites[3], 255);
    SpriteHandle_SetActiveFlag(self->sprites[3], 1);
    RefillChoice *choice = (RefillChoice *)self->iconArray;
    SpriteGroup_CreateOrInit(&choice->groups[1], &ItemSelectState_data_806D0728, 1, lbl_806DB888, lbl_806DB888);
    SpriteGroup_CreateOrInit(&choice->groups[2], &ItemSelectState_data_806D072C, 1, lbl_806DB888, lbl_806DB888);
    SpriteGroup_CreateOrInit(&choice->groups[3], &ItemSelectState_data_806D0730, 1, lbl_806DB888, lbl_806DB888);
    SpriteGroup_CreateOrInit(&choice->groups[0], &ItemSelectState_data_806D0734, 0, lbl_806DB8F0, lbl_806DB8F4);
    choice->groups[1]->sprite->layer = 6;
    choice->groups[2]->sprite->layer = 6;
    choice->groups[3]->sprite->layer = 6;
    choice->groups[0]->sprite->layer = 6;
    if (PlayerData_HasItem(&g_playerData, 63, 0) == 1) {
        SpriteAnimParamBlock_SetAnimParamCached(choice->groups[1], 0x13b9, 0x13be);
        choice->resource = 0x13be;
    }
    choice->groups[0]->sprite->alpha = lbl_806DB888;
    int i;
    RefillChoice *cursor = choice;
    for (i = 0; i < 4; ++i, cursor = (RefillChoice *)((char *)cursor + 4)) {
        cursor->text[0] = new TextManager;
        TexMgr_SetTexture(cursor->text[0], lbl_806DB8F8);
        *(float *)(cursor->text[0]->data + 0x22c) = lbl_806DB8A0;
        TexMgr_ApplyAlign(cursor->text[0]);
    }
    choice->phase = 0;
    choice->active = 1;
    self->resultCode = 0;
    self->phase = 4;
    SpriteGroup_CreateOrInit(&self->groups[1], &ItemSelectState_data_806D0764, 0, lbl_806DB888, lbl_806DB8FC);
    SpriteGroup_CreateOrInit(&self->groups[2], &ItemSelectState_data_806D0768, 0, lbl_806DB900, lbl_806DB904);
    SpriteGroup_CreateOrInit(&self->groups[6], &ItemSelectState_data_806D076C, 0, lbl_806DB908, lbl_806DB90C);
    SpriteGroup_CreateOrInit(&self->groups[3], &ItemSelectState_data_806D0770, 0, lbl_806DB8F0, lbl_806DB8F4);
    SpriteGroup_CreateOrInit(&self->groups[4], &ItemSelectState_data_806D0774, 0, lbl_806DB8F0, lbl_806DB8F4);
    SpriteGroup_CreateOrInit(&self->groups[5], &ItemSelectState_data_806D0778, 0, lbl_806DB8F0, lbl_806DB8F4);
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
    RefillSprite *sprite = GroupSprite(self->groups[3]);
    sprite->sx = lbl_806DB910; sprite->sy = lbl_806DB910;
    sprite = GroupSprite(self->groups[4]);
    sprite->sx = lbl_806DB910; sprite->sy = lbl_806DB910;
    sprite = GroupSprite(self->groups[5]);
    sprite->sx = lbl_806DB910; sprite->sy = lbl_806DB910;
}

extern "C" void ItemSelect_FillRemainingSlots(ItemSelectState *self) {
    PlayerData *playerData = &g_playerData;
    while (self->slotIndex < 3) {
        int slot = self->slotIndex;
        RefillChoice *pending = GetRefillChoice(self);
        CompletePending(pending, slot);
        const RefillChoice *choice = reinterpret_cast<const RefillChoice *>(self->iconArray);
        int row, item;
        int column = RecordRefill(self, playerData, choice, row, item);
        SpriteAnimParamBlock_SetAnimParamCached(self->groups[self->slotIndex + 3], 0x13b9, item);
        SetRefillPosition(((RefillGroup *)self->groups[self->slotIndex + 3])->sprite,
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
    this->fadeAlpha = lbl_806DB8A0;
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
    SpriteGroup_CreateOrInit(&this->bgSpr[1], &clFlowItem_Init_data_806D077C, 1, lbl_806DB8B8, lbl_806DB8BC);
    SpriteGroup_CreateOrInit(&this->bgSpr[0], &clFlowItem_Init_data_806D0780, 1, lbl_806DB8C0, lbl_806DB8C4);
    GroupSprite(this->bgSpr[1])->layer = 6;
    GroupSprite(this->bgSpr[0])->layer = 6;
    {
        ResCtrl desc;
        desc.resId = 0x1875;
        desc.flag = 1;
        desc.x = lbl_806DB8C8;
        desc.y = lbl_806DB8BC;
        desc.z = lbl_806DB8CC;
        this->hudSpr[1] = SpriteHandle_CreateDefault(&desc, 6);
        ResCtrl_Clear(&desc);
        desc.resId = 0x1874;
        desc.flag = 1;
        desc.x = lbl_806DB8D0;
        desc.y = lbl_806DB8BC;
        desc.z = lbl_806DB8CC;
        this->hudSpr[0] = SpriteHandle_CreateDefault(&desc, 6);
        ResCtrl_Clear(&desc);
        desc.mode = 2;
        desc.width = lbl_806DB8D4;
        desc.height = lbl_806DB8D8;
        desc.flag = 1;
        desc.x = lbl_806DB8DC;
        desc.y = lbl_806DB8E0;
        desc.z = lbl_806DB8CC;
        desc.colors[0] = 0;
        desc.colors[1] = 0;
        desc.colors[2] = 0;
        desc.colors[3] = 0;
        this->hudSpr[2] = SpriteHandle_CreateDefault(&desc, 5);
        SpriteHandle_SetActiveFlag(this->hudSpr[2], 0);
        SpriteHandle_RecomputeCull(this->hudSpr[2]);
        ResCtrl_Clear(&desc);
        desc.mode = 2;
        desc.width = lbl_806DB8D4;
        desc.height = lbl_806DB8D8;
        desc.flag = 1;
        desc.x = lbl_806DB8DC;
        desc.y = lbl_806DB8E0;
        desc.z = lbl_806DB8CC;
        desc.colors[0] = 0;
        desc.colors[1] = 0;
        desc.colors[2] = 0;
        desc.colors[3] = 0;
        this->hudSpr[3] = SpriteHandle_CreateDefault(&desc, 7);
        SpriteHandle_SetActiveFlag(this->hudSpr[3], 0);
        SpriteHandle_RecomputeCull(this->hudSpr[3]);
        GetRefillSingleton();
        GetRefillSingleton()->state = 6;
        ItemDisplay_GetOrCreate();
        ItemDisplay_Start(ItemDisplay_GetOrCreate(), 0x1AE6);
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
    GetRefillSingleton()->state = 4;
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
            alpha = (int)(lbl_806DB894 * ((float)this->frameCounter / lbl_806DB898));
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
                this->fadeAlpha = lbl_806DB89C;
                SetRumbleOutput(1, 1);
            } else {
                this->subState = 2;
                ItemGrid_InitSprites(this->itemGrid);
                ItemSel_Ready(this->itemSelection);
                this->fadeAlpha = lbl_806DB898;
            }
            SetRumbleOutput(0, 1);
        }
        break;
    case 2:
        flag = this->itemGrid->selected;
        if (this->fadeAlpha <= lbl_806DB888) {
            flag = 1;
            this->itemGrid->automatic = 1;
        }
        if (this->itemGrid->done == 1) {
            if (flag == 0) {
                this->subState = 3;
                ItemSelect_InitSprites(this->itemSelection);
                this->fadeAlpha = lbl_806DB89C;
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
        if (this->fadeAlpha <= lbl_806DB888) {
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
        this->fadeAlpha = lbl_806DB8A0;
        clTimerDisp_SetTime(GetRefillSingleton(), lbl_806DB8A0);
        SpriteHandle_SetCornerAlpha(this->hudSpr[3],
                                    (int)(lbl_806DB894 * ((float)this->frameCounter / lbl_806DB8A4)));
        if (this->frameCounter >= 0x28) {
            if (g_gameMode == 2) {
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
            Sprite_AdvanceAnim(GroupSprite(this->bgSpr[i]), lbl_806DB8A8);
        }
    }
    for (i = 0; i < 4; i++) {
        SpriteHandle_RecomputeCull(this->hudSpr[i]);
    }
    ItemSelect_Update(this->itemSelection);
    if (this->itemGrid) {
        ItemGrid_Update(this->itemGrid);
    }
    if (this->fadeAlpha > lbl_806DB888) {
        this->fadeAlpha = this->fadeAlpha - lbl_806DB8AC;
        if (this->fadeAlpha < lbl_806DB888) {
            this->fadeAlpha = lbl_806DB8A0;
        }
        clTimerDisp_SetTime(GetRefillSingleton(), this->fadeAlpha);
    }
    ItemDisplay_Update(ItemDisplay_GetOrCreate());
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
    ItemDisplay_Draw(ItemDisplay_GetOrCreate());
    clTimerDisp_Draw(GetRefillSingleton());
}
