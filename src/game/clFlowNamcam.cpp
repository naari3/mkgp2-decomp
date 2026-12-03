/*
 * clFlowNamcam: the "take your NamCam photo / pick a frame" flow scene.
 *
 *   Confirm      @ 0x801C53A0 (non-virtual helper of Update)
 *   Draw         @ 0x801C569C
 *   Update       @ 0x801C5890
 *   ~clFlowNamcam @ 0x801C5C34
 *   clFlowNamcam @ 0x801C5E00
 *
 * One original TU: the three former units ui/FrameSelection_Methods.c,
 * game/fn_801C5C34.cpp and game/MileageFlow_Init.cpp. Built with
 * -inline deferred, which emits functions last-to-first, so the source runs
 * in reverse address order (constructor first). See docs/notes/rtti_classes.md.
 * The RTTI names "clFlowNamcam"/"clFlowProcess" (.rodata 0x8039B1F8) and the
 * typeinfos (.sdata 0x806CFDD0) belong to this TU too.
 *
 * Register-identity notes (docs/notes/frameselection-native-20261025.md):
 *   - Confirm: the post-early-return body is a static inline helper. Written
 *     inline, `this` takes r31; through the inlined helper the target's
 *     player=r31 / self=r30 coloring comes out. auto_inline is switched off
 *     around Confirm so Update keeps its bl.
 *   - Update: the NamCam capture pump is an inline NamCam member, which puts
 *     the namcam pointer in r30 as in the target.
 */
#include "game/singleton.h"
#include "game/types/PlayerData.h"
#include "game/types/InputState.h"
#include "game/types/clFlowProcess.h"

typedef float f32;
typedef unsigned char u8;
typedef unsigned short u16;

extern "C" {
extern InputState *g_pInputState;

void *GetInputManager(void);
void *InputMgr_GetPlayer(void *mgr, int index);
void SetRumbleMode(int, int, int);
void GX_BeginDraw(void);
void GXTexModeSync(void);
int GetDisplayBufferIndex(void);
void *GetDisplayContext(int index);
void DrawNamCamImage(void *ctx, void *tex, int w, int h, int fmt, u16 left, u16 top, u16 right, u16 bottom, int, int, int);
void GX_EndDraw(int);
void SoundMgr_Play(int);
void SpriteHandle_DrawAllLayersThunk2(void);
void SprSlot_ClearAll(void);
void FlashFadeOverlay_Draw(void *overlay, f32, f32, f32, f32, f32, f32);
void SprSlot_Create(int, int, int, int, int);
void SprSlot_SetPos(f32, f32);
void SprSlot_Commit(void);
void RumbleUpdate(void);
u8 IsSyncReached(void);
void ResetIOPorts(void);
u8 GetVBlankFlag(void);
u8 VBlankValue_Get(void);
int NamCam_GetImageHandle(void *out, int);
void NamCam_LoadImage(void *handle, void *tex, void *out);
void NamCam_End(void);
void NamCam_Init(void);
void StartScreenFade(f32);
void PlayCursorMoveSE(void);
void PlaySoundDSP(int);
void SetSyncTarget(int);
void PreloadResource(int);
int GetCoinMilage(void *playerData);
int rand(void);
u8 IsCardValid(void);
void *FUN_8003b120(int);
void MemoryManager_Free(void *p);
void SetupBgSprites(int);
void InitRumbleController(int);
void SetRumbleOutput(int, int);
void DestroyRumbleController(void);
void EndScreenFade(int);
void ReleaseResource(int id);
void SpriteHandle_ResetAll(void);

extern PlayerData g_playerData;
#include "game/types/BackupData.h"
extern BackupData g_backupData;
extern u8 g_namCamFlag;
extern u8 g_confirmFlag;
extern int g_gameMode;
extern int g_characterId;
extern int g_consecutiveWinsTier;

extern const f32 FLOAT_CURSOR_LEFT_X;
extern const f32 FLOAT_CURSOR_Y;
extern const f32 FLOAT_CURSOR_RIGHT_X;
extern const f32 FLOAT_DELTA_TIME;
extern const f32 FLOAT_DELTA_TIME_2X;
extern const f32 FLOAT_FADE_OFFSET;
extern const f32 FLOAT_NAMCAM_BOTTOM;
extern const f32 FLOAT_NAMCAM_LEFT;
extern const f32 FLOAT_NAMCAM_TOP;
extern const f32 FLOAT_NAMCAM_RIGHT;
extern const f32 FLOAT_UNFOCUSED_ALPHA;
extern const f32 FLOAT_UNFOCUSED_SCALE;
extern const f32 FLOAT_FOCUSED_SCALE;
extern const f32 FLOAT_TITLE_STEP_X;
extern const f32 FLOAT_TITLE_BASE_X;
extern const f32 FLOAT_TITLE_POS_Y;
extern const f32 FLOAT_ANIM_RESET;
extern const f32 lbl_806D9C10;
extern const f32 lbl_806D9C14;
extern const f32 lbl_806D9C18;
extern const f32 lbl_806D9C1C;
extern const f32 lbl_806D9C20;
extern const f32 lbl_806D9C24;
extern const f32 lbl_806D9C28;
extern const f32 lbl_806D9C38;
extern const f32 lbl_806D9C60;
extern const f32 lbl_806D9C64;
}

struct Sprite {
    int pad_00; /* 0x00 */
    int pad_04; /* 0x04 */
    int pad_08; /* 0x08 */
    f32 posX;       /* 0x0C */
    f32 posY;       /* 0x10 */
    f32 scaleX;     /* 0x14 */
    f32 scaleY;     /* 0x18 */
    f32 rotation;   /* 0x1C */
    f32 alpha;      /* 0x20 */
    char tail[12];
    Sprite(int id, int flag, int anim);
    Sprite(int id, f32 x, f32 y, int flag);
    ~Sprite();
    void SetScale(f32 scale) { scaleX = scale; scaleY = scale; }
    void SetPos(f32 x, f32 y) { posX = x; posY = y; }
};

extern "C" {
u8 Sprite_AdvanceAnim(Sprite *spr, f32 dt);
void Sprite_Destroy(Sprite *spr, int flag);
void Sprite_SetAnimTime(Sprite *spr, f32 time);
void Sprite_SetAnimParam(Sprite *spr, int, short);
void SpriteAnim_Preload(Sprite *spr);
void SpriteAnim_SetFlag(Sprite *spr, int);
void SpriteAnim_Draw(Sprite *spr);
}

/* NamCam capture buffer (0x4B000 bytes) and its live/ready flags. */
struct NamCam {
    u8 active; /* 0x00 */
    u8 ready;  /* 0x01 */
    void *tex; /* 0x04 */

    NamCam() { active = 0; ready = 0; tex = 0; tex = FUN_8003b120(0x4b000); }
    ~NamCam() {
        MemoryManager_Free(tex);
        if (GetVBlankFlag()) {
            if (GetVBlankFlag() && active) {
                active = 0;
                NamCam_End();
            }
            tex = 0;
        }
    }
    void Start() {
        if (GetVBlankFlag()) {
            if (active == 1) {
                if (GetVBlankFlag() && active) {
                    active = 0;
                    NamCam_End();
                }
            }
            active = 1;
            ready = 0;
            NamCam_Init();
        }
    }
    void Pump() {
        int out[3]; /* THPDecGetInfo writes a 12-byte descriptor. */
        void *handle;

        if (GetVBlankFlag() != 0) {
            if (active != 0) {
                if (NamCam_GetImageHandle(&handle, 0) == 1) {
                    NamCam_LoadImage(handle, tex, &out);
                    ready = 1;
                }
            }
        }
    }
};

struct InputPlayer {
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual unsigned int vf8(int);
};

static inline InputState *GetInput(void) {
    return SINGLETON_INSTANCE(g_pInputState);
}

struct MileageEntry {
    int miles;
    short label, title;
};

class clFlowNamcam : public clFlowProcess {
public:
    /* 0x04 */ int selection;
    /* 0x08 */ int count;
    /* 0x0C */ u8 complete;
    /* 0x0D */ u8 available[0xB];
    /* 0x18 */ u8 skip;
    /* 0x19 */ u8 captured;
    /* 0x1A */ u8 pad_0x1a[2];
    /* 0x1C */ int counter;
    /* 0x20 */ int slot;
    /* 0x24 */ int ticks;
    /* 0x28 */ int syncWait;
    /* 0x2C */ int next;
    /* 0x30 */ Sprite *background;
    /* 0x34 */ Sprite *title;
    /* 0x38 */ Sprite *frameA;
    /* 0x3C */ Sprite *frameB;
    /* 0x40 */ Sprite *slots[2];
    /* 0x48 */ Sprite *cursorL;
    /* 0x4C */ Sprite *cursorR;
    /* 0x50 */ Sprite *icons[0xB];
    /* 0x7C */ Sprite *labels[0xB];
    /* 0xA8 */ Sprite *prompt;
    /* 0xAC */ NamCam *namcam;

    clFlowNamcam();
    int Confirm();
    virtual ~clFlowNamcam();
    virtual int Update();
    virtual void Draw();
};

/* ------------------------------------------------------------------ */
/* clFlowNamcam (0x801C5E00)                                          */
/* ------------------------------------------------------------------ */
/* Per-character (title, icon) animation ids, then the mileage frames. */
static short mileageCharacter[13][2] = {
    {0x1cb7,0xc32},{0x1cb8,0xc33},{0x1cc1,0xc3c},
    {0x1cbb,0xc36},{0x1cc3,0xc3e},{0x1cc0,0xc3b},
    {0x1cc2,0xc3d},{0x1cbc,0xc37},{0x1cb9,0xc34},
    {0x1cbf,0xc3a},{0x1cbd,0xc38},{0x1cba,0xc35},{0x1cbe,0xc39}
};
static MileageEntry mileageEntries[10] = {
    {70,0xc44,0x1cc9},{310,0xc40,0x1cc5},{550,0xc3f,0x1cc4},
    {790,0xc41,0x1cc6},{1030,0xc42,0x1cc7},{1270,0xc45,0x1cca},
    {1510,0xc47,0x1ccc},{1750,0xc43,0x1cc8},{1990,0xc48,0x1ccd},
    {2230,0xc46,0x1ccb}
};

clFlowNamcam::clFlowNamcam() {
    SetSyncTarget(0x13); PreloadResource(0x18dd);
    for(int i=0;i<11;i++) available[i]=0;
    available[0]=1;
    if(GetCoinMilage(&g_playerData)<mileageEntries[0].miles) available[rand()%10+1]=1;
    else for(int i=1;i<11;i++) if(GetCoinMilage(&g_playerData)>=mileageEntries[i-1].miles) available[i]=1;
    if(!IsCardValid()) for(int i=1;i<11;i++) available[i]=1;
    for(int i=0;i<11;i++) {
        if(i==0) {
            icons[i]=new Sprite(0x1b2,0,0);
            Sprite_SetAnimParam(icons[i],0xc32,mileageCharacter[g_characterId][1]); SpriteAnim_Preload(icons[i]);
            labels[i]=new Sprite(0x1ae,0,0);
            Sprite_SetAnimParam(labels[i],0x1cb7,mileageCharacter[g_characterId][0]); SpriteAnim_Preload(labels[i]);
        } else {
            if(available[i]) {
                icons[i]=new Sprite(0x1b3,0,0);
                Sprite_SetAnimParam(icons[i],0xc3f,mileageEntries[i-1].label); SpriteAnim_Preload(icons[i]);
                icons[i]->alpha=FLOAT_UNFOCUSED_ALPHA;
                icons[i]->SetScale(FLOAT_UNFOCUSED_SCALE);
                count++;
            } else icons[i]=new Sprite(0x1b1,1,0);
            labels[i]=new Sprite(0x1ae,0,0);
            Sprite_SetAnimParam(labels[i],0x1cb7,mileageEntries[i-1].title); SpriteAnim_Preload(labels[i]);
        }
        icons[i]->SetPos(FLOAT_TITLE_STEP_X*(float)i+FLOAT_TITLE_BASE_X,FLOAT_TITLE_POS_Y);
        SpriteAnim_SetFlag(icons[i],1);
        labels[i]->SetPos(lbl_806D9C20,lbl_806D9C60);
        SpriteAnim_SetFlag(labels[i],1);
    }
    background=new Sprite(0x1ad, lbl_806D9C20, lbl_806D9C38, 0);
    title=new Sprite(0x5e, FLOAT_TITLE_BASE_X, FLOAT_TITLE_POS_Y, 1);
    frameA=new Sprite(0x5f, lbl_806D9C20, lbl_806D9C38, 1);
    frameB=new Sprite(0x63, lbl_806D9C20, lbl_806D9C38, 1);
    slots[0]=new Sprite(0x60, lbl_806D9C20, lbl_806D9C64, 0);
    slots[1]=new Sprite(0x61, lbl_806D9C20, lbl_806D9C64, 0);
    complete=0; captured=0; slot=0; selection=0; counter=0; cursorL=0; cursorR=0; syncWait=0;
    namcam=new NamCam;
    next=-1;
    namcam->Start();
    if(GetInput()) { InputState* input=GetInput(); input->enabled=1; input->held=0; input->edge=0; }
    SetupBgSprites(0); g_confirmFlag=0;
    unsigned char allow=1;
    if(g_gameMode != 2 && !g_playerData.camera) allow=0;
    if(!allow || !GetVBlankFlag() || VBlankValue_Get() == 1) {
        if(g_gameMode == 0) next=0x15;
        else if(g_gameMode == 1) next=0x17;
        skip=1; prompt=0; ticks=0xd2;
    } else {
        skip=0;
        prompt=new Sprite(0xcd, FLOAT_ANIM_RESET, FLOAT_ANIM_RESET, 0);
        ticks=0; PlaySoundDSP(0x272); InitRumbleController(1); SetRumbleOutput(0,1);
    }
    EndScreenFade(0);
}

/* ------------------------------------------------------------------ */
/* ~clFlowNamcam (0x801C5C34)                                         */
/* ------------------------------------------------------------------ */
clFlowNamcam::~clFlowNamcam() {
    int i;

    EndScreenFade(1);
    if (GetInput()) {
        InputState *input = GetInput();
        input->enabled = 0;
        input->held = 0;
        input->edge = 0;
    }
    SetRumbleOutput(0, 0);
    DestroyRumbleController();
    delete prompt;
    delete slots[0];
    delete slots[1];
    delete frameB;
    delete frameA;
    delete title;
    delete background;
    delete cursorL;
    delete cursorR;
    delete namcam;
    for (i = 0; i < 11; i++) {
        delete icons[i];
        delete labels[i];
    }
    ReleaseResource(0x18DD);
    SpriteHandle_ResetAll();
    SetupBgSprites(1);
}

/* ------------------------------------------------------------------ */
/* Update (0x801C5890)                                                */
/* ------------------------------------------------------------------ */
int clFlowNamcam::Update() {
    int i;
    int prev;
    int n;
    InputState *input;

    RumbleUpdate();
    if (ticks != 0) {
        Sprite_AdvanceAnim(background, FLOAT_DELTA_TIME);
        Sprite_AdvanceAnim(title, FLOAT_DELTA_TIME);
        if (prompt != 0) {
            Sprite_AdvanceAnim(prompt, FLOAT_DELTA_TIME_2X);
        }
        if (--ticks == 0) {
            complete = 1;
            StartScreenFade(FLOAT_FADE_OFFSET);
            return next;
        }
        return -1;
    }
    if (complete != 0) {
        Sprite_AdvanceAnim(background, FLOAT_DELTA_TIME);
        SetSyncTarget(0x14);
        if (syncWait == 0) {
            if (IsSyncReached() != 0) {
                syncWait = 8;
            }
        } else {
            if (--syncWait <= 0) {
                if (captured != 0) {
                    ResetIOPorts();
                }
                next = 0x19;
            }
        }
        return next;
    }
    Sprite_AdvanceAnim(background, FLOAT_DELTA_TIME);
    namcam->Pump();
    input = GetInput();
    if (input != 0) {
        prev = selection;
        if (GetInput()->dir > 0) {
            for (n = 0xb; n != 0; n--) {
                if (++selection >= 0xb) {
                    selection = 0;
                }
                if (available[selection] != 0) {
                    break;
                }
            }
        } else if (GetInput()->dir < 0) {
            for (n = 0xb; n != 0; n--) {
                if (--selection < 0) {
                    selection = 0xa;
                }
                if (available[selection] != 0) {
                    break;
                }
            }
        }
        if (prev != selection) {
            Sprite *spr;

            icons[prev]->alpha = FLOAT_UNFOCUSED_ALPHA;
            spr = icons[prev];
            spr->scaleX = FLOAT_UNFOCUSED_SCALE;
            spr->scaleY = FLOAT_UNFOCUSED_SCALE;
            icons[selection]->alpha = FLOAT_FOCUSED_SCALE;
            spr = icons[selection];
            spr->scaleX = FLOAT_FOCUSED_SCALE;
            spr->scaleY = FLOAT_FOCUSED_SCALE;
            spr = title;
            spr->posX = FLOAT_TITLE_STEP_X * (f32)selection + FLOAT_TITLE_BASE_X;
            spr->posY = FLOAT_TITLE_POS_Y;
            PlayCursorMoveSE();
        }
    }
    for (i = 0; i < 0xb; i++) {
        Sprite_AdvanceAnim(icons[i], FLOAT_DELTA_TIME);
        Sprite_AdvanceAnim(labels[i], FLOAT_DELTA_TIME);
    }
    Sprite_AdvanceAnim(title, FLOAT_DELTA_TIME);
    if (slots[slot] != 0) {
        if (Sprite_AdvanceAnim(slots[slot], FLOAT_DELTA_TIME) == 0) {
            slot = (slot + 1) % 2;
            Sprite_SetAnimTime(slots[slot], FLOAT_ANIM_RESET);
        }
    }
    if (frameA != 0) {
        Sprite_AdvanceAnim(frameA, FLOAT_DELTA_TIME);
    }
    if (frameB != 0) {
        Sprite_AdvanceAnim(frameB, FLOAT_DELTA_TIME);
    }
    return Confirm();
}

/* ------------------------------------------------------------------ */
/* Draw (0x801C569C)                                                  */
/* ------------------------------------------------------------------ */
void clFlowNamcam::Draw() {
    int i;
    f32 dw;
    f32 dh;

    SpriteAnim_Draw(background);
    SpriteHandle_DrawAllLayersThunk2();
    SprSlot_ClearAll();
    dw = g_backupData.namCamOffsetX;
    dh = g_backupData.namCamOffsetY;
    if (skip == 0) {
        FlashFadeOverlay_Draw(namcam, lbl_806D9C10, lbl_806D9C14,
                              lbl_806D9C18, lbl_806D9C1C, dw, dh);
    }
    for (i = 0; i < 0xb; i++) {
        if (i != selection) {
            SpriteAnim_Draw(icons[i]);
        }
    }
    SpriteAnim_Draw(title);
    SpriteAnim_Draw(labels[selection]);
    SpriteAnim_Draw(icons[selection]);
    SprSlot_Create(0x18dd, 5, 0, 0, 0);
    SprSlot_SetPos(lbl_806D9C20, lbl_806D9C24);
    SprSlot_Commit();
    if (ticks == 0 && complete == 0) {
        if (slots[slot] != 0) {
            SpriteAnim_Draw(slots[slot]);
        }
        if (frameA != 0) {
            SpriteAnim_Draw(frameA);
        }
        if (frameB != 0) {
            SpriteAnim_Draw(frameB);
        }
        if (cursorL != 0) {
            SpriteAnim_Draw(cursorL);
        }
        if (cursorR != 0) {
            SpriteAnim_Draw(cursorR);
        }
    }
    if (ticks != 0) {
        if (prompt != 0) {
            SpriteAnim_Draw(prompt);
        }
    }
    if (skip != 0) {
        SprSlot_Create(0x50d, 5, 0, 0, 0);
        SprSlot_SetPos(lbl_806D9C20, lbl_806D9C28);
        SprSlot_Commit();
    }
}

/* ------------------------------------------------------------------ */
/* Confirm (0x801C53A0)                                               */
/* ------------------------------------------------------------------ */
static inline int ConfirmTick(clFlowNamcam *self) {
    InputPlayer *player;
    u8 confirmed;

    self->counter++;
    if (self->counter == 0x168) {
        Sprite *spr;

        self->cursorL = new Sprite(0x5b, 1, 0);
        self->cursorR = new Sprite(0x5b, 1, 0);
        spr = self->cursorL;
        spr->posX = FLOAT_CURSOR_LEFT_X;
        spr->posY = FLOAT_CURSOR_Y;
        spr = self->cursorR;
        spr->posX = FLOAT_CURSOR_RIGHT_X;
        spr->posY = FLOAT_CURSOR_Y;
    }
    if (self->counter == 0x1e0) {
        PlaySoundDSP(0x276);
    }
    if (self->counter == 0x21c) {
        PlaySoundDSP(0x277);
    }
    if (self->counter == 0x258) {
        PlaySoundDSP(0x278);
    }
    confirmed = 0;
    player = (InputPlayer *)InputMgr_GetPlayer(GetInputManager(), 0);
    if (self->cursorL != 0) {
        if (Sprite_AdvanceAnim(self->cursorL, FLOAT_DELTA_TIME) == 0) {
            confirmed = 1;
        }
    }
    if (self->namcam->ready != 0) {
        if (player->vf8(0x2000) != 0) {
            confirmed = 1;
        }
    }
    if (self->cursorR != 0) {
        Sprite_AdvanceAnim(self->cursorR, FLOAT_DELTA_TIME);
    }
    if (confirmed != 0) {
        SetRumbleMode(0, 1, 1);
        Sprite_Destroy(self->cursorL, 1);
        Sprite_Destroy(self->cursorR, 1);
        self->cursorL = 0;
        self->cursorR = 0;
        if (self->namcam->ready != 0) {
            void *ctx;
            int cfgX;
            int cfgY;

            GX_BeginDraw();
            GXTexModeSync();
            cfgX = g_backupData.namCamOffsetX;
            cfgY = g_backupData.namCamOffsetY;
            ctx = GetDisplayContext(GetDisplayBufferIndex());
            DrawNamCamImage(ctx, self->namcam->tex, 0x140, 0xf0, 6,
                            (int)FLOAT_NAMCAM_LEFT - cfgX - 7,
                            (int)FLOAT_NAMCAM_TOP - cfgY - 0xa,
                            (int)FLOAT_NAMCAM_RIGHT - cfgX - 7,
                            (int)FLOAT_NAMCAM_BOTTOM - cfgY - 0xa,
                            0x80, 0x80, 4);
            GX_EndDraw(0);
            self->captured = 1;
            SoundMgr_Play(0x16);
            g_namCamFlag = 1;
            g_confirmFlag = 1;
        }
        g_consecutiveWinsTier = self->selection;
        if (g_gameMode == 0) {
            self->next = 0x15;
        } else if (g_gameMode == 1) {
            self->next = 0x17;
        }
        self->ticks = 0x50;
        return -1;
    }
    return self->next;
}

#pragma auto_inline off
int clFlowNamcam::Confirm() {
    if (next != -1) {
        return next;
    }
    return ConfirmTick(this);
}
#pragma auto_inline reset

