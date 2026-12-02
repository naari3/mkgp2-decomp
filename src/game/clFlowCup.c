
/* sdata symbols referenced from asm */
extern unsigned char lbl_806D12E4[1];
/* clFlowCup extab bundle: generated from target assembly. */
/*
 * clFlowCup_Draw   @ 0x801C7360 (0x3CC)
 * clFlowCup_Update @ 0x801C772C (0x11C8)
 * clFlowCup_Dtor   @ 0x801C88F4 (0x1C0)
 * clFlowCup_Init   @ 0x801C8AB4 (0x7D4)
 *
 * Keep fragment order equal to target extab/extabindex and .text order.
 */
#include "game/types/InputState.h"

struct CupSpr {
    unsigned char pad_00[0xC];
    float x;
    float y;
    float sx;
    float sy;
    float rot;
    float alpha;
    unsigned char pad_24[0xC];

    CupSpr(int id, int loop, float x, float y, float sx, float sy, float rot, float a);
    CupSpr(int id, int loop, int c);
};

struct CupSlot {
    int state;
    int timer;
    int frame;
    CupSpr *sprite;
};

struct CupPair {
    CupSpr *a;
    CupSpr *b;
};

#include "game/types/CupSide.h"
#include "game/types/PlayerData.h"

#include "game/types/clFlowProcess.h"

class clFlowCup : public clFlowProcess {
public:
    int round;
    int x08;
    int state;
    unsigned char advance;
    int timer;
    CupSpr *sprite18;
    CupSpr *sprite1C;
    CupSlot slots[9];
    CupSpr *music;
    int musicState;
    int musicB8;
    int musicSel;
    unsigned char showC0;
    int pairSel[4];
    float timeLeft;
    CupPair pairs[4];
    CupSpr *spriteF8;
    CupSpr *spriteFC;
    int handle100;
    int handle104;
    CupSpr *sprite108;
    CupSpr *sprite10C;
    unsigned char show110;
    unsigned char show111;
    float alpha114;
    unsigned char mode;
    float x11C;
    float x120;
    CupSpr *icons[9];
    CupSpr *sprite148;
    CupSpr *sprite14C;
    CupSpr *sprite150;
    unsigned char unlock154;
    unsigned char unlock155;

    clFlowCup();
    virtual ~clFlowCup();
    virtual int Update();
    virtual void Draw();
};

struct CupName {
    short id0;
    short id1;
    float xEn;
    float xJp;
};

struct CupMark {
    short x0;
    short id;
    float x;
    float y;
};

struct SpriteInfo {
    float x;
    float y;
    float pad8[3];
    float r;
    float g;
    float b;
    float a;
    float pad24[5];
};

#ifdef __cplusplus
extern "C" {
#endif
extern CupName clFlowCup_data_8049ADE4[];
extern const float lbl_806D9CA4;
extern InputState *g_pInputState;
extern int g_roundIndex;
void DestroyRumbleController(void);
void FlowTimer_Set(float);
void Sprite_Destroy(void *, int);
void MemoryManager_TimedFree(void *);
void ReleaseResource(int);
void SpriteSystem_ReleaseResources(void);
void __dt__13clFlowProcessFv(void *, int);

/* === extracted from auto_clFlowCup_Draw_text === */
/* Copy into the TU between forward decls and function bodies; */
/* keep emit order = target section layout (do not sort). */

/* --- extern decls: branch callees (bl/b targets) --- */
/* Open prototype (`extern void Foo();`) accepts any call signature; */
/* refine if the real prototype matters for header consumers. */
extern void SpriteAnim_Sample(void *spr, int id, SpriteInfo *out);
extern void SpriteAnim_Draw(void *spr);
extern void SprSlot_Commit(void);
extern void SprSlot_SetColor(float r, float g, float b, float a);
extern void SprSlot_SetScale(float sx, float sy);
extern void SprSlot_SetPos(float x, float y);
extern void SprSlot_Create(int id, int layer, int a, int b, int c);
extern int isJapanese(void);

/* --- extern decls: sda21-referenced data --- */
extern const float lbl_806D9C88;
extern const float lbl_806D9CA8;
extern const float lbl_806D9CAC;
extern const float lbl_806D9CB0;
extern const float lbl_806D9CB4;
extern const float lbl_806D9CB8;
extern const float lbl_806D9CBC;
extern const float lbl_806D9CC0;

/* --- extern decls: large-data refs (@ha/@l pairs) --- */
/* Open array (`[]`) avoids sda21 strict-mode link errors when a future */
/* promote rewrites the asm_fn to C and references the symbol as `arr[i]`. */
extern CupMark clFlowCup_data_8049AD58[];

/* --- function index (1 fns, .text 0x801C7360..0x801C772C) ---
 * [  0] 0x801C7360 size:0x3CC   global clFlowCup_Draw
 */

/* --- forward decls --- */
/* --- asm function bodies (.text order = fn address order) --- */
static inline void DrawSprite(void *spr) {
    if (spr != 0) {
        SpriteAnim_Draw(spr);
    }
}

static inline void DrawSide(clFlowCup *self) {
    if (self->sprite108 != 0 && self->show110 != 0) {
        SpriteAnim_Draw(self->sprite108);
    }
    if (self->sprite10C != 0 && self->show111 != 0) {
        SpriteAnim_Draw(self->sprite10C);
    }
}

CupMark clFlowCup_data_8049AD58[10] = {
    { 0x1777, 0x1780, 90.0f, 185.0f },
    { 0x1778, 0x1781, 161.0f, 263.0f },
    { 0x1779, 0x1782, 221.0f, 185.0f },
    { 0x177A, 0x1783, 292.0f, 263.0f },
    { 0x177B, 0x1784, 353.0f, 185.0f },
    { 0x177C, 0x1785, 424.0f, 263.0f },
    { 0x177D, 0x1786, 484.0f, 185.0f },
    { 0x177E, 0x1787, 555.0f, 263.0f },
    { 0x177F, 0x1787, 555.0f, 263.0f },
    { 0, 0, 0.0f, 0.0f },
};

short clFlowCup_Update_data_8049ADD0[10] = {
    0x1744, 0x1745, 0x1746, 0x1747, 0x1748, 0x1749, 0x174A, 0x174B, 0, 0,
};

CupName clFlowCup_data_8049ADE4[9] = {
    { 0x1758, 0x1729, 127.0f, 142.0f },
    { 0x1758, 0x172A, 117.0f, 137.0f },
    { 0x1759, 0x172B, 137.0f, 157.0f },
    { 0x1759, 0x172C, 102.0f, 102.0f },
    { 0x1759, 0x172D, 117.0f, 137.0f },
    { 0x175A, 0x172E, 132.0f, 152.0f },
    { 0x175A, 0x172F, 112.0f, 152.0f },
    { 0x175A, 0x1730, 132.0f, 162.0f },
    { 0, 0, 0.0f, 0.0f },
};


extern void InitBGM(void);
extern void InitRumbleController(int);
extern unsigned char IsCardValid(void);
extern void PCBComm_PackAndTriggerCardSnapshot(void);
extern void PreloadResource(int);
extern void SetSyncTarget(int);
extern void SetupBgSprites(int);
extern void SpriteSystem_EnsureInit(void);
extern int SpriteAnim_FindParam(CupSpr *spr, int id);
extern unsigned char PlayerData_HasReachedRound(void *data, int cc, int idx, int n);

extern const float lbl_806D9C78;
extern const float lbl_806D9CE4;
extern const float lbl_806D9CE8;
extern const float lbl_806D9CEC;
extern const float lbl_806D9CF0;
extern const float lbl_806D9CF4;
extern const float lbl_806D9CF8;
extern const float lbl_806D9CFC;
extern const float lbl_806D9D00;
extern const float lbl_806D9D04;




static inline InputState *input_state(void) {
    InputState *state = g_pInputState;

    if (state == 0) {
        return 0;
    }
    return state;
}

/* === clFlowCup_Update (C++) === */
extern void *Alloc(unsigned long size);
extern void CupTile_StateChange(clFlowCup *self, int idx, int mode);
extern void *GetInputManager(void);
extern void *InputMgr_GetPlayer(void *mgr, int idx);
extern void RumbleUpdate(void);
extern void SetCourseParams(int course, int a, int b, int c);
extern void SetRumbleMode(int a, int b, int c);
extern unsigned char Sprite_AdvanceAnim(CupSpr *spr, float step);
extern void Sprite_CreateWithParams(void *spr, int id, int loop, float x, float y, float sx, float sy, float rot, float a);
extern void Sprite_InitWithAnim(void *spr, int id, int loop, int c);
extern void Sprite_SetAnimParam(CupSpr *spr, int a, int b);
extern void Sprite_SetupAnim(CupSpr *spr, int id, int loop, int c);
extern void SetRumbleOutput(int a, int b);
extern void SpriteAnim_SetFlag(CupSpr *spr, int v);
extern void fn_801A0550(CupSpr *spr);
extern void PlayDecideSE(void);
extern void PlaySelectChangeSE(void);
extern void FlowCaption_Open(int a, int b, int c);
extern void FlowGuide_Close(void);
extern void FigureUnlocks_Refresh(clFlowCup *self, int round);
extern void FigureSlot_Tick(clFlowCup *self, int idx);
extern unsigned char PlayerData_AllCupsCleared3rd(PlayerData *data, int cc);

extern unsigned int g_ccClass;
extern signed char lbl_806D184C;
extern unsigned char lbl_806D184D;
extern const double lbl_806D9C68;
extern const float lbl_806D9C70;
extern const float lbl_806D9C74;
extern const float lbl_806D9C7C;
extern const float lbl_806D9C80;
extern const float lbl_806D9C90;
extern const float lbl_806D9C94;
extern const float lbl_806D9CA0;
extern const float lbl_806D9CC4;
extern const float lbl_806D9CC8;
extern const float lbl_806D9CCC;
extern const float lbl_806D9CD0;
extern const float lbl_806D9CD4;
extern const float lbl_806D9CD8;
extern const float lbl_806D9CDC;
extern const float lbl_806D9CE0;

extern PlayerData g_playerData;
const CupSide clFlowCup_Update_rodata_8039B228[8] = {
    { 52.0f, 192.0f, -130.0f, 132.0f, 192.0f, -50.0f },
    { 114.0f, 195.0f, 130.0f, 210.0f, 195.0f, 50.0f },
    { 183.0f, 192.0f, -130.0f, 263.0f, 192.0f, -50.0f },
    { 245.0f, 195.0f, 130.0f, 341.0f, 195.0f, 50.0f },
    { 315.0f, 192.0f, -130.0f, 395.0f, 192.0f, -50.0f },
    { 377.0f, 195.0f, 130.0f, 473.0f, 195.0f, 50.0f },
    { 446.0f, 192.0f, -130.0f, 526.0f, 192.0f, -50.0f },
    { 508.0f, 195.0f, 130.0f, 604.0f, 195.0f, 50.0f }
};
extern short clFlowCup_Update_data_8049ADD0[];

/* --- function index (1 fns, .text 0x801C772C..0x801C88F4) ---
 * [  0] 0x801C772C size:0x11C8  global clFlowCup_Update
 */

/* --- forward decls --- */


static inline void SetPairAlpha(clFlowCup *self, float a) {
    self->pairs[0].a->alpha = a;
    self->pairs[0].b->alpha = a;
    self->pairs[1].a->alpha = a;
    self->pairs[1].b->alpha = a;
    self->pairs[2].a->alpha = a;
    self->pairs[2].b->alpha = a;
    self->pairs[3].a->alpha = a;
    self->pairs[3].b->alpha = a;
    self->sprite1C->alpha = a;
    self->alpha114 = a;
}

static inline void PlayCupMusic(clFlowCup *self, int sel) {
    if (self->music != 0 && self->musicState == 1) {
        self->musicSel = sel;
        Sprite_SetupAnim(self->music, 0x183, 0, 0);
        Sprite_SetAnimParam(self->music, 0x1744, clFlowCup_Update_data_8049ADD0[self->musicSel]);
        fn_801A0550(self->music);
        SpriteAnim_SetFlag(self->music, 1);
    }
}

static inline void SetX(CupSpr *spr, float x) {
    spr->x = x;
}

static inline void SetPos(CupSpr *spr, float x, float y) {
    spr->x = x;
    spr->y = y;
}

static inline void SetScale(CupSpr *spr, float sx, float sy) {
    spr->sx = sx;
    spr->sy = sy;
}

static inline void UpdateSides(clFlowCup *self) {
    CupSpr *spr;

    FigureUnlocks_Refresh(self, self->round);
    self->show110 = 0;
    spr = self->sprite108;
    if (spr != 0) {
        SetPos(spr, clFlowCup_Update_rodata_8039B228[self->round].x0, clFlowCup_Update_rodata_8039B228[self->round].y0);
        self->sprite108->rot = lbl_806D9C68 * clFlowCup_Update_rodata_8039B228[self->round].rot0;
        SetScale(self->sprite108, lbl_806D9C70, lbl_806D9C70);
        if (self->round != 0 || self->mode == 1) {
            self->show110 = 1;
        }
    }
    self->show111 = 0;
    spr = self->sprite10C;
    if (spr != 0) {
        { float x = clFlowCup_Update_rodata_8039B228[self->round].x1; SetPos(spr, x, clFlowCup_Update_rodata_8039B228[self->round].y1); }
        self->sprite10C->rot = lbl_806D9C68 * clFlowCup_Update_rodata_8039B228[self->round].rot1;
        SetScale(self->sprite10C, lbl_806D9C70, lbl_806D9C70);
        if (self->round != 7) {
            self->show111 = 1;
        }
        if (self->mode == 0 && PlayerData_AllCupsCleared3rd(&g_playerData, g_ccClass) == 1) {
            self->show111 = 1;
        }
        if (self->mode == 0 && self->round == 6 && self->unlock154 == 0) {
            self->show111 = 0;
        }
        if (self->mode == 1 && self->round == 6 && self->unlock155 == 0) {
            self->show111 = 0;
        }
    }
}



/* === extracted from auto_clFlowCup_Dtor_text === */
/* Copy into the TU between forward decls and function bodies; */
/* keep emit order = target section layout (do not sort). */

/* --- extern decls: branch callees (bl/b targets) --- */
/* Open prototype (`extern void Foo();`) accepts any call signature; */
/* refine if the real prototype matters for header consumers. */

/* --- extern decls: sda21-referenced data --- */

/* --- extern decls: large-data refs (@ha/@l pairs) --- */
/* Open array (`[]`) avoids sda21 strict-mode link errors when a future */
/* promote rewrites the asm_fn to C and references the symbol as `arr[i]`. */

/* --- function index (1 fns, .text 0x801C88F4..0x801C8AB4) ---
 * [  0] 0x801C88F4 size:0x1C0   global clFlowCup_Dtor
 */

/* --- forward decls --- */
#pragma exceptions on


static inline int GetRound(clFlowCup *self) {
    int round = 0;
    if (self->mode == 1) {
        round = 4;
    }
    return round;
}


#pragma exceptions reset



/* === clFlowCup_Init (C++ ctor) === */
/* === .data 0x8049AD58..0x8049AE70 (owned by this TU) === */

#ifdef __cplusplus
}
#endif


struct CupIconDef {
    short anim;
    short id;
    float x;
    float y;
};



static inline void SetXY(CupSpr *s, float x, float y) {
    s->x = x;
    s->y = y;
}

static inline void SetScale(CupSpr *s, float v) {
    s->sx = v;
    s->sy = v;
}


#pragma exceptions reset


clFlowCup::clFlowCup() {
    int i;
    int count;
    SpriteSystem_EnsureInit();
    PCBComm_PackAndTriggerCardSnapshot();
    SetSyncTarget(0x15);
    PreloadResource(clFlowCup_data_8049ADE4[0].id0);
    PreloadResource(clFlowCup_data_8049ADE4[0].id1);
    PreloadResource(0x1736);
    PreloadResource(0x1AE3);
    PreloadResource(0x1777);
    PreloadResource(0x178B);
    PreloadResource(0x194C);
    PreloadResource(0x195E);
    PreloadResource(0x196F);
    PreloadResource(0x197C);
    PreloadResource(0x1780);
    PreloadResource(0x1794);
    PreloadResource(0x1744);
    PreloadResource(0x175E);
    PreloadResource(0x1EA2);
    PreloadResource(0x1EAA);
    PreloadResource(0x1EB2);
    PreloadResource(0x1EBA);
    PreloadResource(0x1863);
    PreloadResource(0x18BA);
    for (i = 0; i < 9; i++) {
        slots[i].state = 0;
        slots[i].timer = 0;
        slots[i].frame = 0;
        slots[i].sprite = 0;
    }
    round = 0;
    x08 = -1;
    state = 0;
    advance = 0;
    timer = 0;
    sprite18 = 0;
    music = 0;
    musicState = 0;
    sprite1C = 0;
    musicB8 = 0;
    showC0 = 0;
    alpha114 = lbl_806D9C80;
    timeLeft = lbl_806D9CD8;
    mode = PlayerData_AllCupsCleared3rd(&g_playerData, g_ccClass);
    spriteF8 = 0;
    spriteFC = 0;
    sprite108 = 0;
    sprite10C = 0;
    x120 = lbl_806D9C80;
    x11C = lbl_806D9C80;
    handle100 = 0;
    handle104 = 0;
    unlock154 = 0;
    unlock155 = 0;
    unlock154 = lbl_806D12E4[g_ccClass];
    if (mode == 1) {
        unlock154 = 1;
    }
    {
        PlayerData *pd = &g_playerData;
        int n = 0;
        for (int k = 1; k < 9; k++) {
            if (PlayerData_HasReachedRound(pd, g_ccClass, k, 7) == 1) {
                n++;
            }
        }
        count = n;
    }
    unlock155 = count >= 7;
    if (!IsCardValid()) {
        unlock154 = unlock155 = 1;
    }
    pairs[0].a = new CupSpr(0x186, 1, lbl_806D9CE4, lbl_806D9CE8, 1.0f, 1.0f, 0.0f, 0.0f);
    pairs[1].a = new CupSpr(0x187, 1, lbl_806D9CC8, lbl_806D9CE8, 1.0f, 1.0f, 0.0f, 0.0f);
    pairs[2].a = new CupSpr(0x188, 1, lbl_806D9CEC, lbl_806D9CE8, 1.0f, 1.0f, 0.0f, 0.0f);
    pairs[3].a = new CupSpr(0x189, 1, lbl_806D9CF0, lbl_806D9CE8, 1.0f, 1.0f, 0.0f, 0.0f);
    pairs[0].b = new CupSpr(0x18A, 1, lbl_806D9CE4, lbl_806D9CE8, 1.0f, 1.0f, 0.0f, 0.0f);
    pairs[1].b = new CupSpr(0x18B, 1, lbl_806D9CC8, lbl_806D9CE8, 1.0f, 1.0f, 0.0f, 0.0f);
    pairs[2].b = new CupSpr(0x18C, 1, lbl_806D9CEC, lbl_806D9CE8, 1.0f, 1.0f, 0.0f, 0.0f);
    pairs[3].b = new CupSpr(0x18D, 1, lbl_806D9CF0, lbl_806D9CE8, 1.0f, 1.0f, 0.0f, 0.0f);
    pairSel[0] = -1;
    pairSel[1] = -1;
    pairSel[2] = -1;
    pairSel[3] = -1;
    sprite1C = new CupSpr(0x1DE, 1, lbl_806D9CF4, lbl_806D9C78, 1.0f, 1.0f, 0.0f, 0.0f);
    handle100 = SpriteAnim_FindParam(sprite1C, 0x175B);
    handle104 = SpriteAnim_FindParam(sprite1C, 0x1EA3);
    FigureUnlocks_Refresh(this, round);
    for (int k = 0; k < 9; k++) {
        icons[k] = new CupSpr(0x180, 1, 0);
        Sprite_SetAnimParam(icons[k], 0x1777, clFlowCup_data_8049AD58[k].x0);
        SetXY(icons[k], lbl_806D9C94 + clFlowCup_data_8049AD58[k].x, clFlowCup_data_8049AD58[k].y);
        SetScale(icons[k], lbl_806D9C70);
    }
    sprite148 = new CupSpr(0x18F, 1, lbl_806D9CF8, lbl_806D9CC8, lbl_806D9C88, lbl_806D9C88, lbl_806D9C80, lbl_806D9C88);
    sprite14C = new CupSpr(0x18E, 1, lbl_806D9CFC, lbl_806D9D00, lbl_806D9C88, lbl_806D9C88, lbl_806D9C80, lbl_806D9C88);
    sprite150 = new CupSpr(0x1C7, 0, lbl_806D9CDC, lbl_806D9D04, lbl_806D9C88, lbl_806D9C88, lbl_806D9C80, lbl_806D9C88);
    if (mode == 1) {
        spriteF8 = new CupSpr(0x3A, 0, lbl_806D9C74, lbl_806D9D00, lbl_806D9C88, lbl_806D9C88, lbl_806D9C80, lbl_806D9C88);
        spriteFC = new CupSpr(0x1C7, 0, lbl_806D9CE0, lbl_806D9D04, lbl_806D9C88, lbl_806D9C88, lbl_806D9C80, lbl_806D9C88);
    } else {
        spriteF8 = new CupSpr(0x38, 0, lbl_806D9C74, lbl_806D9D00, lbl_806D9C88, lbl_806D9C88, lbl_806D9C80, lbl_806D9C88);
        spriteFC = new CupSpr(0xC8, 0, lbl_806D9CE0, lbl_806D9D04, lbl_806D9C88, lbl_806D9C88, lbl_806D9C80, lbl_806D9C88);
        Sprite_SetAnimParam(spriteFC, 0x1AD4, 0x1AE3);
    }
    if (input_state() != 0) {
        InputState *s = input_state();
        s->enabled = 1;
        s->held = 0;
        s->edge = 0;
    }
    InitBGM();
    FlowTimer_Set(lbl_806D9CA4);
    SetupBgSprites(1);
    if (music == 0) {
        musicState = 0;
        musicSel = 0;
        music = new CupSpr(0x36, 0, 0);
        Sprite_SetAnimParam(music, 0x1744, clFlowCup_Update_data_8049ADD0[0]);
        fn_801A0550(music);
        SetXY(music, lbl_806D9C74, lbl_806D9C78);
    }
    InitRumbleController(1);
}

#define self this
clFlowCup::~clFlowCup() {
    int round;
    int i;
    int j;

    DestroyRumbleController();
    g_roundIndex = GetRound(self);
    if (input_state() != 0) {
        InputState *state = input_state();

        state->enabled = 0;
        state->held = 0;
        state->edge = 0;
    }
    FlowTimer_Set(lbl_806D9CA4);
    ReleaseResource(clFlowCup_data_8049ADE4[0].id1);
    ReleaseResource(clFlowCup_data_8049ADE4[0].id0);
    Sprite_Destroy(self->sprite108, 1);
    Sprite_Destroy(self->sprite10C, 1);
    Sprite_Destroy(self->sprite18, 1);
    Sprite_Destroy(self->spriteF8, 1);
    Sprite_Destroy(self->spriteFC, 1);
    Sprite_Destroy(self->sprite1C, 1);
    Sprite_Destroy(self->music, 1);
    Sprite_Destroy(self->sprite148, 1);
    Sprite_Destroy(self->sprite14C, 1);
    Sprite_Destroy(self->sprite150, 1);
    for (i = 0; i < 9; i++) {
        Sprite_Destroy(self->slots[i].sprite, 1);
        Sprite_Destroy(self->icons[i], 1);
    }
    for (j = 0; j < 4; j++) {
        Sprite_Destroy(self->pairs[j].a, 1);
        Sprite_Destroy(self->pairs[j].b, 1);
    }
    SpriteSystem_ReleaseResources();
}
#undef self

#define self this
int clFlowCup::Update() {
    int i;
    int j;

    RumbleUpdate();
    if (self->advance != 0) {
        self->state++;
        self->advance = 0;
    }
    self->timer++;
    switch (self->state) {
    case 0:
        if (self->timer == 1) {
            CupTile_StateChange(self, 0, 1);
        }
        if (self->timer == 6) {
            CupTile_StateChange(self, 1, 1);
        }
        if (self->timer == 10) {
            CupTile_StateChange(self, 2, 1);
        }
        if (self->timer == 14) {
            CupTile_StateChange(self, 3, 1);
        }
        if (self->timer == 18) {
            CupTile_StateChange(self, 4, 1);
        }
        if (self->timer == 20) {
            CupTile_StateChange(self, 5, 1);
        }
        if (self->timer == 22) {
            CupTile_StateChange(self, 6, 1);
        }
        if (self->timer == 26) {
            CupTile_StateChange(self, 7, 1);
        }
        if (self->timer == 30) {
            if (self->mode == 1) {
                Sprite_SetupAnim(self->spriteF8, 0x18E, 1, 0);
                Sprite_SetupAnim(self->spriteFC, 0x1C7, 1, 0);
            } else {
                Sprite_SetupAnim(self->spriteF8, 0x184, 1, 0);
                Sprite_SetupAnim(self->spriteFC, 0x1DD, 1, 0);
                Sprite_SetAnimParam(self->spriteFC, 0x1AD4, 0x1AE3);
            }
        }
        if (self->timer == 40) {
            if (self->mode == 1) {
                self->sprite18 = new CupSpr(0x18F, 1, lbl_806D9CC4, lbl_806D9CC8, lbl_806D9C88, lbl_806D9C88, lbl_806D9C80, lbl_806D9C88);
            } else {
                self->sprite18 = new CupSpr(0x185, 1, lbl_806D9CC4, lbl_806D9CC8, lbl_806D9C88, lbl_806D9C88, lbl_806D9C80, lbl_806D9C88);
            }
            self->showC0 = 1;
        }
        if (self->timer == 60) {
            self->sprite108 = new CupSpr(0x9C, 1, 0);
            self->sprite10C = new CupSpr(0x9C, 1, 0);
            SpriteAnim_SetFlag(self->sprite108, 1);
            SpriteAnim_SetFlag(self->sprite10C, 1);
            CupTile_StateChange(self, self->round, 4);
            UpdateSides(self);
            FlowTimer_Set(self->timeLeft);
            lbl_806D184C = 1;
            lbl_806D184D = 0;
            self->advance = 1;
            SetRumbleOutput(0, 1);
        }
        if (self->timer >= 18 && self->timer <= 30) {
            SetPairAlpha(self, ((float)self->timer - lbl_806D9CCC) / lbl_806D9C90);
        }
        break;
    case 1: {
        int prev = self->round;
        int st;

        if (input_state() != 0) {
            { InputState *st = input_state(); self->round += st->dir; }
            if (self->round > 6) {
                if (self->mode == 0 && self->unlock154 == 0) {
                    self->round = 6;
                }
                if (self->mode == 1 && self->unlock155 == 0) {
                    self->round = 6;
                }
            }
            if (self->round > 7) {
                self->round = 7;
                if (self->mode == 0 && PlayerData_AllCupsCleared3rd(&g_playerData, g_ccClass) == 1) {
                    Sprite_SetupAnim(self->sprite148, 0x18F, 1, 0);
                    Sprite_SetupAnim(self->sprite14C, 0x18E, 1, 0);
                    Sprite_SetupAnim(self->sprite150, 0x1C7, 1, 0);
                    self->mode = 1;
                    self->round = 0;
                    self->state = 4;
                    self->timer = 0;
                }
            }
            if (self->round < 0) {
                self->round = 0;
                if (self->mode == 1) {
                    Sprite_SetupAnim(self->sprite148, 0x185, 1, 0);
                    Sprite_SetupAnim(self->sprite14C, 0x184, 1, 0);
                    Sprite_SetupAnim(self->sprite150, 0x1DD, 1, 0);
                    Sprite_SetAnimParam(self->sprite150, 0x1AD4, 0x1AE3);
                    self->mode = 0;
                    self->round = 7;
                    self->state = 4;
                    self->timer = 0;
                }
            }
        }
        if (prev != self->round) {
            CupTile_StateChange(self, prev, 2);
            CupTile_StateChange(self, self->round, 4);
            PlayCupMusic(self, self->round);
            UpdateSides(self);
            PlaySelectChangeSE();
        }
        st = self->x08;
        switch (st) {
        case -1:
            self->timeLeft -= lbl_806D9CA0;
            InputMgr_GetPlayer(GetInputManager(), 0);
            if (input_state()->held == 1 || self->timeLeft < lbl_806D9C80) {
                SetRumbleMode(0, 1, 1);
                if (input_state() != 0) {
                    InputState *state = input_state();

                    state->enabled = 0;
                    state->held = 0;
                    state->edge = 0;
                }
                if (self->round == 0) {
                    SetCourseParams(7, 0, 0, 0);
                }
                if (self->round == 1) {
                    SetCourseParams(1, 0, 0, 0);
                }
                if (self->round == 2) {
                    SetCourseParams(8, 0, 0, 0);
                }
                if (self->round == 3) {
                    SetCourseParams(2, 0, 0, 0);
                }
                if (self->round == 4) {
                    SetCourseParams(3, 0, 0, 0);
                }
                if (self->round == 5) {
                    SetCourseParams(4, 0, 0, 0);
                }
                if (self->round == 6) {
                    SetCourseParams(5, 0, 0, 0);
                }
                if (self->round == 7) {
                    SetCourseParams(6, 0, 0, 0);
                }
                self->x08 = 0x1B;
                self->timeLeft = lbl_806D9CA4;
                PlayDecideSE();
            }
            FlowTimer_Set(self->timeLeft);
            st = self->x08;
            break;
        }
        if (st != -1) {
            for (i = 0; i < 9; i++) {
                if (i == self->round) {
                    CupTile_StateChange(self, i, 5);
                } else {
                    CupTile_StateChange(self, i, 3);
                }
            }
            Sprite_Destroy(self->sprite18, 1);
            Sprite_Destroy(self->sprite108, 1);
            Sprite_Destroy(self->sprite10C, 1);
            self->sprite18 = 0;
            self->timer = 0;
            self->sprite108 = 0;
            self->sprite10C = 0;
            self->advance = 1;
            lbl_806D184C = -1;
            FlowCaption_Open(0x15, self->mode, 0);
        }
        break;
    }
    case 2:
        if (self->timer == 60) {
            CupTile_StateChange(self, self->round, 6);
            FlowGuide_Close();
            if (self->music != 0 && self->musicState == 1) {
                self->musicState = 2;
                Sprite_SetupAnim(self->music, 0x35, 0, 0);
                Sprite_SetAnimParam(self->music, 0x1744, clFlowCup_Update_data_8049ADD0[self->musicSel]);
                fn_801A0550(self->music);
            }
            self->showC0 = 0;
            self->timer = 0;
            self->advance = 1;
            SetRumbleOutput(0, 0);
        }
        break;
    case 3:
        if (self->timer <= 10) {
            SetPairAlpha(self, lbl_806D9C88 - (float)self->timer / lbl_806D9CD0);
            self->x11C = lbl_806D9CD4 * ((float)self->timer / lbl_806D9CD0);
        }
        if (self->timer >= 22 && self->music == 0) {
            return self->x08;
        }
        break;
    case 4: {
        float base;
        const CupMark *mark;

        if (self->mode == 1) {
            self->x120 = lbl_806D9CD4 * ((float)self->timer / lbl_806D9CD8);
        } else {
            self->x120 = lbl_806D9C94 * ((float)self->timer / lbl_806D9CD8);
        }
        if (self->timer <= 10) {
            self->x11C = lbl_806D9CD4 * ((float)self->timer / lbl_806D9CD0);
        }
        if (self->timer >= 20) {
            self->x120 = lbl_806D9C80;
            self->x11C = lbl_806D9C80;
            self->state = 1;
            self->timer = 0;
            if (self->mode == 0) {
                self->round = 7;
                Sprite_SetupAnim(self->sprite18, 0x185, 1, 0);
                Sprite_SetupAnim(self->spriteF8, 0x184, 1, 0);
                Sprite_SetupAnim(self->spriteFC, 0x1DD, 0, 0);
                Sprite_SetAnimParam(self->spriteFC, 0x1AD4, 0x1AE3);
                fn_801A0550(self->spriteFC);
            } else {
                self->round = 0;
                Sprite_SetupAnim(self->sprite18, 0x18F, 1, 0);
                Sprite_SetupAnim(self->spriteF8, 0x18E, 1, 0);
                Sprite_SetupAnim(self->spriteFC, 0x1C7, 1, 0);
            }
        }
        base = lbl_806D9C94 + self->x120;
        if (self->mode == 0) {
            base = lbl_806D9CD4 + self->x120;
        }
        for (i = 0; i < 8; i++) {
            SetX(self->slots[i].sprite, self->x120 + clFlowCup_data_8049AD58[i].x);
            SetX(self->icons[i], base + clFlowCup_data_8049AD58[i].x);
        }
        {
            float x = lbl_806D9CC4 + base;

            self->sprite148->x = x;
            self->sprite14C->x = x;
        }
        if (self->timer >= 10) {
            self->sprite150->x = lbl_806D9C94 * ((float)(self->timer - 10) / lbl_806D9CD0) + lbl_806D9CDC;
        } else {
            self->sprite150->x = lbl_806D9CDC;
        }
        break;
    }
    }
    if (self->spriteFC != 0) {
        self->spriteFC->x = lbl_806D9CE0 + self->x11C;
        Sprite_AdvanceAnim(self->spriteFC, lbl_806D9C7C);
    }
    if (self->spriteF8 != 0) {
        self->spriteF8->x = lbl_806D9C74 + self->x120;
        Sprite_AdvanceAnim(self->spriteF8, lbl_806D9C7C);
    }
    if (self->sprite18 != 0) {
        SetPos(self->sprite18, lbl_806D9CC4 + self->x120, lbl_806D9CC8);
        Sprite_AdvanceAnim(self->sprite18, lbl_806D9C7C);
    }
    for (i = 0; i < 9; i++) {
        FigureSlot_Tick(self, i);
    }
    if (self->music != 0 && Sprite_AdvanceAnim(self->music, lbl_806D9C7C) == 0) {
        if (self->musicState == 0) {
            self->musicState++;
            PlayCupMusic(self, self->musicSel);
        }
        if (self->musicState == 2) {
            Sprite_Destroy(self->music, 1);
            self->music = 0;
            self->musicState++;
        }
    }
    for (j = 0; j < 4; j++) {
        if (self->pairSel[j] != -1) {
            Sprite_AdvanceAnim((&self->pairs[j].a)[self->pairSel[j]], lbl_806D9C7C);
        }
    }
    if (self->sprite1C != 0) {
        Sprite_AdvanceAnim(self->sprite1C, lbl_806D9C7C);
    }
    if (self->sprite108 != 0) {
        Sprite_AdvanceAnim(self->sprite108, lbl_806D9C7C);
    }
    if (self->sprite10C != 0) {
        Sprite_AdvanceAnim(self->sprite10C, lbl_806D9C7C);
    }
    return -1;
}
#undef self

#define self this
void clFlowCup::Draw() {
    int i;
    int j;
    int k;

    if (self->spriteF8 != 0) {
        SpriteAnim_Draw(self->spriteF8);
    }
    if (self->sprite18 != 0) {
        SpriteAnim_Draw(self->sprite18);
    }
    if (self->music != 0) {
        SpriteAnim_Draw(self->music);
    }
    if (self->spriteFC != 0) {
        SpriteAnim_Draw(self->spriteFC);
    }
    for (i = 0; i < 9; i++) {
        if (i != self->round && self->slots[i].sprite != 0) {
            DrawSprite(self->slots[i].sprite);
        }
    }
    if (self->state != 4 && self->round % 2 == 1) {
        DrawSide(self);
    }
    if (self->slots[self->round].sprite != 0) {
        SpriteAnim_Draw(self->slots[self->round].sprite);
        if (self->mode == 1) {
            SpriteInfo info;

            SpriteAnim_Sample(self->slots[self->round].sprite, clFlowCup_data_8049AD58[self->round].id, &info);
            SprSlot_Create(0x15F4, 5, 0, 0, 0);
            SprSlot_SetPos(info.x - lbl_806D9CA8, lbl_806D9CAC + info.y);
            SprSlot_SetScale(lbl_806D9CB0, lbl_806D9CB0);
            SprSlot_SetColor(info.r, info.g, info.b, info.a);
            SprSlot_Commit();
        }
    }
    if (self->state != 4 && self->round % 2 == 0) {
        DrawSide(self);
    }
    SprSlot_Create(clFlowCup_data_8049ADE4[self->round].id0, 4, 0, 0, 0);
    SprSlot_SetPos(lbl_806D9CB4, lbl_806D9CB8);
    SprSlot_SetColor(lbl_806D9C88, lbl_806D9C88, lbl_806D9C88, self->alpha114);
    SprSlot_Commit();
    SprSlot_Create(clFlowCup_data_8049ADE4[self->round].id1, 4, 0, 0, 0);
    if (isJapanese() == 0) {
        SprSlot_SetPos(clFlowCup_data_8049ADE4[self->round].xEn, lbl_806D9CB8);
    } else {
        SprSlot_SetPos(clFlowCup_data_8049ADE4[self->round].xJp, lbl_806D9CB8);
    }
    SprSlot_SetColor(lbl_806D9C88, lbl_806D9C88, lbl_806D9C88, self->alpha114);
    SprSlot_Commit();
    SprSlot_Create(0x174C, 4, 0, 0, 0);
    SprSlot_SetPos(lbl_806D9CBC, lbl_806D9CC0);
    SprSlot_SetColor(lbl_806D9C88, lbl_806D9C88, lbl_806D9C88, self->alpha114);
    SprSlot_Commit();
    for (j = 0; j < 4; j++) {
        if (self->pairSel[j] != -1) {
            SpriteAnim_Draw((&self->pairs[j].a)[self->pairSel[j]]);
        }
    }
    if (self->sprite1C != 0) {
        SpriteAnim_Draw(self->sprite1C);
    }
    if (self->state == 4) {
        SpriteAnim_Draw(self->sprite14C);
        SpriteAnim_Draw(self->sprite148);
        SpriteAnim_Draw(self->sprite150);
        for (k = 0; k < 9; k++) {
            SpriteAnim_Draw(self->icons[k]);
        }
    }
}
#undef self
