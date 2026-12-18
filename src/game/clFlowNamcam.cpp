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
 *   - Update: the NamCam capture pump is an inline NamCamCapture member, which puts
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
class clInputInterface *InputMgr_GetPlayer(void *mgr, int index);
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
void *AllocArray(int);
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

extern const f32 FLOAT_NAMCAM_LEFT;
extern const f32 FLOAT_NAMCAM_TOP;
extern const f32 FLOAT_NAMCAM_RIGHT;
extern const f32 FLOAT_NAMCAM_BOTTOM;
}

#include "game/types/Sprite.h"

extern "C" {
u8 Sprite_AdvanceAnim(Sprite *spr, f32 dt);
void Sprite_Destroy(Sprite *spr, int flag);
void Sprite_SetAnimTime(Sprite *spr, f32 time);
void Sprite_SetAnimParam(Sprite *spr, int, short);
void SpriteAnim_Preload(Sprite *spr);
void SpriteAnim_SetFlag(Sprite *spr, int);
void SpriteAnim_Draw(Sprite *spr);
}

#include "game/types/NamCamCapture.h"

#include "game/types/clInputInterface.h"

static inline InputState *GetInput(void) {
    return SINGLETON_INSTANCE(g_pInputState);
}

struct MileageEntry {
    int miles;
    short label, title;
};

#include "game/types/clFlowNamcam.h"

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
                icons[i]->alpha=0.7f;
                icons[i]->SetScale(0.6f);
                count++;
            } else icons[i]=new Sprite(0x1b1,1,0);
            labels[i]=new Sprite(0x1ae,0,0);
            Sprite_SetAnimParam(labels[i],0x1cb7,mileageEntries[i-1].title); SpriteAnim_Preload(labels[i]);
        }
        icons[i]->SetPos(51.0f*(float)i+65.0f,308.0f);
        SpriteAnim_SetFlag(icons[i],1);
        labels[i]->SetPos(320.0f,137.0f);
        SpriteAnim_SetFlag(labels[i],1);
    }
    background=new Sprite(0x1ad, 0, 320.0f, 240.0f);
    title=new Sprite(0x5e, 1, 65.0f, 308.0f);
    frameA=new Sprite(0x5f, 1, 320.0f, 240.0f);
    frameB=new Sprite(0x63, 1, 320.0f, 240.0f);
    slots[0]=new Sprite(0x60, 0, 320.0f, 440.0f);
    slots[1]=new Sprite(0x61, 0, 320.0f, 440.0f);
    complete=0; captured=0; slot=0; selection=0; counter=0; cursorL=0; cursorR=0; syncWait=0;
    namcam=new NamCamCapture;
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
        prompt=new Sprite(0xcd, 0, 0.0f, 0.0f);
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
        Sprite_AdvanceAnim(background, 0.0165f);
        Sprite_AdvanceAnim(title, 0.0165f);
        if (prompt != 0) {
            Sprite_AdvanceAnim(prompt, 0.033f);
        }
        if (--ticks == 0) {
            complete = 1;
            StartScreenFade(-57.0f);
            return next;
        }
        return -1;
    }
    if (complete != 0) {
        Sprite_AdvanceAnim(background, 0.0165f);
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
    Sprite_AdvanceAnim(background, 0.0165f);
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

            icons[prev]->alpha = 0.7f;
            spr = icons[prev];
            spr->scaleX = 0.6f;
            spr->scaleY = 0.6f;
            icons[selection]->alpha = 1.0f;
            spr = icons[selection];
            spr->scaleX = 1.0f;
            spr->scaleY = 1.0f;
            spr = title;
            spr->x = 51.0f * (f32)selection + 65.0f;
            spr->y = 308.0f;
            PlayCursorMoveSE();
        }
    }
    for (i = 0; i < 0xb; i++) {
        Sprite_AdvanceAnim(icons[i], 0.0165f);
        Sprite_AdvanceAnim(labels[i], 0.0165f);
    }
    Sprite_AdvanceAnim(title, 0.0165f);
    if (slots[slot] != 0) {
        if (Sprite_AdvanceAnim(slots[slot], 0.0165f) == 0) {
            slot = (slot + 1) % 2;
            Sprite_SetAnimTime(slots[slot], 0.0f);
        }
    }
    if (frameA != 0) {
        Sprite_AdvanceAnim(frameA, 0.0165f);
    }
    if (frameB != 0) {
        Sprite_AdvanceAnim(frameB, 0.0165f);
    }
    return Confirm();
}

/* ASSUMED: a function the linker dropped. The pool holds 240, 0, 1 between
 * Draw's and Update's constants (the deferred compile emits the file
 * last-defined first), and no surviving function uses them in that order;
 * only the constants are known, the body is a guess. */
void clFlowNamcam_ResetSprite(Sprite *spr) {
    spr->y = 240.0f;
    spr->time = 0.0f;
    spr->alpha = 1.0f;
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
        FlashFadeOverlay_Draw(namcam, 98.0f, 2.0f,
                              542.0f, 286.0f, dw, dh);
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
    SprSlot_SetPos(320.0f, 388.0f);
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
        SprSlot_SetPos(320.0f, 160.0f);
        SprSlot_Commit();
    }
}

/* ------------------------------------------------------------------ */
/* Confirm (0x801C53A0)                                               */
/* ------------------------------------------------------------------ */
static inline int ConfirmTick(clFlowNamcam *self) {
    clInputInterface *player;
    u8 confirmed;

    self->counter++;
    if (self->counter == 0x168) {
        Sprite *spr;

        self->cursorL = new Sprite(0x5b, 1, 0);
        self->cursorR = new Sprite(0x5b, 1, 0);
        spr = self->cursorL;
        spr->x = 124.0f;
        spr->y = 148.0f;
        spr = self->cursorR;
        spr->x = 514.0f;
        spr->y = 148.0f;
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
    player = InputMgr_GetPlayer(GetInputManager(), 0);
    if (self->cursorL != 0) {
        if (Sprite_AdvanceAnim(self->cursorL, 0.0165f) == 0) {
            confirmed = 1;
        }
    }
    if (self->namcam->ready != 0) {
        if (player->GetPressed(0x2000) != 0) {
            confirmed = 1;
        }
    }
    if (self->cursorR != 0) {
        Sprite_AdvanceAnim(self->cursorR, 0.0165f);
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

/* Built with -inline deferred,noauto (configure.py): Confirm stays a call. */
int clFlowNamcam::Confirm() {
    if (next != -1) {
        return next;
    }
    return ConfirmTick(this);
}

/* The camera frame's edges. Confirm converts them with fctiwz at run time.
 * Defined after it: a constant whose value the compiler has seen when it
 * reads the conversion is folded (also when volatile). The deferred
 * compile still pools them ahead of every literal. */
const f32 FLOAT_NAMCAM_LEFT = 96.75f;
const f32 FLOAT_NAMCAM_TOP = 32.375f;
const f32 FLOAT_NAMCAM_RIGHT = 239.25f;
const f32 FLOAT_NAMCAM_BOTTOM = 207.625f;
