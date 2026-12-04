/* ---- clFlowCup.c ---- */
#pragma cplusplus on
#pragma push
#pragma use_lmw_stmw on

/* sdata symbols referenced from asm */
extern unsigned char g_allCupsComplete[1];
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

#include "game/types/Sprite.h"

#include "game/types/CupSide.h"
#include "game/types/PlayerData.h"

#include "game/types/clFlowProcess.h"

#include "game/types/clFlowCup.h"

struct CupName {
    short id0;
    short id1;
    float xEn;
    float xJp;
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
extern CupName g_cupNames[];
extern const float lbl_806D9CA4;
extern InputState *g_pInputState;
extern int g_roundIndex;
void DestroyRumbleController(void);
void FlowTimer_Set(float);
void Sprite_Destroy(void *, int);
void ReleaseResource(int);
void SpriteSystem_ReleaseResources(void);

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
extern CupIcon g_cupIconIds[];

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
    if (self->arrowLeft != 0 && self->showArrowLeft != 0) {
        SpriteAnim_Draw(self->arrowLeft);
    }
    if (self->arrowRight != 0 && self->showArrowRight != 0) {
        SpriteAnim_Draw(self->arrowRight);
    }
}

CupIcon g_cupIconIds[10] = {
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

short g_cupMusicIds[10] = {
    0x1744, 0x1745, 0x1746, 0x1747, 0x1748, 0x1749, 0x174A, 0x174B, 0, 0,
};

CupName g_cupNames[9] = {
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
extern int SpriteAnim_FindParam(Sprite *spr, int id);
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
extern int CupTile_StateChange(clFlowCup *self, int idx, int mode);
extern void *GetInputManager(void);
extern void *InputMgr_GetPlayer(void *mgr, int idx);
extern void RumbleUpdate(void);
extern void SetCourseParams(int course, int a, int b, int c);
extern void SetRumbleMode(int a, int b, int c);
extern unsigned char Sprite_AdvanceAnim(Sprite *spr, float step);
extern void Sprite_SetAnimParam(Sprite *spr, int a, int b);
extern void Sprite_SetupAnim(Sprite *spr, int id, int loop, int c);
extern void SetRumbleOutput(int a, int b);
extern void SpriteAnim_SetFlag(Sprite *spr, int v);
extern void SpriteAnim_Preload(Sprite *spr);
extern void PlayDecideSE(void);
extern void PlaySelectChangeSE(void);
extern void FlowCaption_Open(int a, int b, int c);
extern void FlowGuide_Close(void);
extern void FigureUnlocks_Refresh(struct FigureUnlocks *self, int round);
extern unsigned char FigureSlot_Tick(clFlowCup *self, int idx);
extern unsigned char PlayerData_AllCupsCleared3rd(PlayerData *data, int cc);

extern unsigned int g_ccClass;
extern signed char g_flowHintFade;
extern unsigned char g_flowHintVariant;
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
const CupSide g_cupArrowPositions[8] = {
    { 52.0f, 192.0f, -130.0f, 132.0f, 192.0f, -50.0f },
    { 114.0f, 195.0f, 130.0f, 210.0f, 195.0f, 50.0f },
    { 183.0f, 192.0f, -130.0f, 263.0f, 192.0f, -50.0f },
    { 245.0f, 195.0f, 130.0f, 341.0f, 195.0f, 50.0f },
    { 315.0f, 192.0f, -130.0f, 395.0f, 192.0f, -50.0f },
    { 377.0f, 195.0f, 130.0f, 473.0f, 195.0f, 50.0f },
    { 446.0f, 192.0f, -130.0f, 526.0f, 192.0f, -50.0f },
    { 508.0f, 195.0f, 130.0f, 604.0f, 195.0f, 50.0f }
};
extern short g_cupMusicIds[];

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
    self->message->alpha = a;
    self->pairAlpha = a;
}

static inline void PlayCupMusic(clFlowCup *self, int sel) {
    if (self->music != 0 && self->musicState == 1) {
        self->musicSel = sel;
        Sprite_SetupAnim(self->music, 0x183, 0, 0);
        Sprite_SetAnimParam(self->music, 0x1744, g_cupMusicIds[self->musicSel]);
        SpriteAnim_Preload(self->music);
        SpriteAnim_SetFlag(self->music, 1);
    }
}

static inline void SetX(Sprite *spr, float x) {
    spr->x = x;
}

static inline void SetPos(Sprite *spr, float x, float y) {
    spr->x = x;
    spr->y = y;
}

static inline void SetScale(Sprite *spr, float sx, float sy) {
    spr->scaleX = sx;
    spr->scaleY = sy;
}

static inline void UpdateSides(clFlowCup *self) {
    Sprite *spr;

    FigureUnlocks_Refresh((struct FigureUnlocks *)self, self->round);
    self->showArrowLeft = 0;
    spr = self->arrowLeft;
    if (spr != 0) {
        SetPos(spr, g_cupArrowPositions[self->round].x0, g_cupArrowPositions[self->round].y0);
        self->arrowLeft->rot = lbl_806D9C68 * g_cupArrowPositions[self->round].rot0;
        SetScale(self->arrowLeft, lbl_806D9C70, lbl_806D9C70);
        if (self->round != 0 || self->mode == 1) {
            self->showArrowLeft = 1;
        }
    }
    self->showArrowRight = 0;
    spr = self->arrowRight;
    if (spr != 0) {
        { float x = g_cupArrowPositions[self->round].x1; SetPos(spr, x, g_cupArrowPositions[self->round].y1); }
        self->arrowRight->rot = lbl_806D9C68 * g_cupArrowPositions[self->round].rot1;
        SetScale(self->arrowRight, lbl_806D9C70, lbl_806D9C70);
        if (self->round != 7) {
            self->showArrowRight = 1;
        }
        if (self->mode == 0 && PlayerData_AllCupsCleared3rd(&g_playerData, g_ccClass) == 1) {
            self->showArrowRight = 1;
        }
        if (self->mode == 0 && self->round == 6 && self->lastCupOpen == 0) {
            self->showArrowRight = 0;
        }
        if (self->mode == 1 && self->round == 6 && self->lastCupOpenSecond == 0) {
            self->showArrowRight = 0;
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

static inline int GetRound(clFlowCup *self) {
    int round = 0;
    if (self->mode == 1) {
        round = 4;
    }
    return round;
}

/* === clFlowCup_Init (C++ ctor) === */
/* === .data 0x8049AD58..0x8049AE70 (owned by this TU) === */

#ifdef __cplusplus
}
#endif

static inline void SetXY(Sprite *s, float x, float y) {
    s->x = x;
    s->y = y;
}

static inline void SetScale(Sprite *s, float v) {
    s->scaleX = v;
    s->scaleY = v;
}

clFlowCup::clFlowCup() {
    int i;
    int count;
    SpriteSystem_EnsureInit();
    PCBComm_PackAndTriggerCardSnapshot();
    SetSyncTarget(0x15);
    PreloadResource(g_cupNames[0].id0);
    PreloadResource(g_cupNames[0].id1);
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
        slots[i].phase = 0;
        slots[i].ticks = 0;
        slots[i].sprite = 0;
    }
    round = 0;
    nextScene = -1;
    state = 0;
    advance = 0;
    timer = 0;
    pageBack = 0;
    music = 0;
    musicState = 0;
    message = 0;
    unlockedRounds = 0;
    showPageBack = 0;
    pairAlpha = lbl_806D9C80;
    timeLeft = lbl_806D9CD8;
    mode = PlayerData_AllCupsCleared3rd(&g_playerData, g_ccClass);
    pageTitle = 0;
    pageCaption = 0;
    arrowLeft = 0;
    arrowRight = 0;
    cupSlideX = lbl_806D9C80;
    frameSlideX = lbl_806D9C80;
    labelParam = 0;
    valueParam = 0;
    lastCupOpen = 0;
    lastCupOpenSecond = 0;
    lastCupOpen = g_allCupsComplete[g_ccClass];
    if (mode == 1) {
        lastCupOpen = 1;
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
    lastCupOpenSecond = count >= 7;
    if (!IsCardValid()) {
        lastCupOpen = lastCupOpenSecond = 1;
    }
    pairs[0].a = new Sprite(0x186, 1, lbl_806D9CE4, lbl_806D9CE8, 1.0f, 1.0f, 0.0f, 0.0f);
    pairs[1].a = new Sprite(0x187, 1, lbl_806D9CC8, lbl_806D9CE8, 1.0f, 1.0f, 0.0f, 0.0f);
    pairs[2].a = new Sprite(0x188, 1, lbl_806D9CEC, lbl_806D9CE8, 1.0f, 1.0f, 0.0f, 0.0f);
    pairs[3].a = new Sprite(0x189, 1, lbl_806D9CF0, lbl_806D9CE8, 1.0f, 1.0f, 0.0f, 0.0f);
    pairs[0].b = new Sprite(0x18A, 1, lbl_806D9CE4, lbl_806D9CE8, 1.0f, 1.0f, 0.0f, 0.0f);
    pairs[1].b = new Sprite(0x18B, 1, lbl_806D9CC8, lbl_806D9CE8, 1.0f, 1.0f, 0.0f, 0.0f);
    pairs[2].b = new Sprite(0x18C, 1, lbl_806D9CEC, lbl_806D9CE8, 1.0f, 1.0f, 0.0f, 0.0f);
    pairs[3].b = new Sprite(0x18D, 1, lbl_806D9CF0, lbl_806D9CE8, 1.0f, 1.0f, 0.0f, 0.0f);
    roundState[0] = -1;
    roundState[1] = -1;
    roundState[2] = -1;
    roundState[3] = -1;
    message = new Sprite(0x1DE, 1, lbl_806D9CF4, lbl_806D9C78, 1.0f, 1.0f, 0.0f, 0.0f);
    labelParam = SpriteAnim_FindParam(message, 0x175B);
    valueParam = SpriteAnim_FindParam(message, 0x1EA3);
    FigureUnlocks_Refresh((struct FigureUnlocks *)this, round);
    for (int k = 0; k < 9; k++) {
        icons[k] = new Sprite(0x180, 1, 0);
        Sprite_SetAnimParam(icons[k], 0x1777, g_cupIconIds[k].label);
        SetXY(icons[k], lbl_806D9C94 + g_cupIconIds[k].x, g_cupIconIds[k].y);
        SetScale(icons[k], lbl_806D9C70);
    }
    switchBack = new Sprite(0x18F, 1, lbl_806D9CF8, lbl_806D9CC8, lbl_806D9C88, lbl_806D9C88, lbl_806D9C80, lbl_806D9C88);
    switchTitle = new Sprite(0x18E, 1, lbl_806D9CFC, lbl_806D9D00, lbl_806D9C88, lbl_806D9C88, lbl_806D9C80, lbl_806D9C88);
    switchCaption = new Sprite(0x1C7, 0, lbl_806D9CDC, lbl_806D9D04, lbl_806D9C88, lbl_806D9C88, lbl_806D9C80, lbl_806D9C88);
    if (mode == 1) {
        pageTitle = new Sprite(0x3A, 0, lbl_806D9C74, lbl_806D9D00, lbl_806D9C88, lbl_806D9C88, lbl_806D9C80, lbl_806D9C88);
        pageCaption = new Sprite(0x1C7, 0, lbl_806D9CE0, lbl_806D9D04, lbl_806D9C88, lbl_806D9C88, lbl_806D9C80, lbl_806D9C88);
    } else {
        pageTitle = new Sprite(0x38, 0, lbl_806D9C74, lbl_806D9D00, lbl_806D9C88, lbl_806D9C88, lbl_806D9C80, lbl_806D9C88);
        pageCaption = new Sprite(0xC8, 0, lbl_806D9CE0, lbl_806D9D04, lbl_806D9C88, lbl_806D9C88, lbl_806D9C80, lbl_806D9C88);
        Sprite_SetAnimParam(pageCaption, 0x1AD4, 0x1AE3);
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
        music = new Sprite(0x36, 0, 0);
        Sprite_SetAnimParam(music, 0x1744, g_cupMusicIds[0]);
        SpriteAnim_Preload(music);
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
    ReleaseResource(g_cupNames[0].id1);
    ReleaseResource(g_cupNames[0].id0);
    Sprite_Destroy(self->arrowLeft, 1);
    Sprite_Destroy(self->arrowRight, 1);
    Sprite_Destroy(self->pageBack, 1);
    Sprite_Destroy(self->pageTitle, 1);
    Sprite_Destroy(self->pageCaption, 1);
    Sprite_Destroy(self->message, 1);
    Sprite_Destroy(self->music, 1);
    Sprite_Destroy(self->switchBack, 1);
    Sprite_Destroy(self->switchTitle, 1);
    Sprite_Destroy(self->switchCaption, 1);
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
                Sprite_SetupAnim(self->pageTitle, 0x18E, 1, 0);
                Sprite_SetupAnim(self->pageCaption, 0x1C7, 1, 0);
            } else {
                Sprite_SetupAnim(self->pageTitle, 0x184, 1, 0);
                Sprite_SetupAnim(self->pageCaption, 0x1DD, 1, 0);
                Sprite_SetAnimParam(self->pageCaption, 0x1AD4, 0x1AE3);
            }
        }
        if (self->timer == 40) {
            if (self->mode == 1) {
                self->pageBack = new Sprite(0x18F, 1, lbl_806D9CC4, lbl_806D9CC8, lbl_806D9C88, lbl_806D9C88, lbl_806D9C80, lbl_806D9C88);
            } else {
                self->pageBack = new Sprite(0x185, 1, lbl_806D9CC4, lbl_806D9CC8, lbl_806D9C88, lbl_806D9C88, lbl_806D9C80, lbl_806D9C88);
            }
            self->showPageBack = 1;
        }
        if (self->timer == 60) {
            self->arrowLeft = new Sprite(0x9C, 1, 0);
            self->arrowRight = new Sprite(0x9C, 1, 0);
            SpriteAnim_SetFlag(self->arrowLeft, 1);
            SpriteAnim_SetFlag(self->arrowRight, 1);
            CupTile_StateChange(self, self->round, 4);
            UpdateSides(self);
            FlowTimer_Set(self->timeLeft);
            g_flowHintFade = 1;
            g_flowHintVariant = 0;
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
                if (self->mode == 0 && self->lastCupOpen == 0) {
                    self->round = 6;
                }
                if (self->mode == 1 && self->lastCupOpenSecond == 0) {
                    self->round = 6;
                }
            }
            if (self->round > 7) {
                self->round = 7;
                if (self->mode == 0 && PlayerData_AllCupsCleared3rd(&g_playerData, g_ccClass) == 1) {
                    Sprite_SetupAnim(self->switchBack, 0x18F, 1, 0);
                    Sprite_SetupAnim(self->switchTitle, 0x18E, 1, 0);
                    Sprite_SetupAnim(self->switchCaption, 0x1C7, 1, 0);
                    self->mode = 1;
                    self->round = 0;
                    self->state = 4;
                    self->timer = 0;
                }
            }
            if (self->round < 0) {
                self->round = 0;
                if (self->mode == 1) {
                    Sprite_SetupAnim(self->switchBack, 0x185, 1, 0);
                    Sprite_SetupAnim(self->switchTitle, 0x184, 1, 0);
                    Sprite_SetupAnim(self->switchCaption, 0x1DD, 1, 0);
                    Sprite_SetAnimParam(self->switchCaption, 0x1AD4, 0x1AE3);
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
        st = self->nextScene;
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
                self->nextScene = 0x1B;
                self->timeLeft = lbl_806D9CA4;
                PlayDecideSE();
            }
            FlowTimer_Set(self->timeLeft);
            st = self->nextScene;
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
            Sprite_Destroy(self->pageBack, 1);
            Sprite_Destroy(self->arrowLeft, 1);
            Sprite_Destroy(self->arrowRight, 1);
            self->pageBack = 0;
            self->timer = 0;
            self->arrowLeft = 0;
            self->arrowRight = 0;
            self->advance = 1;
            g_flowHintFade = -1;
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
                Sprite_SetAnimParam(self->music, 0x1744, g_cupMusicIds[self->musicSel]);
                SpriteAnim_Preload(self->music);
            }
            self->showPageBack = 0;
            self->timer = 0;
            self->advance = 1;
            SetRumbleOutput(0, 0);
        }
        break;
    case 3:
        if (self->timer <= 10) {
            SetPairAlpha(self, lbl_806D9C88 - (float)self->timer / lbl_806D9CD0);
            self->frameSlideX = lbl_806D9CD4 * ((float)self->timer / lbl_806D9CD0);
        }
        if (self->timer >= 22 && self->music == 0) {
            return self->nextScene;
        }
        break;
    case 4: {
        float base;
        const CupIcon *mark;

        if (self->mode == 1) {
            self->cupSlideX = lbl_806D9CD4 * ((float)self->timer / lbl_806D9CD8);
        } else {
            self->cupSlideX = lbl_806D9C94 * ((float)self->timer / lbl_806D9CD8);
        }
        if (self->timer <= 10) {
            self->frameSlideX = lbl_806D9CD4 * ((float)self->timer / lbl_806D9CD0);
        }
        if (self->timer >= 20) {
            self->cupSlideX = lbl_806D9C80;
            self->frameSlideX = lbl_806D9C80;
            self->state = 1;
            self->timer = 0;
            if (self->mode == 0) {
                self->round = 7;
                Sprite_SetupAnim(self->pageBack, 0x185, 1, 0);
                Sprite_SetupAnim(self->pageTitle, 0x184, 1, 0);
                Sprite_SetupAnim(self->pageCaption, 0x1DD, 0, 0);
                Sprite_SetAnimParam(self->pageCaption, 0x1AD4, 0x1AE3);
                SpriteAnim_Preload(self->pageCaption);
            } else {
                self->round = 0;
                Sprite_SetupAnim(self->pageBack, 0x18F, 1, 0);
                Sprite_SetupAnim(self->pageTitle, 0x18E, 1, 0);
                Sprite_SetupAnim(self->pageCaption, 0x1C7, 1, 0);
            }
        }
        base = lbl_806D9C94 + self->cupSlideX;
        if (self->mode == 0) {
            base = lbl_806D9CD4 + self->cupSlideX;
        }
        for (i = 0; i < 8; i++) {
            SetX(self->slots[i].sprite, self->cupSlideX + g_cupIconIds[i].x);
            SetX(self->icons[i], base + g_cupIconIds[i].x);
        }
        {
            float x = lbl_806D9CC4 + base;

            self->switchBack->x = x;
            self->switchTitle->x = x;
        }
        if (self->timer >= 10) {
            self->switchCaption->x = lbl_806D9C94 * ((float)(self->timer - 10) / lbl_806D9CD0) + lbl_806D9CDC;
        } else {
            self->switchCaption->x = lbl_806D9CDC;
        }
        break;
    }
    }
    if (self->pageCaption != 0) {
        self->pageCaption->x = lbl_806D9CE0 + self->frameSlideX;
        Sprite_AdvanceAnim(self->pageCaption, lbl_806D9C7C);
    }
    if (self->pageTitle != 0) {
        self->pageTitle->x = lbl_806D9C74 + self->cupSlideX;
        Sprite_AdvanceAnim(self->pageTitle, lbl_806D9C7C);
    }
    if (self->pageBack != 0) {
        SetPos(self->pageBack, lbl_806D9CC4 + self->cupSlideX, lbl_806D9CC8);
        Sprite_AdvanceAnim(self->pageBack, lbl_806D9C7C);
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
        if (self->roundState[j] != -1) {
            Sprite_AdvanceAnim((&self->pairs[j].a)[self->roundState[j]], lbl_806D9C7C);
        }
    }
    if (self->message != 0) {
        Sprite_AdvanceAnim(self->message, lbl_806D9C7C);
    }
    if (self->arrowLeft != 0) {
        Sprite_AdvanceAnim(self->arrowLeft, lbl_806D9C7C);
    }
    if (self->arrowRight != 0) {
        Sprite_AdvanceAnim(self->arrowRight, lbl_806D9C7C);
    }
    return -1;
}
#undef self

#define self this
void clFlowCup::Draw() {
    int i;
    int j;
    int k;

    if (self->pageTitle != 0) {
        SpriteAnim_Draw(self->pageTitle);
    }
    if (self->pageBack != 0) {
        SpriteAnim_Draw(self->pageBack);
    }
    if (self->music != 0) {
        SpriteAnim_Draw(self->music);
    }
    if (self->pageCaption != 0) {
        SpriteAnim_Draw(self->pageCaption);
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

            SpriteAnim_Sample(self->slots[self->round].sprite, g_cupIconIds[self->round].sub, &info);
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
    SprSlot_Create(g_cupNames[self->round].id0, 4, 0, 0, 0);
    SprSlot_SetPos(lbl_806D9CB4, lbl_806D9CB8);
    SprSlot_SetColor(lbl_806D9C88, lbl_806D9C88, lbl_806D9C88, self->pairAlpha);
    SprSlot_Commit();
    SprSlot_Create(g_cupNames[self->round].id1, 4, 0, 0, 0);
    if (isJapanese() == 0) {
        SprSlot_SetPos(g_cupNames[self->round].xEn, lbl_806D9CB8);
    } else {
        SprSlot_SetPos(g_cupNames[self->round].xJp, lbl_806D9CB8);
    }
    SprSlot_SetColor(lbl_806D9C88, lbl_806D9C88, lbl_806D9C88, self->pairAlpha);
    SprSlot_Commit();
    SprSlot_Create(0x174C, 4, 0, 0, 0);
    SprSlot_SetPos(lbl_806D9CBC, lbl_806D9CC0);
    SprSlot_SetColor(lbl_806D9C88, lbl_806D9C88, lbl_806D9C88, self->pairAlpha);
    SprSlot_Commit();
    for (j = 0; j < 4; j++) {
        if (self->roundState[j] != -1) {
            SpriteAnim_Draw((&self->pairs[j].a)[self->roundState[j]]);
        }
    }
    if (self->message != 0) {
        SpriteAnim_Draw(self->message);
    }
    if (self->state == 4) {
        SpriteAnim_Draw(self->switchTitle);
        SpriteAnim_Draw(self->switchBack);
        SpriteAnim_Draw(self->switchCaption);
        for (k = 0; k < 9; k++) {
            SpriteAnim_Draw(self->icons[k]);
        }
    }
}
#undef self
#pragma pop
#pragma cplusplus reset
#ifdef __MWERKS__
#pragma cplusplus reset
#endif

/* -inline deferred emits functions in reverse order of definition: these two come first in .text. */
#pragma cplusplus on
#include "game/CupTileState_private.h"

extern "C" int CupTile_StateChange(clFlowCup *cup, int index, int state) {
    CupTileOwner *self = (CupTileOwner *)cup;
    CupTileSlot *slot = &self->slots[index];
    if (state == 1) { if (slot->state != 0) return 0; }
    else { if (slot->state == 0) return 0; }
    slot->state = state;
    slot->timer = 0;
    slot->frame = 0;
    switch (state) {
    case 1:
        if (!slot->sprite) slot->sprite = new Sprite(52, 0, 0);
        else Sprite_SetupAnim(slot->sprite, 52, 0, 0);
        if (self->mode == 0 && index == 7 && self->unlock154 == 0)
            Sprite_SetAnimParam(slot->sprite, 0x1777, g_cupIconIds[index + 1].label);
        else if (self->mode == 1 && index == 7 && self->unlock155 == 0)
            Sprite_SetAnimParam(slot->sprite, 0x1777, g_cupIconIds[index + 1].label);
        else Sprite_SetAnimParam(slot->sprite, 0x1777, g_cupIconIds[index].label);
        Sprite_SetAnimParam(slot->sprite, 0x1780, g_cupIconIds[index].sub);
        SpriteAnim_Preload(slot->sprite);
        slot->sprite->SetPos(g_cupIconIds[index].x, lbl_806D9C80 + g_cupIconIds[index].y);
        slot->sprite->SetScale(lbl_806D9C70);
        break;
    case 2:
        if (!slot->sprite) slot->sprite = new Sprite(384, 0, 0);
        else Sprite_SetupAnim(slot->sprite, 384, 0, 0);
        if (self->mode == 0 && index == 7 && self->unlock154 == 0)
            Sprite_SetAnimParam(slot->sprite, 0x1777, g_cupIconIds[index + 1].label);
        else if (self->mode == 1 && index == 7 && self->unlock155 == 0)
            Sprite_SetAnimParam(slot->sprite, 0x1777, g_cupIconIds[index + 1].label);
        else Sprite_SetAnimParam(slot->sprite, 0x1777, g_cupIconIds[index].label);
        Sprite_SetAnimParam(slot->sprite, 0x1780, g_cupIconIds[index].sub);
        SpriteAnim_Preload(slot->sprite);
        slot->sprite->SetPos(g_cupIconIds[index].x, lbl_806D9C80 + g_cupIconIds[index].y);
        slot->sprite->SetScale(lbl_806D9C70);
        SpriteAnim_SetFlag(slot->sprite, 1);
        break;
    case 3:
        if (!slot->sprite) slot->sprite = new Sprite(49, 0, 0);
        else Sprite_SetupAnim(slot->sprite, 49, 0, 0);
        if (self->mode == 0 && index == 7 && self->unlock154 == 0)
            Sprite_SetAnimParam(slot->sprite, 0x1777, g_cupIconIds[index + 1].label);
        else if (self->mode == 1 && index == 7 && self->unlock155 == 0)
            Sprite_SetAnimParam(slot->sprite, 0x1777, g_cupIconIds[index + 1].label);
        else Sprite_SetAnimParam(slot->sprite, 0x1777, g_cupIconIds[index].label);
        Sprite_SetAnimParam(slot->sprite, 0x1780, g_cupIconIds[index].sub);
        SpriteAnim_Preload(slot->sprite);
        slot->sprite->SetPos(g_cupIconIds[index].x, lbl_806D9C80 + g_cupIconIds[index].y);
        slot->sprite->SetScale(lbl_806D9C70);
        break;
    case 4:
        if (!slot->sprite) slot->sprite = new Sprite(50, 0, 0);
        else Sprite_SetupAnim(slot->sprite, 50, 0, 0);
        if (self->mode == 0 && index == 7 && self->unlock154 == 0)
            Sprite_SetAnimParam(slot->sprite, 0x1777, g_cupIconIds[index + 1].label);
        else if (self->mode == 1 && index == 7 && self->unlock155 == 0)
            Sprite_SetAnimParam(slot->sprite, 0x1777, g_cupIconIds[index + 1].label);
        else Sprite_SetAnimParam(slot->sprite, 0x1777, g_cupIconIds[index].label);
        Sprite_SetAnimParam(slot->sprite, 0x1780, g_cupIconIds[index].sub);
        SpriteAnim_Preload(slot->sprite);
        slot->sprite->SetPos(g_cupIconIds[index].x, lbl_806D9C84 + g_cupIconIds[index].y);
        slot->sprite->SetScale(lbl_806D9C88);
        SpriteAnim_SetFlag(slot->sprite, 1);
        break;
    case 5:
        if (!slot->sprite) slot->sprite = new Sprite(51, 0, 0);
        else Sprite_SetupAnim(slot->sprite, 51, 0, 0);
        if (self->mode == 0 && index == 7 && self->unlock154 == 0)
            Sprite_SetAnimParam(slot->sprite, 0x1777, g_cupIconIds[index + 1].label);
        else if (self->mode == 1 && index == 7 && self->unlock155 == 0)
            Sprite_SetAnimParam(slot->sprite, 0x1777, g_cupIconIds[index + 1].label);
        else Sprite_SetAnimParam(slot->sprite, 0x1777, g_cupIconIds[index].label);
        Sprite_SetAnimParam(slot->sprite, 0x1780, g_cupIconIds[index].sub);
        SpriteAnim_Preload(slot->sprite);
        slot->sprite->SetPos(g_cupIconIds[index].x, lbl_806D9C84 + g_cupIconIds[index].y);
        slot->sprite->SetScale(lbl_806D9C88);
        break;
    case 6: SpriteAnim_SetFlag(slot->sprite, 0); break;
    }
    return 1;
}
#pragma cplusplus reset
#ifdef __MWERKS__
#pragma cplusplus reset
#endif

#pragma cplusplus on
#include "game/FigureSlotPrivate.h"

static inline float InterpolateFigurePosition(float start, float delta, int ticks) {
    return start + delta * (float)ticks / 12.0f;
}

extern "C" unsigned char FigureSlot_Tick(clFlowCup* self,int index) {
    CupSlot* slot=&self->slots[index];
    if(!slot->sprite) return 0;
    if(Sprite_AdvanceAnim(slot->sprite,lbl_806D9C7C) == 1) return 1;
    switch(slot->state) {
    case 1:
        if(!slot->sprite) slot->sprite=new Sprite(0x182,0,0);
        else Sprite_SetupAnim(slot->sprite,0x182,0,0);
        if(self->mode == 0 && index == 7 && !self->lastCupOpen)
            Sprite_SetAnimParam(slot->sprite,0x1777,g_cupIconIds[index+1].label);
        else if(self->mode == 1 && index == 7 && !self->lastCupOpenSecond)
            Sprite_SetAnimParam(slot->sprite,0x1777,g_cupIconIds[index+1].label);
        else Sprite_SetAnimParam(slot->sprite,0x1777,g_cupIconIds[index].label);
        Sprite_SetAnimParam(slot->sprite,0x1780,g_cupIconIds[index].sub);
        SpriteAnim_Preload(slot->sprite);
        slot->sprite->SetPos(g_cupIconIds[index].x,lbl_806D9C80+g_cupIconIds[index].y);
        slot->sprite->SetScale(lbl_806D9C70);
        SpriteAnim_SetFlag(slot->sprite,1);
        break;
    case 3:
        Sprite_Destroy(slot->sprite,1); slot->state=0; slot->sprite=0; return 0;
    case 5:
        if(slot->phase == 0) {
            if(!slot->sprite) slot->sprite=new Sprite(0x181,0,0);
            else Sprite_SetupAnim(slot->sprite,0x181,0,0);
            if(self->mode == 0 && index == 7 && !self->lastCupOpen)
                Sprite_SetAnimParam(slot->sprite,0x1777,g_cupIconIds[index+1].label);
            else if(self->mode == 1 && index == 7 && !self->lastCupOpenSecond)
                Sprite_SetAnimParam(slot->sprite,0x1777,g_cupIconIds[index+1].label);
            else Sprite_SetAnimParam(slot->sprite,0x1777,g_cupIconIds[index].label);
            Sprite_SetAnimParam(slot->sprite,0x1780,g_cupIconIds[index].sub);
            SpriteAnim_Preload(slot->sprite);
            slot->sprite->SetPos(g_cupIconIds[index].x,lbl_806D9C84+g_cupIconIds[index].y);
            slot->sprite->SetScale(lbl_806D9C88);
            slot->phase++;
        } else if(slot->phase == 1) {
            float dx=lbl_806D9C74-g_cupIconIds[index].x;
            float dy=lbl_806D9C8C-g_cupIconIds[index].y;
            slot->ticks++;
            float x=InterpolateFigurePosition(g_cupIconIds[index].x,dx,slot->ticks);
            float y=InterpolateFigurePosition(g_cupIconIds[index].y,dy,slot->ticks);
            slot->sprite->SetPos(x,y);
            if(slot->ticks>=12) slot->phase++;
        }
        break;
    case 6:
        slot->ticks++;
        slot->sprite->SetPos(lbl_806D9C74-lbl_806D9C94*(float)slot->ticks/lbl_806D9C90,lbl_806D9C8C);
        if(slot->ticks>=12) { Sprite_Destroy(slot->sprite,1); slot->state=0; slot->sprite=0; }
        return 0;
    case 2: case 4: default: break;
    }
    return 1;
}
#pragma cplusplus reset
#ifdef __MWERKS__
#pragma cplusplus reset
#endif

/* ---- clFlowFigure_Unlocks.c ---- */
#include "game/types/PlayerData.h"
/* Figure flow round availability, 801C64DC. FigureUnlocks is the part of
 * clFlowCup (types/clFlowCup.h) it touches. Under -inline deferred it is
 * generated last, so it comes first in .text. */
typedef struct FigureUnlocks {
    int v, cup; char pad08[0x1c-8]; void* message;
    char pad20[0xb8-0x20]; int unlocked;
    char padbc[8]; int rounds[4];
    char padd4[0x100-0xd4]; short *label, *value;
    char pad108[0x118-0x108]; unsigned char second;
} FigureUnlocks;
extern PlayerData g_playerData;
extern short clFlowFigure_Unlocks_rodata_8039B218[];
extern "C" void SetCourseParams(int,int,int,int);
extern "C" unsigned char RoundIsUnlocked(PlayerData *,int);
/* Cup labels and their page/completion variants form blocks of eight IDs. */
typedef enum {
    FIGURE_LABEL_CUP_FIRST = 0x1EA2,
    FIGURE_LABEL_VARIANT_LAST = 0x1EB9
} FigureLabelId;
static inline FigureLabelId FigureLabel(FigureUnlocks* self) {
    int label = clFlowFigure_Unlocks_rodata_8039B218[self->cup];
    int page = self->second == 1 ? 8 : 0;
    return (FigureLabelId)(label + page);
}
extern "C" void FigureUnlocks_Refresh(FigureUnlocks* self, int) {
    unsigned char first;
    int i;
    int offset;
    if(self->cup == 0) SetCourseParams(7,0,0,0);
    if(self->cup == 1) SetCourseParams(1,0,0,0);
    if(self->cup == 2) SetCourseParams(8,0,0,0);
    if(self->cup == 3) SetCourseParams(2,0,0,0);
    if(self->cup == 4) SetCourseParams(3,0,0,0);
    if(self->cup == 5) SetCourseParams(4,0,0,0);
    if(self->cup == 6) SetCourseParams(5,0,0,0);
    if(self->cup == 7) SetCourseParams(6,0,0,0);
    self->unlocked=0;
    first=1;
    offset=self->second == 1 ? 4 : 0;
    for(i=0;i<4;i++) {
        if(RoundIsUnlocked(&g_playerData,i+offset)) {
            self->rounds[i]=1; self->unlocked++;
        } else if(first) { self->rounds[i]=0; first=0; }
        else self->rounds[i]=-1;
    }
    if(self->message) {
        if(RoundIsUnlocked(&g_playerData,self->second == 0 ? 3 : 7) == 1) {
            *self->label=0x175c;
            *self->value=FigureLabel(self)+8;
        } else {
            *self->label=0x175b;
            *self->value=clFlowFigure_Unlocks_rodata_8039B218[self->cup];
        }
    }
}
