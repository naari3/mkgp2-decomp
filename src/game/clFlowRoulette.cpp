/* clFlowRoulette: the item roulette flow scene (a clFlowProcess). Three slot
   reels spin through weighted item tables; the player (or the timer) stops
   them one after another and the picks are kept for the race.

   One original TU, 0x801CB620..0x801CCAAC. Its .data starts with the three
   weighted tables and their pointer array, then the base list and __vt__9clCGameKP;
   .rodata holds the table sizes and then the RTTI names; .sdata the sprite
   group descriptors and then the two RTTI records. Built with GC/2.6
   -RTTI on -rostr -inline deferred,auto, so the compiler emits the __vt__9clCGameKP,
   base list and RTTI, and generates the functions last to first: they are
   defined below in reverse address order. The weak FlowChildOwner dtor
   (dtor_801CCA30) is emitted right after the constructor, which needs it for
   its exception cleanup. */
#include "game/types/size_t.h"
#include "game/types/PlayerData.h"
#include "game/types/clFlowProcess.h"
#include "game/types/InputState.h"
#include "game/types/SpriteNodeInfo.h"

void *operator new(size_t);
void operator delete(void *) throw();

struct Sprite {
    int pad_0, layer, pad_8;
    float x, y;
    char pad14[0x20 - 0x14];
    float alpha;
};
/* Sprite group handle; deleting it is SpriteAnimHandle_Destroy(p, 1). */
struct SpriteAnimHandle {
    Sprite *sprite;
    ~SpriteAnimHandle();
};
struct ResCtrl {
    int resource, pad_4, pad_8, pad_C;
    unsigned char enabled, pad11[3];
    float x, y, z;
    unsigned char tail[0x38];
    ResCtrl();
    ~ResCtrl() {}
};
/* Text label: color at 0x20, fade at 0x22C. */
struct TexMgr {
    unsigned char pad0[0x20];
    unsigned int color;
    unsigned char pad24[0x208];
    float fade;
    TexMgr();
    ~TexMgr() {}
};
struct FlowChild {
    unsigned char storage[0x20];
    FlowChild(int, int, int, int, int);
    ~FlowChild();
};
struct FlowChildOwner {
    FlowChild *payload;
    FlowChildOwner() : payload(new FlowChild(0x74, -1, 0x1875, -1, 5)) {}
    ~FlowChildOwner() throw() { delete payload; }
};
struct WeightedEntry { int id, weight; };

extern "C" {
extern int g_characterId;
extern int g_gameMode;
extern PlayerData g_playerData;
extern InputState *g_pInputState;
extern unsigned char g_roundItemChoices[4];
extern const float lbl_806D9DB0, lbl_806D9DB4, lbl_806D9DB8, lbl_806D9DBC, lbl_806D9DC0, lbl_806D9DC4;
extern const float lbl_806D9DD0, lbl_806D9DD4, lbl_806D9DD8, lbl_806D9DDC, lbl_806D9DE0, lbl_806D9DE4;
extern const float lbl_806D9DE8, lbl_806D9DEC, lbl_806D9DF0, lbl_806D9DF4, lbl_806D9DF8;
extern const float lbl_806D9E04, lbl_806D9E08, lbl_806D9E0C, lbl_806D9E10, lbl_806D9E14, lbl_806D9E18, lbl_806D9E1C;
extern const char lbl_806D9DFC[5];
void SetSyncTarget(int);
int InitBGM();
int SetupBgSprites(unsigned char);
void *ItemDisplay_GetOrCreate();
void ItemDisplay_Start(void *, int);
void ItemDisplay_Update(void *);
void ItemDisplay_Stop(void *);
void ItemDisplay_Destroy();
unsigned char PreloadResource(int);
void TexMgr_SetTexture(TexMgr *, const char *, ...);
void TexMgr_Apply(TexMgr *);
void TexMgr_ApplyAlign(TexMgr *);
void TexMgr_SetPos(TexMgr *, float, float);
void SpriteGroup_CreateOrInit(SpriteAnimHandle **, const int *, int, float, float);
void SpriteAnimParamBlock_Reload(SpriteAnimHandle *, int);
void SpriteAnimParamBlock_SetAnimParamCached(SpriteAnimHandle *, int, int);
void SpriteAnimParamBlock_SetKey(SpriteAnimHandle *, int, int);
void ResCtrl_Clear(ResCtrl *);
int SpriteHandle_CreateDefault(ResCtrl *, int);
void SpriteHandle_SetActiveFlag(int, int);
void SpriteHandle_SetCornerAlpha(int, int);
void SpriteHandle_RecomputeCull(int);
void SpriteHandle_Destroy(int);
unsigned char Sprite_AdvanceAnim(Sprite *, float);
void Sprite_SetAnimTime(Sprite *, float);
float SpriteAnim_GetLength(Sprite *);
float SpriteAnim_GetTime(Sprite *);
void SpriteAnim_SetFlag(Sprite *, int);
unsigned char SpriteAnim_Sample(Sprite *, int, SpriteNodeInfo *);
void SpriteAnim_Draw(Sprite *);
void fn_801A0550(Sprite *);
void TextRenderer_Draw(void *, void *, int);
void *TextRenderer_GetInstance(void);
void ItemDisplay_Draw(void *);
int ItemUnlock_Get(int, int);
int PlayerData_ResolveUnlockedIdByIndex(void *, int);
void SpritePairOwner_SetFrontPos(FlowChild *, float, float);
void SpritePairOwner_SetFrontHandlePos(FlowChild *, float, float);
void SpritePairOwner_Draw(FlowChild *);
void SpritePairOwner_Tick(FlowChild *);
unsigned int OSGetTick();
void Rand_SetSeedDebug(unsigned int);
int Rand15();
const char *Item_GetLocalizedName(int);
const char *Item_GetLocalizedAsset(int, int);
int Item_GetDescriptorField0(int, unsigned char *);
int Item_GetDescriptorFieldC(int);
int Item_GetDescriptorField8(int);
int InitRumbleController(unsigned char);
void SetRumbleMode(int, int, int);
void RumbleUpdate(void);
void UI_PlaySeDecide(void);
void UI_PlaySeClSound4D();
void UI_PlaySeToggle(int);
void SetRumbleOutput(int, int);
void DestroyRumbleController();
unsigned char FlowTimer_Set(float);
void FlowTimer_UpdateDigits(void);
void SpriteHandle_ResetAll();

/* Weighted item tables of the three reels (id < 0: the character's own
   unlocked items, resolved through unlocked[]). */
WeightedEntry data_8049AFD0_data_8049AFD0[10] = {
    {43, 15}, {45, 14}, {93, 0}, {92, 14}, {91, 14},
    {57, 14}, {113, 12}, {114, 0}, {115, 12}, {58, 5},
};
WeightedEntry data_8049AFD0_data_8049B020[16] = {
    {60, 9}, {148, 9}, {147, 9}, {149, 9}, {152, 9}, {85, 9}, {108, 9}, {61, 9},
    {78, 8}, {62, 8}, {-4, 2}, {-6, 2}, {46, 2}, {48, 2}, {49, 2}, {47, 2},
};
WeightedEntry data_8049AFD0_data_8049B0A0[18] = {
    {50, 5}, {70, 5}, {105, 5}, {74, 5}, {64, 9}, {80, 9}, {151, 9}, {150, 9},
    {-3, 2}, {8, 8}, {-2, 2}, {28, 5}, {25, 5}, {29, 5}, {36, 2}, {153, 5},
    {44, 5}, {157, 5},
};
WeightedEntry *clFlowItemSelect_Init_data_8049B130[3] = {
    data_8049AFD0_data_8049AFD0,
    data_8049AFD0_data_8049B020,
    data_8049AFD0_data_8049B0A0,
};
const int clFlowItemSelect_Init_rodata_8039B3C8[3] = {10, 16, 18};
/* Sprite-group descriptors (.sdata 0x806CFE08..0x806CFE1C). */
int clFlowItemSelect_Init_data_806CFE08 = 415;
int clFlowItemSelect_Init_data_806CFE0C = 415;
int clFlowItemSelect_Init_data_806CFE10 = 415;
int clFlowItemSelect_Init_data_806CFE14 = 71;
int clFlowItemSelect_Update_data_806CFE18 = 85;
}

static inline int resolve_item(int id, const int *unlocked)
{
    switch (id) {
    case -2: return unlocked[1];
    case -3: return unlocked[2];
    case -4: return unlocked[0];
    case -5: return unlocked[3];
    case -6: return unlocked[4];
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
};

class clFlowRoulette : public clFlowProcess {
public:
    int selected[3];             /* 0x04 */
    int intro;                   /* 0x10 */
    int countdown;               /* 0x14 */
    int ticks;                   /* 0x18 */
    int stage;                   /* 0x1C */
    float timeLeft;            /* 0x20 */
    ResCtrl resource;            /* 0x24 */
    int result;                  /* 0x7C */
    SpriteAnimHandle *groups[5]; /* 0x80: three reels, frame, prompt */
    int sprite[1];               /* 0x94 */
    TexMgr *textures[3][4];      /* 0x98 */
    int unlocked[5];             /* 0xC8 */
    RandomState *random[3];      /* 0xDC */
    FlowChildOwner child;        /* 0xE8 */

    clFlowRoulette();
    virtual ~clFlowRoulette();
    virtual int Update();
    virtual void Draw();
    int Decide();
    void CommitSlotAnim(int slot, int item);
};

static inline InputState *input_state()
{
    if (g_pInputState == 0) return 0;
    return g_pInputState;
}
static inline void StopRoll(RandomState *roll) {
    UI_PlaySeToggle(0); roll->active = 1; roll->last = roll->selected;
}

/* clFlowRoulette::clFlowRoulette @ 0x801CC2EC */
clFlowRoulette::clFlowRoulette() : timeLeft(lbl_806D9DF8)
{
    int i, j, character;
    SetSyncTarget(0x22);
    for (i = 0; i < 3; ++i)
        for (j = 0; j < 4; ++j) textures[i][j] = 0;
    for (i = 0; i < 3; ++i) {
        for (int j = 0; j < 4; ++j) {
            textures[i][j] = new TexMgr;
            TexMgr_SetTexture(textures[i][j], lbl_806D9DFC);
        }
        textures[i][1]->fade = lbl_806D9DF8;
        textures[i][2]->fade = lbl_806D9DF8;
        textures[i][3]->fade = lbl_806D9DF8;
    }
    if (input_state()) {
        InputState* input = input_state();
        input->enabled = 1;
        input->held = 0;
        input->edge = 0;
    }
    InitBGM();
    SetupBgSprites(1);
    ItemDisplay_GetOrCreate();
    ItemDisplay_Start(ItemDisplay_GetOrCreate(), 0x1AE7);
    PreloadResource(0x17AB);
    ticks = 0;
    stage = 0;
    result = -1;
    intro = 0;
    countdown = 0;
    selected[0] = 0x2B;
    selected[1] = 0x3D;
    selected[2] = 0x32;
    for (int i = 0; i < 5; ++i) groups[i] = 0;
    SpriteGroup_CreateOrInit(&groups[0], &clFlowItemSelect_Init_data_806CFE08, 0, lbl_806D9E04, lbl_806D9DD8);
    SpriteGroup_CreateOrInit(&groups[1], &clFlowItemSelect_Init_data_806CFE0C, 0, lbl_806D9DE4, lbl_806D9DD8);
    SpriteGroup_CreateOrInit(&groups[2], &clFlowItemSelect_Init_data_806CFE10, 0, lbl_806D9E08, lbl_806D9DD8);
    SpriteGroup_CreateOrInit(&groups[3], &clFlowItemSelect_Init_data_806CFE14, 0, lbl_806D9DE4, lbl_806D9E0C);
    for (i = 0; i < 3; ++i) {
        SpriteAnimParamBlock_SetAnimParamCached(groups[i], 0x1ECF, 0x1ECD);
        SpriteAnimParamBlock_SetAnimParamCached(groups[i], 0x1ED1, 0x1ECD);
        SpriteAnimParamBlock_SetAnimParamCached(groups[i], 0x1ED3, 0x1ECD);
        for (int j = 0; j < 4; ++j) {
            textures[i][j]->color = 0xFFFFFF00;
            TexMgr_ApplyAlign(textures[i][j]);
        }
    }
    ResCtrl local;
    ResCtrl_Clear(&local);
    local.resource = 0x17AB;
    local.enabled = 1;
    local.x = lbl_806D9DE4;
    local.y = lbl_806D9E0C;
    local.z = lbl_806D9DC0;
    sprite[0] = SpriteHandle_CreateDefault(&local, 5);
    if ((character = g_characterId) < 0 || character >= 13) character = 0;
    {
        PlayerData *pd = &g_playerData;
        for (i = 0; i < 5; ++i)
            unlocked[i] = PlayerData_ResolveUnlockedIdByIndex(pd, ItemUnlock_Get(character, i + 1));
    }
    SpritePairOwner_SetFrontPos(child.payload, lbl_806D9E10, lbl_806D9E14);
    SpritePairOwner_SetFrontHandlePos(child.payload, lbl_806D9E18, lbl_806D9E1C);
    ResCtrl_Clear(&resource);
    resource.resource = 0x17A3;
    Rand_SetSeedDebug((unsigned char)OSGetTick());
    for (i = 0; i < 3; ++i) {
        random[i] = new RandomState(clFlowItemSelect_Init_data_8049B130[i], clFlowItemSelect_Init_rodata_8039B3C8[i], unlocked);
        int sum = 0;
        int roll = Rand15() % 100 + 1;
        for (int j = 0; j < clFlowItemSelect_Init_rodata_8039B3C8[i]; ++j) {
            sum += clFlowItemSelect_Init_data_8049B130[i][j].weight;
            if (roll <= sum) {
                selected[i] = clFlowItemSelect_Init_data_8049B130[i][j].id;
                switch (selected[i]) {
                case -2: selected[i] = unlocked[1]; break;
                case -3: selected[i] = unlocked[2]; break;
                case -4: selected[i] = unlocked[0]; break;
                case -5: selected[i] = unlocked[3]; break;
                case -6: selected[i] = unlocked[4]; break;
                }
                if (selected[i] >= 0 && selected[i] < 0x115) {
                    random[i]->selected = selected[i];
                    break;
                }
            }
        }
    }
    for (i = 0; i < 3; ++i) {
        TexMgr_SetTexture(textures[i][0], Item_GetLocalizedName(selected[i]));
        TexMgr_SetTexture(textures[i][1], Item_GetLocalizedAsset(selected[i], 0));
        TexMgr_SetTexture(textures[i][2], Item_GetLocalizedAsset(selected[i], 1));
        TexMgr_SetTexture(textures[i][3], Item_GetLocalizedAsset(selected[i], 2));
        for (int j = 0; j < 4; ++j) TexMgr_Apply(textures[i][j]);
    }
    for (i = 0; i < 3; ++i) {
        for (j = 0; j < clFlowItemSelect_Init_rodata_8039B3C8[i]; ++j) {
            int id = clFlowItemSelect_Init_data_8049B130[i][j].id;
            PreloadResource(Item_GetDescriptorField0(id, 0));
            PreloadResource(Item_GetDescriptorFieldC(id) + 0x1E1D);
            PreloadResource(Item_GetDescriptorField8(id) + 0x17A3);
        }
    }
    PreloadResource(0x17AB);
    InitRumbleController(1);
}

/* clFlowRoulette::~clFlowRoulette @ 0x801CC104 */
clFlowRoulette::~clFlowRoulette()
{
    DestroyRumbleController();
    FlowTimer_Set(lbl_806D9DF8);
    ItemDisplay_Stop(ItemDisplay_GetOrCreate());
    ItemDisplay_Destroy();
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 4; ++j) {
            if (textures[i][j]) {
                delete textures[i][j];
                textures[i][j] = 0;
            }
        }
    }
    if (input_state()) {
        InputState* input = input_state();
        input->enabled = 0;
        input->held = 0;
        input->edge = 0;
    }
    g_roundItemChoices[0] = selected[0];
    g_roundItemChoices[1] = selected[1];
    g_roundItemChoices[2] = selected[2];
    for (int i = 0; i < 5; ++i) {
        if (groups[i]) {
            delete groups[i];
            groups[i] = 0;
        }
    }
    for (int i = 0; i < 1; ++i) SpriteHandle_Destroy(sprite[i]);
    for (int i = 0; i < 3; ++i) {
        if (random[i]) {
            delete random[i];
            random[i] = 0;
        }
    }
    SpriteHandle_ResetAll();
}

/* clFlowRoulette::Update @ 0x801CBD58 */
int clFlowRoulette::Update() {
    clFlowRoulette *self = this;
    clFlowRoulette *cursor;
    int i;
    RumbleUpdate();
    ++self->ticks;
    if (self->intro <= 15) {
        if (++self->intro >= 9) {
            SpriteHandle_SetActiveFlag(self->sprite[0], 1);
            SpriteHandle_SetCornerAlpha(self->sprite[0], (int)(lbl_806D9DBC * (((float)self->intro - lbl_806D9DD0) / lbl_806D9DD4)));
        } else {
            float alpha, y;
            UI_PlaySeDecide();
            y = lbl_806D9DDC * (float)(self->intro / 8) + lbl_806D9DD8;
            self->groups[0]->sprite->y = y;
            self->groups[1]->sprite->y = y;
            self->groups[2]->sprite->y = y;
            alpha = (float)self->intro * lbl_806D9DE0;
            self->groups[0]->sprite->alpha = alpha;
            self->groups[1]->sprite->alpha = alpha;
            self->groups[2]->sprite->alpha = alpha;
        }
        if (self->intro == 16) {
            SpriteAnimParamBlock_Reload(self->groups[3], 70);
            SpriteAnim_SetFlag(self->groups[3]->sprite, 1);
            if (self->stage == 0) {
                SpriteGroup_CreateOrInit(&self->groups[4], &clFlowItemSelect_Update_data_806CFE18, 1, lbl_806D9DE4, lbl_806D9DE8);
                self->groups[4]->sprite->layer = 6;
            }
            SpriteHandle_SetCornerAlpha(self->sprite[0], 255);
            self->timeLeft = lbl_806D9DEC;
            SetRumbleOutput(0, 1);
        }
    }
    for (i = 0, cursor = self; i < 3; ++i, cursor = (clFlowRoulette *)((char *)cursor + 4)) {
        RandomState *roll = cursor->random[0];
        int item, value;
        if (--roll->counter == 0 && roll->active != 1) {
            do {
                item = roll->table[Rand15() % roll->count].id;
                switch (item) {
                case -2: item = roll->unlocked[1]; break;
                case -3: item = roll->unlocked[2]; break;
                case -4: item = roll->unlocked[0]; break;
                case -5: item = roll->unlocked[3]; break;
                case -6: item = roll->unlocked[4]; break;
                }
            } while (item == roll->last);
            roll->last = item;
            roll->counter = 6;
        }
        item = cursor->random[0]->last;
        SpriteAnimParamBlock_SetKey(cursor->groups[0], 0x13b9, Item_GetDescriptorField0(item, 0));
        value = Item_GetDescriptorFieldC(item);
        SpriteAnimParamBlock_SetKey(cursor->groups[0], 0x1e1d, value < 0 ? -1 : value + 0x1e1d);
        value = Item_GetDescriptorField8(item);
        SpriteAnimParamBlock_SetKey(cursor->groups[0], 0x17a4, value < 0 ? -1 : value + 0x17a3);
    }
    clFlowRoulette *animCursor;
    for (i = 0, animCursor = self; i < 5; ++i, animCursor = (clFlowRoulette *)((char *)animCursor + 4)) {
        if (animCursor->groups[0]) Sprite_AdvanceAnim(animCursor->groups[0]->sprite, lbl_806D9DF0);
    }
    SpriteHandle_RecomputeCull(self->sprite[0]);
    SpritePairOwner_Tick(self->child.payload);
    if (self->stage <= 1) {
        self->timeLeft -= lbl_806D9DF4;
        if (self->timeLeft < lbl_806D9DB0) self->timeLeft = lbl_806D9DF8;
    } else self->timeLeft = lbl_806D9DF8;
    FlowTimer_Set(self->timeLeft);
    FlowTimer_UpdateDigits();
    ItemDisplay_Update(ItemDisplay_GetOrCreate());
    return self->Decide();
}

/* clFlowRoulette::Draw @ 0x801CBCAC. Local declaration order drives
   register allocation. */
void clFlowRoulette::Draw() {
    int k;
    void *ctx;
    int i;
    int j;

    for (k = 0; k < 5; k++) {
        if (this->groups[k]) SpriteAnim_Draw(this->groups[k]->sprite);
    }
    ctx = TextRenderer_GetInstance();
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 4; j++) TextRenderer_Draw(ctx, this->textures[i][j], 5);
    }
    SpritePairOwner_Draw(this->child.payload);
    ItemDisplay_Draw(ItemDisplay_GetOrCreate());
}

/* clFlowRoulette::Decide @ 0x801CB818: stop the reels one by one (button or
   timeout), fade the labels in, and return the next scene id (-1 = stay). */
int clFlowRoulette::Decide() {
    clFlowRoulette *self = this;
    if(self->result!=-1) return self->result;
    if(self->intro<=15) return -1;
    InputState *input=input_state();
    unsigned char automatic=0;
    if(self->timeLeft<=lbl_806D9DB0 && self->stage<2) automatic=1;
    if(input->held==1 || automatic) {
        SetRumbleMode(0,1,1);
        ++self->stage;
        if(self->stage==1) {
            if(self->groups[4]) {
                SpriteAnimParamBlock_Reload(self->groups[4],0x54);
                self->groups[4]->sprite->layer=6;
                SpriteAnim_SetFlag(self->groups[4]->sprite,0);
            }
            self->stage=2;
        }
        if(self->stage==2) {
            UI_PlaySeClSound4D();
            StopRoll(self->random[0]);
            self->CommitSlotAnim(0,self->selected[0]);
            self->countdown=180;
        }
        if(self->stage==3 && self->countdown>151) self->countdown=151;
        if(self->stage==4 && self->countdown>121) self->countdown=121;
    }
    if(self->countdown!=0) {
        if(lbl_806D9DB4==(float)--self->countdown) {
            StopRoll(self->random[1]);
            self->CommitSlotAnim(1,self->selected[1]);
            self->textures[0][0]->color=0xE02020FF;
            self->textures[0][1]->color=0xFFFFFFFF;
            self->textures[0][2]->color=0xFFFFFFFF;
            self->textures[0][3]->color=0xFFFFFFFF;
        } else if(lbl_806D9DB8==(float)self->countdown) {
            StopRoll(self->random[2]);
            self->CommitSlotAnim(2,self->selected[2]);
            self->textures[1][0]->color=0xE02020FF;
            self->textures[1][1]->color=0xFFFFFFFF;
            self->textures[1][2]->color=0xFFFFFFFF;
            self->textures[1][3]->color=0xFFFFFFFF;
            SpriteAnimParamBlock_Reload(self->groups[3],0x45);
            SpriteHandle_SetCornerAlpha(self->sprite[0],0);
        } else if(self->countdown==0) {
            SetRumbleOutput(0,0);
            if(g_gameMode==0) self->result=37;
            else self->result=39;
        }
        if(self->countdown<=170 && self->countdown>=160) {
            unsigned char alpha=(int)(lbl_806D9DBC*(lbl_806D9DC0-(float)(self->countdown-160)/lbl_806D9DC4));
            self->textures[0][0]->color=0xE0202000|alpha;
            self->textures[0][1]->color=0xFFFFFF00|alpha;
            self->textures[0][2]->color=0xFFFFFF00|alpha;
            self->textures[0][3]->color=0xFFFFFF00|alpha;
        } else if(self->countdown<=140 && self->countdown>=130) {
            unsigned char alpha=(int)(lbl_806D9DBC*(lbl_806D9DC0-(float)(self->countdown-130)/lbl_806D9DC4));
            self->textures[1][0]->color=0xE0202000|alpha;
            self->textures[1][1]->color=0xFFFFFF00|alpha;
            self->textures[1][2]->color=0xFFFFFF00|alpha;
            self->textures[1][3]->color=0xFFFFFF00|alpha;
        } else if(self->countdown<=110 && self->countdown>=100) {
            unsigned char alpha=(int)(lbl_806D9DBC*(lbl_806D9DC0-(float)(self->countdown-100)/lbl_806D9DC4));
            self->textures[2][0]->color=0xE0202000|alpha;
            self->textures[2][1]->color=0xFFFFFF00|alpha;
            self->textures[2][2]->color=0xFFFFFF00|alpha;
            self->textures[2][3]->color=0xFFFFFF00|alpha;
        }
    }
    return self->result;
}

/* clFlowRoulette::CommitSlotAnim @ 0x801CB620: rebuild the slot's sprite
   animation keys from the item descriptor, recolour the slot's four labels,
   and pin each label to its layout anchor (evaluated at the anim's end time,
   then the anim time is restored). */
void clFlowRoulette::CommitSlotAnim(int slot, int item)
{
    Sprite *sprite;
    float savedTime;
    SpriteNodeInfo pos;
    int n;
    int i;

    SpriteAnimParamBlock_Reload(this->groups[slot], 0x53);
    fn_801A0550(this->groups[slot]->sprite);
    SpriteAnimParamBlock_SetKey(this->groups[slot], 0x13B9, Item_GetDescriptorField0(item, 0));
    n = Item_GetDescriptorFieldC(item);
    SpriteAnimParamBlock_SetKey(this->groups[slot], 0x1E1D, n < 0 ? -1 : n + 0x1E1D);
    n = Item_GetDescriptorField8(item);
    SpriteAnimParamBlock_SetKey(this->groups[slot], 0x17A4, n < 0 ? -1 : n + 0x17A3);

    for (i = 0; i < 4; i++) {
        this->textures[slot][i]->color = 0xFFFFFF00;
    }
    this->textures[slot][0]->color = 0xE0202000;

    savedTime = SpriteAnim_GetTime(this->groups[slot]->sprite);
    sprite = this->groups[slot]->sprite;
    Sprite_SetAnimTime(sprite, SpriteAnim_GetLength(sprite));

    SpriteAnim_Sample(this->groups[slot]->sprite, 0x1ECD, &pos);
    TexMgr_SetPos(this->textures[slot][0], pos.x, pos.y);
    SpriteAnim_Sample(this->groups[slot]->sprite, 0x1ECF, &pos);
    TexMgr_SetPos(this->textures[slot][1], pos.x, pos.y);
    SpriteAnim_Sample(this->groups[slot]->sprite, 0x1ED1, &pos);
    TexMgr_SetPos(this->textures[slot][2], pos.x, pos.y);
    SpriteAnim_Sample(this->groups[slot]->sprite, 0x1ED3, &pos);
    TexMgr_SetPos(this->textures[slot][3], pos.x, pos.y);

    Sprite_SetAnimTime(this->groups[slot]->sprite, savedTime);
    SpriteAnimParamBlock_SetAnimParamCached(this->groups[slot], 0x1ECF, 0x1ECD);
    SpriteAnimParamBlock_SetAnimParamCached(this->groups[slot], 0x1ED1, 0x1ECD);
    SpriteAnimParamBlock_SetAnimParamCached(this->groups[slot], 0x1ED3, 0x1ECD);
}
