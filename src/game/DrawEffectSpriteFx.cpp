/* Effect callbacks, 0x800B0654..0x800B4C28: toon smoke, the character pop,
 * particle bursts, debris, the pump's ink, the ojama screen and frame, rising
 * text, the magnet ring and item models drawn on a kart (banana train, rabbit
 * ears). */
#include "game/DegToRad.h"
#include "game/ItemPlaceInline.h"
#include "game/SoundIds.h"
#include <dolphin/gx/GXEnum.h>
#include "game/ItemFinish.h"
#include "game/types/HSD_RenderMode.h"
#include "game/types/Matrix44.h"
#include "game/types/RaceContextSlot.h"
#include "game/types/math_fns.h"
#include "game/ItemMotionInline.h"
#include "game/ItemSpriteInline.h"
#include "game/AnimState.h"
#include "game/types/HSD_JObj.h"
#include "game/ItemObjectManager.h"
#include "game/clNormal3D.h"

#include "game/types/ResCtrl.h"
#include "game/GameIds.h"
#include "game/types/DebrisResponder.h"

#include "game/DrawEffectAccess.h"
#include "game/types/DrawEffect.h"
#include "game/DrawEffectSlotInline.h"
#include "game/types/Vec.h"
#include "game/types/ItemObject.h"
#include "game/ItemTimer.h"
#include "game/types/ItemWorkCommon.h"
#include "game/ItemEffectBusPrivate.h"
#include "game/types/KartDriver.h"
#include "game/PlayerData.h"
#include "game/types/PcbLinkSlot.h"
#include "game/types/Vec2.h"
#include "game/DrawEffectSpriteFx.h"
#include "game/MathLib.h"
#include "game/SpriteHandle.h"
#include <dolphin/gx.h>
#include "game/types/VfxSlot.h"
#include "game/speed_curves.h"
#include "game/types/AnimEntry.h"
#include "game/Item.h"
#include "game/BootDispatcher.h"
#include "game/types/SpriteSlot.h"
#include "game/JointByName.h"
#include "game/clGame.h"
#include "game/Scene3D.h"
#include "game/cLNormal3DWrap.h"
#include <dolphin/mtx.h>
#include "game/clDrawManager.h"
#include "game/DrawEffectPool.h"
#include "game/types/teSingleton.h"
#include "sysdolphin/baselib/cobj.h"
#include "sysdolphin/baselib/state.h"
#include "game/FaceEffect.h"
#include "game/SoundMgr_SE.h"
#include "game/ResourceTable.h"
#include "sysdolphin/baselib/displayfunc.h"
#include "game/types/operator_new.h"
#include "game/FloatStep.h"
#include "game/SpriteShowInline.h"
#include "game/AngleTurnInline.h"
#include "game/KeepWithin.h"
#undef Mtx44_Translate /* PompInkDrip_Render passes an address */
/* .rodata 0x80328EB8..0x80329908 starts with the shared speed table; the
 * file's static tables are addressed from it. */

/* .data: the rabbit ears offsets per character, the two AnimState descriptions
 * of PompInkDrip and the chara pop joint names. */
Vec g_usaMimiEarsOffsets[CHARA_COUNT] = {
    { 0.0f, 3.0f, 0.0f },
    { 0.0f, 4.5f, 0.0f },
    { 0.0f, 2.0f, 0.0f },
    { 0.0f, 2.5f, 0.0f },
    { 0.0f, 1.0f, 0.0f },
    { 0.0f, 3.0f, 0.0f },
    { 0.0f, 1.5f, 0.0f },
    { 0.0f, 3.0f, 0.0f },
    { 0.0f, 4.0f, 0.0f },
    { 0.0f, 4.0f, 0.0f },
    { 0.0f, 2.0f, 0.0f },
    { 0.0f, 3.0f, 0.0f },
    { 0.0f, 1.7f, -1.0f }
};

/* key frame times, ended by -1 (ANIMTRACK_KEYS) */
int g_twinOverlayAnimA_track0[5] = {
    0, 2, 150, 210, -1
};
float g_twinOverlayAnimA_track8[4] = {
    1.0f, 1.4f, 1.4f, 1.4f
};
float g_twinOverlayAnimA_track9[4] = {
    1.0f, 1.4f, 2.4f, 2.4f
};
float g_twinOverlayAnimA_track11[4] = {
    1.0f, 1.0f, 1.0f, 0.0f
};
AnimEntry g_twinOverlayAnimA[5] = {
    { ANIMTRACK_KEYS, &g_twinOverlayAnimA_track0 },
    { ANIMTRACK_SCALE_X, &g_twinOverlayAnimA_track8 },
    { ANIMTRACK_SCALE_Y, &g_twinOverlayAnimA_track9 },
    { ANIMTRACK_VALUE, &g_twinOverlayAnimA_track11 },
    { ANIMTRACK_END, 0 }
};

/* key frame times, ended by -1 (ANIMTRACK_KEYS) */
int g_twinOverlayAnimB_track0[4] = {
    0, 7, 210, -1
};
float g_twinOverlayAnimB_track8[3] = {
    0.1f, 1.0f, 1.0f
};
float g_twinOverlayAnimB_track9[3] = {
    0.1f, 1.0f, 2.0f
};

/* key frame times, ended by -1 (ANIMTRACK_KEYS) */
int g_twinOverlayAnimB_track0b[4] = {
    0, 150, 210, -1
};
float g_twinOverlayAnimB_track11[3] = {
    1.0f, 1.0f, 0.0f
};
AnimEntry g_twinOverlayAnimB[6] = {
    { ANIMTRACK_KEYS, &g_twinOverlayAnimB_track0 },
    { ANIMTRACK_SCALE_X, &g_twinOverlayAnimB_track8 },
    { ANIMTRACK_SCALE_Y, &g_twinOverlayAnimB_track9 },
    { ANIMTRACK_KEYS, &g_twinOverlayAnimB_track0b },
    { ANIMTRACK_VALUE, &g_twinOverlayAnimB_track11 },
    { ANIMTRACK_END, 0 }
};

const unsigned char g_particleBurstColors[20] = { 0xFF, 0xFF, 0xFF, 0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00, 0xFF, 0xFF, 0xFF, 0x00, 0xFF, 0x00, 0xFF, 0x00, 0x00 };

/* Defined below. */
void Effect_ToonSmoke_Update(DrawEffect *self);
void Item_CharaPop_Part_Update(ItemObject *self);
/*
 * PompInkDrip @ 0x800B1670..0x800B1C88.
 *
 * Two-sprite overlay effect: Update spawns two DrawEffect children and two
 * AnimState instances, registers AddDraw as the draw callback; AddDraw
 * queues Render in the sorted draw list; Render draws the child sprite
 * twice, billboarded towards the camera at two fixed screen offsets.
 */
/* state.h leaves it out: the GX enum header does not go with every unit that
 * includes state.h (clCSSceneTest.cpp). */
extern "C" void HSD_StateSetCullMode(GXCullMode mode);
/* GX state for the carrot and ribbon trails: camera view matrix, alpha
 * blend, one texture; position (f32), color (rgba8) and texcoord (f32)
 * sent direct. 0 when there is no current camera. */
static unsigned char SpriteFx_SetupGX() {
    HSD_CObj *cobj = HSD_CObjGetCurrent();
    if (cobj == 0) {
        return 0;
    }
    GXLoadPosMtxImm(HSD_CObjGetViewingMtxPtr(cobj), GX_PNMTX0);
    GXSetCurrentMtx(GX_PNMTX0);
    GXSetAlphaCompare(GX_GREATER, 0, GX_AOP_OR, GX_GREATER, 0);
    GXSetChanCtrl(GX_COLOR0A0, 0, GX_SRC_VTX, GX_SRC_VTX, 0, GX_DF_NONE, GX_AF_NONE);
    HSD_StateSetCullMode(GX_CULL_NONE);
    GXSetZMode(1, GX_LEQUAL, 1);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_SET);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, 0, GX_PTIDENTITY);
    GXSetNumChans(1);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevOp(GX_TEVSTAGE0, GX_MODULATE);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    return 1;
}

/* A 640x480 screen position to the point in front of the course camera. */
static void ScreenToWorld(Vec *out, Vec screen) {
    Vec view;
    view.x = 0.0021f * (screen.x - 320.0f);
    view.y = -0.0021f * (screen.y - 240.0f);
    view.z = screen.z - 1.0f;
    PSMTXMultVec(g_courseScene3D->GetInvViewMatrix(), &view, &view);
    Vec3_Copy(out, &view);
}

/* A carrot's matrix: scaled down and turned to face the camera. */
static void Carrot_Billboard(float m[4][4]) {
    Vec eye, at;
    float yaw;
    g_courseScene3D->GetEyePosition(&eye);
    g_courseScene3D->GetInterest(&at);
    float pitch = Vec3_PitchTo(&at, &eye);
    yaw = Vec3_HorizontalYawTo(&at, &eye);
    Matrix4_Identity(m);
    Mtx44_Scale_Uniform(0.072000004f, m, m);
    Matrix4_PreMultiplyRotX(pitch, m, m);
    Matrix4_PreMultiplyRotY(yaw, m, m);
}
struct Carrots {
    KartDriver *thrower;   /* 0x00 */
    KartDriver *victim;    /* 0x04 the kart whose screen they cover */
    int names[2];          /* 0x08 the two name sprites (NameSprites_Select) */
    int timer;             /* 0x10 */
    int skipDelay;         /* 0x14 */
    int holdDelay;         /* 0x18 */
    int counter;           /* 0x1C */
    Vec2 pos[3];           /* 0x20 */
    float yaw[3];          /* 0x38 */
    signed char gone[3];   /* 0x44 */
    int se;                /* 0x48 */
};
/* What a ribbon's front sprite shows. */
enum { RIBBON_FACE = 0, RIBBON_CAP = 1, RIBBON_OTHER = 2 };
static int Ribbon_GetKind(int id) {
    switch (id) {
    case RES_CP_FACE_MARIO:
    case RES_CP_FACE_LUIGI:
    case RES_CP_FACE_WARIO:
    case RES_CP_FACE_PEACH:
    case RES_CP_FACE_BOWSER:
    case RES_CP_FACE_TOAD:
    case RES_CP_FACE_DK:
    case RES_CP_FACE_YOSHI:
    case RES_CP_FACE_PACMAN:
    case RES_CP_FACE_MSPACMAN:
    case RES_CP_FACE_BLINKY:
    case RES_CP_FACE_WALUIGI:
    case RES_CP_FACE_MAMETCH:
    case RES_CP_FACE_ROBO_BLACK:
    case RES_CP_FACE_ROBO_WHITE:
        return RIBBON_FACE;
    case RES_CP_MARIO_CAP:
    case RES_CP_CAP_LUIGI:
    case RES_CP_CAP_PACMAN:
    case RES_CP_CAP_WALUIGI:
    case RES_CP_CAP_PEACH:
    case RES_CP_CAP_YOSHI:
    case RES_CP_CAP_BLINKY:
    case RES_CP_CAP_MAMETCH:
    case RES_CP_CAP_MSPACMAN:
    case RES_CP_CAP_TOAD:
    case RES_CP_CAP_WARIO:
    case RES_CP_CAP_DK:
    case RES_CP_CAP_BOWSER:
        return RIBBON_CAP;
    default:
        return RIBBON_OTHER;
    }
}

/*
 * ParticleBurst @ 0x800B4164..0x800B4804.
 *
 * A burst of 36 coloured quads: Update allocates the particle array, gives
 * each particle a random launch velocity/spin (the second half launches
 * with a per-particle delay), then integrates them with gravity until all
 * have left the screen; DrawCb queues Draw in the sorted draw list; Draw
 * emits one screen-space quad per live particle through the GX FIFO.
 */
struct BurstParticle {
    float x;      /* 0x00 */
    float y;      /* 0x04 */
    float z;      /* 0x08 */
    float rot;    /* 0x0C */
    float vx;     /* 0x10 */
    float vy;     /* 0x14 */
    float vrot;   /* 0x18 */
    signed char delay; /* 0x1C */
    signed char dead;  /* 0x1D */
};

/* Defined below. */
void Effect_ParticleBurst_Draw(void *arg);
/* The first half of the particles is drawn in front, the second behind. */
enum BurstLayer { BURST_NEAR, BURST_FAR };
/* The rising text's tuning (.sdata 0x806CF2F8..0x806CF310). */
unsigned int g_risingTextDuration = 15; /* boost frames */
float g_risingTextVelocityY = -25.0f;   /* start velocity */
float g_risingTextBoostAccel = 2.0f;
float g_risingTextAccel = 0.4f;
float g_risingTextBoostGrowth = 1.5f;
float g_risingTextMaxScale = 15.0f;
float g_risingTextGrowth;        /* growth after the boost (zero: .sbss, never set) */
/* Defined below. */
void Effect_DebrisArray_DrawForward(void *arg);
void PompInkDrip_Render(void *arg);
void PompInkDrip_AddDraw(void *arg);
void Effect_PompSquash_Update(DrawEffect *self);
void Effect_InkTip_Update(DrawEffect *self);
void Item_OjamaScreen_Render(void *arg);
void Item_OjamaScreen_AddDraw(void *arg);
void Effect_OjamaFrameBoard_Draw(void *arg);
void Effect_OjamaFrameBoard_DrawCb(void *arg);
void Effect_ParticleBurst_DrawCb(void *arg);
void Effect_ParticleBurst_Update(DrawEffect *self);
void Item_RisingTextSprite_Update(ItemObject *self);
void Effect_DebrisArray_DrawCb(void *arg);

/* Effect_DebrisArray_Update (the bikuri hako's shards): Item_BikuriHako
 * spawns it where the box breaks, at its position and velocity. A
 * DebrisResponder owns and moves the pieces; the effect is freed when they
 * are done. */
void Effect_DebrisArray_Update(DrawEffect *self)
{
    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        self->work.responder = new DebrisResponder(self->pos, self->vel);
        self->slot.draw = Effect_DebrisArray_DrawCb;
        self->slot.drawArg = self;
        ++self->state;
        /* fall through */
    case DRAWEFFECT_STATE_RUN:
        if (self->work.responder->TickDebris() == 1) {
            delete self->work.responder;
            self->Free();
            return;
        }
    }
    if (self->finished) {
        delete self->work.responder;
        self->Free();
    }
}

void Effect_DebrisArray_DrawCb(void *arg) {
    DrawEffect *self = (DrawEffect *)arg;
    teSingleton<clDrawManager>::GetInstance()->AddSorted_DepthRange(Effect_DebrisArray_DrawForward, self, self->pos.x,
                                           self->pos.y, self->pos.z, 0.0f);
}

void Effect_DebrisArray_DrawForward(void *arg) {
    DrawEffect *self = (DrawEffect *)arg;
    self->work.responder->Rebind();
}

/* What the bikuri hako shows the kart it hits (Item_BikuriHako, when that
 * kart draws effects): the rising text sprite at the box and the screen
 * burst, then this one-shot effect frees itself. */
void Effect_RisingTextAndBurst_Spawn(DrawEffect *self) {
    Vec3_Copy(
        &(ItemObject_AllocFromPool(Item_RisingTextSprite_Update))->position,
        &self->pos);
    DrawEffect_SpawnDirect(Effect_ParticleBurst_Update);
    self->Free();
}

/* Screen-space text sprite (ITEMMODEL_IT_W_04_EFFECT) that rises from the
 * screen centre while growing, then is freed once it leaves the top of the
 * 640x480 view. Speed and growth come from the tunable globals in .sdata.
 * Screen coords are unprojected through the course scene's cached projection
 * matrix. */
void Item_RisingTextSprite_Update(ItemObject *self) {
    ItemWorkCommon *work = &self->common;
    switch (self->state) {
    case ITEM_STATE_SPAWN:
        self->sprite.InitBillboard(ITEMMODEL_IT_W_04_EFFECT);
        self->sprite.flags = SPRITE_ALWAYS_VISIBLE;
        self->sprite.SetAnim(3);
        Vec3_Set(&self->position, 320.0f, 240.0f, 0.0f);
        self->velocity.y = g_risingTextVelocityY;
        self->scale = 0.0f;
        (work->timers[0]) = g_risingTextDuration;
        self->state = ITEM_STATE_ACTIVE;
    case ITEM_STATE_ACTIVE:
        if ((work->timers[0]) != 0) {
            self->velocity.y += g_risingTextBoostAccel;
        } else {
            self->velocity.y += g_risingTextAccel;
        }
        self->position.y += self->velocity.y;
        if ((work->timers[0]) != 0) {
            self->scale += g_risingTextBoostGrowth;
        } else {
            self->scale += g_risingTextGrowth;
        }
        KeepAtMost(self->scale, g_risingTextMaxScale);
        if (720.0f < self->position.y) {
            self->FreeToPool();
            return;
        }
        break;
    }

    Vec pos;
    ScreenToWorld(&pos, self->position);
    float scale = 0.02f * self->scale;
    self->sprite.SetTransform(pos, self->rotation, scale);
    Timers_Tick(work->timers);
}

/* The screen burst of Effect_RisingTextAndBurst_Spawn: 36 pieces thrown out
 * of the screen centre, half of them a little later and behind, falling until
 * they leave the screen. */
void Effect_ParticleBurst_Update(DrawEffect *self) {
    int i;
    float speed;

    int allDead = 1;
    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        self->slot.flags = SPRITE_ALWAYS_VISIBLE;
        self->work.particles = new BurstParticle[36];
        for (i = 0; i < 36; i++) {
            BurstLayer late = i >= 36 / 2 ? BURST_FAR : BURST_NEAR;
            self->work.particles[i].x = 320.0f;
            self->work.particles[i].y = 240.0f;
            if (!late) {
                self->work.particles[i].z = 0.1f;
            } else {
                self->work.particles[i].z = -0.1f;
            }
            if (late) {
                speed = Rand_RangeFloat(8.0f, 12.0f);
            } else {
                speed = Rand_RangeFloat(8.0f, 15.0f);
            }
            float angle = DEG_TO_RAD(180.0f + Rand_RangeFloat(-90.0f, 90.0f));
            self->work.particles[i].vx = speed * sinf(angle);
            self->work.particles[i].vy = speed * cosf(angle);
            self->work.particles[i].rot = Angle_Wrap(DEG_TO_RAD(Rand_RangeFloatMax(360.0f)));
            self->work.particles[i].vrot = Rand_RangeFloat(DEG_TO_RAD(5.0f), DEG_TO_RAD(10.0f));
            if (0.0f < self->work.particles[i].vx) {
                self->work.particles[i].vrot *= -1.0f;
            }
            if (!late) {
                self->work.particles[i].delay = 0;
            } else {
                self->work.particles[i].delay = i % 10;
            }
            self->work.particles[i].dead = 0;
        }
        self->slot.draw = Effect_ParticleBurst_DrawCb;
        self->slot.drawArg = self;
        self->state++;
    case DRAWEFFECT_STATE_RUN:
        float edge = 50.0f;
        for (i = 0; i < 36; i++) {
            if (self->work.particles[i].dead == 0) {
                if (self->work.particles[i].delay != 0) {
                    self->work.particles[i].delay--;
                } else {
                    self->work.particles[i].vy += 0.1f;
                    self->work.particles[i].x += self->work.particles[i].vx;
                    self->work.particles[i].y += self->work.particles[i].vy;
                    self->work.particles[i].rot =
                        Angle_Wrap(self->work.particles[i].rot + self->work.particles[i].vrot);
                    if (self->work.particles[i].x < -edge) {
                        self->work.particles[i].dead = 1;
                    }
                    if (690.0f < self->work.particles[i].x) {
                        self->work.particles[i].dead = 1;
                    }
                    if (self->work.particles[i].y < -edge) {
                        self->work.particles[i].dead = 1;
                    }
                    if (530.0f < self->work.particles[i].y) {
                        self->work.particles[i].dead = 1;
                    }
                }
            }
            if (self->work.particles[i].dead == 0) {
                allDead = 0;
            }
        }
        if (allDead) {
            delete[] self->work.particles;
            self->Free();
        }
        break;
    }
}

void Effect_ParticleBurst_DrawCb(void *arg) {
    Vec place = { 0.0f, 0.0f, 1.0f };
    Mtx44_TransformVec3(&place, g_drawEffectCamera.world, place);
    teSingleton<clDrawManager>::GetInstance()->AddSorted_NoDepthBias(Effect_ParticleBurst_Draw,
                                                                     arg, place.x, place.y, place.z, 0.0f);
}

/* Draws the burst's pieces as coloured, turning quads in screen space. */
void Effect_ParticleBurst_Draw(void *arg) {
    DrawEffect *self = (DrawEffect *)arg;
    float x;
    float y;
    float z;

    HSD_StateSetCullMode(GX_CULL_NONE);
    HSD_StateInitDirect(0, RENDER_XLU | RENDER_VERTEX);
    GXSetZMode(1, GX_LEQUAL, 1);
    float lo = 0.02f;
    lo = -lo;
    for (int i = 0; i < 36; i++) {
        BurstParticle *p = &self->work.particles[i];
        if (p->dead == 0 && p->delay == 0) {
            float m[4][4];
            float rowMajor[3][4];
            x = 0.0021f * (p->x - 320.0f);
            y = -0.0021f * (p->y - 240.0f);
            z = p->z - 1.0f;
            const unsigned char *color = ((const unsigned char(*)[3])g_particleBurstColors)[i % 6];
            int red = color[0];
            int green = color[1];
            int blue = color[2];
            Matrix4_Identity(m);
            Matrix4_PreMultiplyRotZ(self->work.particles[i].rot, m, m);
            Matrix4_PreMultiplyTranslation(x, y, z, m, m);
            Mtx_TransposeFromMtx44(rowMajor, m);
            GXLoadPosMtxImm(rowMajor, GX_PNMTX0);
            GXSetCurrentMtx(GX_PNMTX0);
            GXBegin(GX_QUADS, GX_VTXFMT0, 4);
            float zero = 0.0f;
            float hi = 0.02f;
            GXPosition3f32(lo, lo, zero);
            GXColor4u8(red, green, blue, 0xFF);
            GXPosition3f32(hi, lo, zero);
            GXColor4u8(red, green, blue, 0xFF);
            GXPosition3f32(hi, hi, zero);
            GXColor4u8(red, green, blue, 0xFF);
            GXPosition3f32(lo, hi, zero);
            GXColor4u8(red, green, blue, 0xFF);
        }
    }
}

/* The rotating ring (ef_magnet_glow/_ring.dat) that follows the magnet item
 * (Item_Tick_Magnet.cpp), 0x800B3C8C..0x800B4164: a DrawEffect entry whose
 * work area is a MagnetRingWork (DrawEffect::ring). */
void Effect_MagnetRing_Draw(void *arg);
void Effect_MagnetRing_DrawCb(void *arg);

/* The ring's per-frame callback. On the first frame it spawns the two
 * magnet effects (FXMODEL_MAGNET_GLOW and FXMODEL_MAGNET_RING, hidden; Draw
 * shows them itself)
 * and installs Effect_MagnetRing_DrawCb; once the owner sets finished it
 * frees them and itself. */
void Effect_MagnetRing_Update(DrawEffect *self) {
    if (self->state == DRAWEFFECT_STATE_SETUP) {
        self->ring.slotA = DrawEffect_SpawnDirect(Effect_Noop_Update);
        self->ring.slotB = DrawEffect_SpawnDirect(Effect_Noop_Update);
        self->ring.slotA->slot.BindResource(FXMODEL_MAGNET_GLOW);
        self->ring.slotB->slot.BindResource(FXMODEL_MAGNET_RING);
        self->ring.slotA->slot.visible = 0;
        self->ring.slotB->slot.visible = 0;
        self->ring.masterPhase = 0.0f;
        self->slot.draw = Effect_MagnetRing_DrawCb;
        self->slot.drawArg = self;
        self->state++;
    }
    if (self->finished != 0) {
        self->ring.slotA->Free();
        self->ring.slotB->Free();
        self->Free();
    }
}

/* Called by the magnet item each frame: copies the item's matrix, takes
 * the item's alpha for the pieces, puts the ring at the item and advances
 * the master phase, the sin phase and the three staggered arm phases.
 * The master phase is advanced with `++`: `+= 1.0f` swaps the registers of
 * the 1.0 and the wrap test's 90.0. */
void DrawEffect::MagnetRing_FollowItem(float itemMtx[3][4], float alpha) {
    if (this != 0) {
        Mtx_TransposeToMtx44(ring.mtx, itemMtx);
        slot.alpha = alpha;
        Mtx44_GetTranslation_ColMajor(&pos, ring.mtx);

        ring.masterPhase++;
        if (90.0f < ring.masterPhase) {
            ring.masterPhase -= 90.0f;
        }

        ring.phaseSin = ring.masterPhase;
        while (30.0f < ring.phaseSin) {
            ring.phaseSin -= 30.0f;
        }
        ring.phaseSin /= 30.0f;
        ring.phaseSin = sinf(DEG_TO_RAD(360.0f) * ring.phaseSin);

        float stag[3] = { 0.0f, 15.0f, 30.0f };

        for (int i = 0; i < 3; ++i) {
            ring.phases[i] = ring.masterPhase + stag[i];
            while (45.0f < ring.phases[i]) {
                ring.phases[i] -= 45.0f;
            }
            ring.phases[i] /= 45.0f;
            ring.phases[i] = 1.5f * (1.0f - ring.phases[i]);
        }
    }
}

/* Queues Effect_MagnetRing_Draw with the draw manager, sorted at the ring's
 * position one unit toward the camera. */
void Effect_MagnetRing_DrawCb(void *arg) {
    DrawEffect *self = (DrawEffect *)arg;
    Vec pos;
    Vec toCamera;

    Vec3_Subtract_DestFirst(&toCamera, &g_drawEffectCamera.eye, &self->pos);
    Vec3_Scale(1.0f / Vec3_Magnitude(&toCamera), &toCamera, &toCamera);
    Vec3_Add_DestFirst(&pos, &self->pos, &toCamera);
    teSingleton<clDrawManager>::GetInstance()->AddSorted_DepthRange(Effect_MagnetRing_Draw, self, pos.x, pos.y, pos.z, 0.0f);
}

/* Effect_MagnetRing_Draw (0x800B3C8C size:0x1AC): draws the ring model's three
 * arms, two mirrored pieces each, scaled by their phases, on the ring's
 * matrix. Its callee-saved GPRs follow the declaration order (fx, i, slot ->
 * r30, r29, r28), and m must be declared before xf for the stack layout. */
void Effect_MagnetRing_Draw(void *arg) {
    DrawEffect *self = (DrawEffect *)arg;

    DrawEffect *actor = self->ring.slotB;
    MagnetRingWork *fx = &self->ring;
    if (actor != 0) {
        int i;
        cLNormal3DWrap_Slot *slot = actor->slot.slot;
        slot->SetColor(1.0f, 1.0f, 1.0f, self->slot.alpha);
        for (i = 0; i < 3; i++) {
            float m[4][4];
            float rowMajor[3][4];
            float scale = 0.4f * fx->phases[i];
            Matrix4_Identity(m);
            Matrix4_PreMultiplyTranslation(-3.0f, 0.0f, 0.0f, m, m);
            Mtx44_Scale_Uniform(scale, m, m);
            Matrix4_PreMultiplyTranslation(1.2f, 5.5f, -0.5f, m, m);
            Matrix4_Multiply(m, m, fx->mtx);
            Mtx_TransposeFromMtx44(rowMajor, m);
            slot->SetMatrixSource(rowMajor);
            slot->Render();

            Matrix4_Identity(m);
            Matrix4_PreMultiplyTranslation(-3.0f, 0.0f, 0.0f, m, m);
            Matrix4_PreMultiplyRotZ(DEG_TO_RAD(180.0f), m, m);
            Mtx44_Scale_Uniform(scale, m, m);
            Matrix4_PreMultiplyTranslation(-1.2f, 5.5f, -0.5f, m, m);
            Matrix4_Multiply(m, m, fx->mtx);
            Mtx_TransposeFromMtx44(rowMajor, m);
            slot->SetMatrixSource(rowMajor);
            slot->Render();
        }
    }
}

/* Picks the name sprite and the voice-line sprite of a kart's driver and
 * preloads them: ids[0] the name, ids[1] the line. Shared by the carrots of
 * Item_OjamaScreen_Update and the ojama frame's board, so its table is emitted
 * once. */
static void NameSprites_Select(int *ids, KartDriver *driver) {
    ids[0] = -1;
    ids[1] = -1;
    int lines[4] = {
        RES_NAMCAM_PHOTO_0, RES_NAMCAM_PHOTO_0 + 1, RES_NAMCAM_PHOTO_0 + 2, RES_NAMCAM_PHOTO_0 + 3
    };
    int slot = driver->slot;
    if (g_gameMode == GAMEMODE_GP) {
        if (CameraAvailable_Get() && CameraOff_Get() != 1 && g_playerData.camera && g_namCamPhotoTaken &&
            slot != RACESLOT_CPU_KART) {
            ids[0] = FaceEffect_GetNameRes(slot, driver->chara, 0);
            ids[1] = lines[slot];
        }
    } else if (g_gameMode == GAMEMODE_VS && slot != RACESLOT_CPU_KART &&
               PcbSlot_GetByIndex(slot)->hdr.bytes.status.confirmed) {
        ids[0] = FaceEffect_GetNameRes(slot, driver->chara, 1);
        ids[1] = lines[slot];
    }
    if (ids[0] == -1 && ids[1] == -1) {
        ids[0] = FaceEffect_GetNameRes(6, driver->chara, 0);
        ids[1] = -1;
    }
    if (ids[0] != -1) {
        PreloadResource(ids[0]);
    }
    if (ids[1] != -1) {
        PreloadResource(ids[1]);
    }
}

/* The board that ITEM_OJAMA_FRAME carries (Item_Tick_OjamaFrame spawns it and
 * sets work.driver to the thrower). On its first tick it picks and preloads
 * the thrower's two sprites (NameSprites_Select) and installs the draw
 * callback; once finished it releases them and frees itself. */
void Effect_OjamaFrameBoard_Update(DrawEffect *self) {
    if (!self->state) {
        NameSprites_Select(&self->work.handle[0], self->work.driver);
        self->slot.draw = Effect_OjamaFrameBoard_DrawCb;
        self->slot.drawArg = self;
        self->state++;
    }

    if (self->finished) {
        if (self->work.handle[0] != -1) {
            ReleaseResource(self->work.handle[0]);
        }
        if (self->work.handle[1] != -1) {
            ReleaseResource(self->work.handle[1]);
        }
        self->Free();
    }
}

void Effect_OjamaFrameBoard_DrawCb(void *arg) {
    DrawEffect *self = (DrawEffect *)arg;
    Vec at;
    Vec dir;

    Vec3_Subtract_DestFirst(&dir, &g_drawEffectCamera.eye, &self->pos);
    Vec3_Scale(1.0f / Vec3_Magnitude(&dir), &dir, &dir);
    Vec3_Add_DestFirst(&at, &self->pos, &dir);
    teSingleton<clDrawManager>::GetInstance()->AddSorted_DepthRange(Effect_OjamaFrameBoard_Draw,
                                                                    self, at.x, at.y, at.z, 0.0f);
}

/* Draws the ojama frame's board. It sets up a one-texture, vertex-colour GX
 * pass, then draws the back panel (work.handle[1], the line sprite) and the
 * front picture (work.handle[0], the name sprite) as quads through the
 * effect's transposed world matrix. Front sprites outside Ribbon_GetKind's
 * kind 0 are rebuilt from the texture's own size, centred on the panel.
 *
 * The stretched-ribbon loop shares its half-scale value with the width
 * calculation. */
void Effect_OjamaFrameBoard_Draw(void *arg) {
    DrawEffect *self = (DrawEffect *)arg;
    if (SpriteFx_SetupGX()) {
        float m[4][4];
        unsigned int color = 0xFFFFFF00 | (unsigned int)(255.0f * self->slot.alpha);
        Mtx_TransposeToMtx44(m, self->slot.mtx);
        Vec pts[8] = {
            {-1.61452f, 1.54501f, 0.28736f},
            {1.58029f, 1.54501f, 0.28736f},
            {1.58029f, 5.03625f, 0.28736f},
            {-1.61452f, 5.03625f, 0.28736f},
            {-1.61452f, 1.54501f, 0.087359995f},
            {1.58029f, 1.54501f, 0.087359995f},
            {1.58029f, 5.03625f, 0.087359995f},
            {-1.61452f, 5.03625f, 0.087359995f}
        };
        int signs[8][2] = {{-1, -1}, {1, -1}, {1, 1}, {-1, 1}, {-1, -1}, {1, -1}, {1, 1}, {-1, 1}};
        Vec2 dims[2] = {{0.0f, 0.0f}, {0.0f, 0.0f}};
        dims[0].x = Math_FAbs(pts[0].x - pts[1].x);
        dims[0].y = Math_FAbs(pts[1].y - pts[2].y);
        dims[1].x = Math_FAbs(pts[4].x - pts[5].x);
        dims[1].y = Math_FAbs(pts[5].y - pts[6].y);
        Vec2 centre[2] = {{0.0f, 0.0f}, {0.0f, 0.0f}};
        centre[0].x = (pts[0].x + pts[1].x) / 2.0f;
        centre[0].y = (pts[1].y + pts[2].y) / 2.0f;
        centre[1].x = (pts[4].x + pts[5].x) / 2.0f;
        centre[1].y = (pts[5].y + pts[6].y) / 2.0f;
        float uv0[2][2];
        int uvIdx[4][2] = {{0, 1}, {1, 1}, {1, 0}, {0, 0}};
        Vec corner;
        if (self->work.handle[1] != -1) {
            if (!Resource_LoadTexUV(self->work.handle[1], uv0[0])) {
                return;
            }
            GXBegin(GX_QUADS, GX_VTXFMT0, 4);
            for (int i = 0; i < 4; i++) {
                Mtx44_TransformVec3(&corner, m, pts[i + 4]);
                GXPosition3f32(corner.x, corner.y, corner.z);
                GXColor1u32(color);
                GXTexCoord2f32(uv0[uvIdx[i][0]][0], uv0[uvIdx[i][1]][1]);
            }
        }

        if (self->work.handle[0] != -1) {
            Vec out[4];
            int id = self->work.handle[0];
            int kind = Ribbon_GetKind(id);

            if (kind == RIBBON_FACE) {
                for (int i = 0; i < 4; i++) {
                    Mtx44_TransformVec3(&out[i], m, pts[i]);
                }
            } else {
                Vec corner;
                float sx;
                float sy;
                float height;
                float centreY;
                float scale = 1.0f / (1.4f * g_faceIconScaleX);
                float off = 0.0f;

                if (kind == RIBBON_CAP) {
                    off = 10.0f;
                }
                ResourceTable_GetSizeXY(id, &sx, &sy);
                height = dims[0].y;
                centreY = centre[0].y;
                for (int i = 0; i < 4; i++) {
                    corner = pts[i];
                    corner.x = scale * (dims[0].x / 2.0f / 64.0f * (sx / 2.0f));
                    if (signs[i][0] == 1) {
                        corner.x = centre[0].x + corner.x;
                    } else {
                        corner.x = centre[0].x - corner.x;
                    }
                    if (signs[i][1] == 1) {
                        corner.y = scale * (height / 2.0f / 64.0f * (sy / 2.0f + off));
                    } else {
                        corner.y = scale * (height / 2.0f / 64.0f * (sy / 2.0f - off));
                    }
                    if (signs[i][1] == 1) {
                        corner.y = centreY + corner.y;
                    } else {
                        corner.y = centreY - corner.y;
                    }
                    Mtx44_TransformVec3(&out[i], m, corner);
                }
            }

            float uv1[2][2];
            if (!Resource_LoadTexUV(self->work.handle[0], uv1[0])) {
                return;
            }
            GXBegin(GX_QUADS, GX_VTXFMT0, 4);
            for (int i = 0; i < 4; i++) {
                GXPosition3f32(out[i].x, out[i].y, out[i].z);
                GXColor1u32(color);
                GXTexCoord2f32(uv1[uvIdx[i][0]][0], uv1[uvIdx[i][1]][1]);
            }
        }
        HSD_StateInvalidate(HSD_STATE_ALL);
    }
}

/* Item_OjamaScreen_Update's karts: the thrower and the kart it hit. */
void Item_OjamaScreen_BindKarts(ItemObject *self, KartDriver *thrower, KartDriver *victim) {
    Carrots *carrots = (Carrots *)self->work;
    carrots->thrower = thrower;
    carrots->victim = victim;
}

static inline void TurnUpTo30(float &yaw) {
    yaw = Angle_Wrap(DEG_TO_RAD(Rand_RangeFloatMax(30.0f)) + yaw);
}

static inline void TurnBackUpTo30(float &yaw) {
    yaw = Angle_Wrap(yaw - DEG_TO_RAD(Rand_RangeFloatMax(30.0f)));
}

/* After a bounce off an edge: some degrees nearer to the diagonal, so that
 * the text does not run along the edge. */
static inline void Veer(float &yaw) {
    float angle = yaw;
    if (angle < -DEG_TO_RAD(90.0f)) {
        if (angle < -DEG_TO_RAD(135.0f)) {
            TurnUpTo30(yaw);
        } else {
            TurnBackUpTo30(yaw);
        }
    } else if (angle < 0.0f) {
        if (angle < -DEG_TO_RAD(45.0f)) {
            TurnUpTo30(yaw);
        } else {
            TurnBackUpTo30(yaw);
        }
    } else if (angle < DEG_TO_RAD(90.0f)) {
        if (angle < DEG_TO_RAD(45.0f)) {
            TurnUpTo30(yaw);
        } else {
            TurnBackUpTo30(yaw);
        }
    } else if (angle < DEG_TO_RAD(135.0f)) {
        TurnUpTo30(yaw);
    } else {
        TurnBackUpTo30(yaw);
    }
}

static inline void FreeName(int name) {
    if (name != -1) {
        ReleaseResource(name);
    }
}

/* What ITEM_OJAMA_FRAME puts on the screen of the kart it hits
 * (Item_OjamaFrame spawns it; ITEMMODEL_IT_W_01_OJAMA). Three carrots wander
 * around the screen, bouncing off its edges, while the horn SE loops; once
 * the timer runs out they leave the screen and the effect frees itself. Picks
 * the character voice lines on its first frame. */
void Item_OjamaScreen_Update(ItemObject *self) {
    Carrots *carrots = (Carrots *)self->work;

    switch (self->state) {
    case ITEM_STATE_SPAWN: {
        self->sprite.Init(ITEMMODEL_IT_W_01_OJAMA);
        self->sprite.flags = SPRITE_ALWAYS_VISIBLE;
        self->draw = Item_OjamaScreen_AddDraw;
        self->drawArg = self;
        NameSprites_Select(carrots->names, carrots->thrower);
        carrots->timer = 600;
        carrots->skipDelay = 3;
        carrots->holdDelay = 3;
        for (int i = 0; i < 3; i++) {
            float yaw[3] = { 0.0f, DEG_TO_RAD(120.0f), DEG_TO_RAD(240.0f) };
            carrots->pos[i].x = 320.0f;
            carrots->pos[i].y = 240.0f;
            carrots->yaw[i] = yaw[i];
            carrots->gone[i] = 0;
        }
        carrots->se = -1;
        self->state++;
    }
    case ITEM_STATE_ACTIVE:
        break;
    }

    if (carrots->se < 0) {
        carrots->se = SoundMgr_FindFreeSEChannel(SE_OJAMA_SCREEN);
        if (carrots->se >= 0) {
            SoundMgr_PlaySE_Positional(SE_OJAMA_SCREEN, g_drawEffectCamera.eye, carrots->se);
        }
    } else {
        SoundMgr_SetPos_WithChannel(SE_OJAMA_SCREEN, g_drawEffectCamera.eye, carrots->se);
    }

    for (int i = 0; i < 3; i++) {
        if (carrots->gone[i]) {
            continue;
        }
        carrots->pos[i].x += 10.0f * sinf(carrots->yaw[i]);
        carrots->pos[i].y += 10.0f * cosf(carrots->yaw[i]);
        if (carrots->timer != 0) {
            int hit = 0;
            if (carrots->pos[i].x < 50.0f || 590.0f < carrots->pos[i].x) {
                if (carrots->pos[i].x < 50.0f) {
                    carrots->pos[i].x = 50.0f;
                } else {
                    carrots->pos[i].x = 590.0f;
                }
                carrots->yaw[i] = Angle_Wrap(carrots->yaw[i]);
                carrots->yaw[i] *= -1.0f;
                carrots->yaw[i] = Angle_Wrap(carrots->yaw[i]);
                hit = 1;
            }
            if (carrots->pos[i].y < 140.0f || 520.0f < carrots->pos[i].y) {
                if (carrots->pos[i].y < 140.0f) {
                    carrots->pos[i].y = 140.0f;
                } else {
                    carrots->pos[i].y = 520.0f;
                }
                Angle_TurnBy(carrots->yaw[i], 90.0f);
                carrots->yaw[i] *= -1.0f;
                Angle_TurnBackBy(carrots->yaw[i], 90.0f);
                hit = 1;
            }
            if (hit) {
                Veer(carrots->yaw[i]);
            }
        } else {
            if (carrots->pos[i].x < -640.0f) {
                carrots->gone[i] = 1;
            }
            if (carrots->pos[i].y < -480.0f) {
                carrots->gone[i] = 1;
            }
            if (1280.0f < carrots->pos[i].x) {
                carrots->gone[i] = 1;
            }
            if (960.0f < carrots->pos[i].y) {
                carrots->gone[i] = 1;
            }
        }
    }

    if (carrots->skipDelay == 0 && carrots->victim->itemBus->HasFlag(ITEMFX_ITEM_STRUCK)) {
        carrots->timer = 0;
    }
    if (carrots->holdDelay == 0 && !carrots->victim->itemBus->HasFlag(ITEMFX_OJAMA_FRAME)) {
        carrots->timer = 0;
    }

    if (carrots->gone[0] && carrots->gone[1] && carrots->gone[2]) {
        SoundMgr_EndSE(SE_OJAMA_SCREEN, carrots->se);
        FreeName(carrots->names[0]);
        FreeName(carrots->names[1]);
        self->FreeToPool();
        return;
    }

    if (carrots->timer != 0) {
        carrots->timer--;
    }
    if (carrots->skipDelay != 0) {
        carrots->skipDelay--;
    }
    if (carrots->holdDelay != 0) {
        carrots->holdDelay--;
    }
    if (carrots->counter != 0) {
        carrots->counter--;
    }
}

/* Queue Item_OjamaScreen_Render in the sorted draw list at the
 * camera-transformed anchor (same shape as PompInkDrip_AddDraw). */
void Item_OjamaScreen_AddDraw(void *arg) {
    Vec place = { 0.0f, 0.0f, 1.0f };
    Mtx44_TransformVec3(&place, g_drawEffectCamera.world, place);
    teSingleton<clDrawManager>::GetInstance()->AddSorted_NoDepthBias(
        Item_OjamaScreen_Render, arg, place.x, place.y, place.z, 0.0f);
}

/* Draws Item_OjamaScreen_Update's three carrots. The models are placed at
 * their screen points projected through the course camera and rendered, then
 * the thrower's two sprites (names[]) are drawn as quads through each
 * carrot's matrix. Its tables are initialized locals, whose templates the
 * compiler reads from the first static object of .rodata. */
void Item_OjamaScreen_Render(void *arg) {
    ItemObject *self = (ItemObject *)arg;
    int i;
    Carrots *carrots = (Carrots *)self->work;
    float rowMajor[3][3][4];
    float m[3][4][4];

    for (i = 0; i < 3; i++) {
        float depth[3] = { 0.0f, 0.01f, 0.02f };
        Vec pos;
        Vec3_Set(&pos, carrots->pos[i].x, carrots->pos[i].y, depth[i]);
        ScreenToWorld(&pos, pos);
        Carrot_Billboard(m[i]);
        Mtx44_Translate(m[i], m[i], pos);
        Mtx_TransposeFromMtx44(rowMajor[i], m[i]);
    }
    for (i = 0; i < 3; i++) {
        self->sprite.object->BindMatrixSource(rowMajor[i]);
        self->sprite.object->DriveAnimMatrix();
        self->sprite.object->RenderJObjTree(7);
    }

    if (SpriteFx_SetupGX()) {
        int corner;
        Vec out[2][3][4];
        Vec pts[8] = { { -1.61452f, 1.54501f, 0.18735999f }, { 1.58029f, 1.54501f, 0.18735999f },
                       { 1.58029f, 5.03625f, 0.18735999f },   { -1.61452f, 5.03625f, 0.18735999f },
                       { -1.61452f, 1.54501f, 0.087359995f }, { 1.58029f, 1.54501f, 0.087359995f },
                       { 1.58029f, 5.03625f, 0.087359995f }, { -1.61452f, 5.03625f, 0.087359995f } };
        int uvIdx[4][2] = { { 0, 1 }, { 1, 1 }, { 1, 0 }, { 0, 0 } };
        if (carrots->names[1] != -1) {
            if (!FaceEffect_IsEmblemId(carrots->names[0])) {
                for (corner = 0; corner < 4; corner++) {
                    pts[corner].y += 0.47f;
                }
            } else {
                for (corner = 0; corner < 4; corner++) {
                    Vec *point = &pts[corner];
                    point->x *= 1.4f;
                    point->y *= 1.4f;
                    point->y -= 1.32f;
                }
            }
        }
        for (int j = 0; j < 3; j++) {
            for (corner = 0; corner < 4; corner++) {
                Mtx44_TransformVec3(&out[0][j][corner], m[j], pts[corner]);
                Mtx44_TransformVec3(&out[1][j][corner], m[j], pts[corner + 4]);
            }
        }
        for (i = 1; i >= 0; i--) {
            if (carrots->names[i] != -1) {
                float uv[2][2];
                if (!Resource_LoadTexUV(carrots->names[i], uv[0])) {
                    return;
                }
                for (int j = 0; j < 3; j++) {
                    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
                    for (corner = 0; corner < 4; corner++) {
                        GXPosition3f32(out[i][j][corner].x, out[i][j][corner].y, out[i][j][corner].z);
                        GXColor1u32(-1);
                        GXTexCoord2f32(uv[uvIdx[corner][0]][0], uv[uvIdx[corner][1]][1]);
                    }
                }
            }
        }
        HSD_StateInvalidate(HSD_STATE_ALL);
    }
}

/* The rabbit ears a kart hit by the usa mimi wears on its driver's head
 * (it_w_02_rabbit_jump.dat with the carrot hidden), for 600 frames. They go
 * early once the kart loses ITEMFX_USA_MIMI, or when an item strikes it
 * (ITEMFX_ITEM_STRUCK, from the third frame on), which also clears
 * ITEMFX_USA_MIMI. While visible they follow the kart's KARTJOINT_HEAD,
 * scaled by 2 and offset per character (g_usaMimiEarsOffsets). */
void Item_UsaMimiEars_Update(ItemObject *self) {

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        self->sprite.Init(ITEMMODEL_IT_W_02_RABBIT_JUMP);
        self->sprite.SetAnim(1);
        self->sprite.HideJoint("item_carrot_1_joint");
        self->sprite.SetMatrixSourceEnabled(1);
        self->common.timers[0] = 600;
        self->common.timers[1] = 3;
        self->common.timers[2] = 60;
        self->state++;
    case ITEM_STATE_ACTIVE:
        break;
    }

    if (self->common.timers[1] == 0) {
        ItemEffectBus *bus = self->common.target->itemBus;
        if (bus->HasFlag(ITEMFX_ITEM_STRUCK)) {
            self->common.timers[0] = 0;
            bus->ClearMask(ITEMFX_USA_MIMI);
        }
    }
    if (self->common.timers[2] == 0 && !self->common.target->itemBus->HasFlag(ITEMFX_USA_MIMI)) {
        self->common.timers[0] = 0;
    }

    self->HideInFirstPerson(self->common.target);

    if (self->common.timers[0] == 0) {
        self->FreeToPool();
        return;
    }

    if (self->sprite.animated) {
        float joint[4][4];
        float m[4][4];
        self->common.target->GetJointMatrix44(KARTJOINT_HEAD, joint);
        Matrix4_Identity(m);
        Mtx44_Scale_Uniform(2.0f, m, m);
        Mtx44_Translate(m, m, g_usaMimiEarsOffsets[self->common.target->GetCharaIndex()]);
        Matrix4_Multiply(m, m, joint);
        self->sprite.SetMatrix(m);
        self->PositionFromMatrix();
    }

    Timers_Tick(self->common.timers);
}

/* One-shot DrawEffect callback that spawns a pump squash
 * (Effect_PompSquash_Update) at the parent's translation plus 6 ink tips
 * (Effect_InkTip_Update) fanned around Z by the angle table, then frees
 * itself. */
void Effect_PompSplat_Spawn(DrawEffect *self) {
    float m[4][4];
    Vec pos;

    float angles[6] = { -90.0f, -54.0f, -18.0f, 18.0f, 54.0f, 90.0f };
    Mtx_TransposeToMtx44(m, self->slot.mtx);
    Mtx44_GetTranslation_ColMajor(&pos, m);
    Matrix4_PreMultiplyTranslation(-pos.x, -pos.y, -pos.z, m, m);

    DrawEffect *child = DrawEffect_SpawnDirect(Effect_PompSquash_Update);
    Vec3_Copy(&child->pos, &pos);
    child->work.driver = self->work.driver;

    for (int i = 0; i < 6; i++) {
        child = DrawEffect_SpawnDirect(Effect_InkTip_Update);
        Vec3_Copy(&child->pos, &pos);
        Vec3_Set(&child->vel, 0.0f, Rand_RangeFloat(0.4f, 0.6f), 0.0f);
        Vec2_RotateX(&child->vel, &child->vel, DEG_TO_RAD(45.0f));
        Vec2_RotateZ(&child->vel, &child->vel, DEG_TO_RAD(angles[i] + Rand_RangeFloat(-18.0f, 18.0f)));
        Vec2_RotateY(&child->vel, &child->vel, DEG_TO_RAD(-90.0f));
        Mtx44_TransformVec3(&child->vel, m, child->vel);
        child->work.driver = self->work.driver;
    }
    self->Free();
}

/* One ink drop of the kart burst (FXMODEL_TIP_INK). It spins, drifts by its
 * velocity, starts falling after a random delay and follows the kart's
 * movement for 20 frames. */
void Effect_InkTip_Update(DrawEffect *self) {
    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        self->slot.BindResourceEx(FXMODEL_TIP_INK);
        self->scale = 0.5f * Rand_RangeFloat(0.7f, 1.3f);
        self->rot.z = DEG_TO_RAD(Rand_RangeFloat(-180.0f, 180.0f));
        self->work.roll.step = DEG_TO_RAD(Rand_RangeFloat(-10.0f, 10.0f));
        self->work.timers[0] = 20;
        self->work.timers[1] = Rand_RangeInt(5, 15);
        if (self->work.driver != 0) {
            self->work.driver->GetRootPosition(&self->work.offset);
        }
        self->state++;
    case DRAWEFFECT_STATE_RUN:
        break;
    }

    if (self->work.timers[0] == 0) {
        self->Free();
        return;
    }
    if (self->work.timers[1] == 0) {
        self->vel.y += -0.1f;
    }
    Angle_Turn(self->rot.z, self->work.roll.step);
    self->Move();
    if (self->work.driver != 0) {
        Vec now;
        Vec delta;
        self->MoveWithKart(now, delta);
    }
    self->PlaceSlot();
    self->TickTimers();
}

/* The pump's squash puff (FXMODEL_POMP_SQUASH) on the hit kart: grows and
 * fades over seven frames, moving with the kart. */
void Effect_PompSquash_Update(DrawEffect *self) {
    Vec root;

    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        self->slot.BindResourceEx(FXMODEL_POMP_SQUASH);
        self->work.ramp.t = 0.0f;
        self->work.driver->GetRootPosition(&self->work.offset);
        Vec3_Subtract_DestFirst(&self->work.offset, &self->pos, &self->work.offset);
        self->state++;
        break;
    case DRAWEFFECT_STATE_RUN:
        break;
    }
    self->work.ramp.t += 1.0f / 7.0f;
    if (1.0f < self->work.ramp.t) {
        self->Free();
        return;
    }
    self->scale = 3.0f * self->work.ramp.t;
    self->slot.alpha = 1.0f - self->work.ramp.t;
    self->StandByKart(root);
    self->PlaceSlotUnturned();
}

/* Gives back the drip's animations and children once it has ended. */
static inline void EndInkDrip(DrawEffect *self) {
    if (self->finished || self->work.fade.level < 0.0f) {
        if (self->work.animations[0] != 0) {
            AnimStatePool_Free(self->work.animations[0]);
        }
        if (self->work.animations[1] != 0) {
            AnimStatePool_Free(self->work.animations[1]);
        }
        self->work.children[0]->Free();
        self->work.children[1]->Free();
        self->Free();
    } else {
        self->TickTimers();
    }
}

/* The drip ends with the first of its two animations. */
static inline void StepInkDrip(DrawEffect *self, AnimState *anim) {
    if (anim != 0 && self->work.animations[1] != 0) {
        bool doneA = anim->Step();
        bool doneB = self->work.animations[1]->Step();
        if (doneA || doneB) {
            self->finished = 1;
        }
    } else {
        self->finished = 1;
    }
}

/* The two sheets of ink that run down the driver's view. */
static inline void StartInkDrip(DrawEffect *self) {
    self->slot.flags = SPRITE_ALWAYS_VISIBLE;
    self->work.children[0] = DrawEffect_SpawnDirect(Effect_Noop_Update);
    self->work.children[1] = DrawEffect_SpawnDirect(Effect_Noop_Update);
    self->work.children[1]->slot.BindResource(FXMODEL_POMP_INK_TARE);
    self->work.children[0]->slot.visible = 0;
    self->work.children[1]->slot.visible = 0;
    self->work.animations[0] = AnimStatePool_Alloc(g_twinOverlayAnimA);
    self->work.animations[1] = AnimStatePool_Alloc(g_twinOverlayAnimB);
    self->slot.draw = PompInkDrip_AddDraw;
    self->slot.drawArg = self;
    self->work.inkDrip.ending = 0;
    self->work.fade.level = 1.0f;
    self->work.timers[0] = 3;
    self->work.timers[1] = 60;
    self->state++;
}

/* The ink over a kart's screen after a pump shot hit it (FXMODEL_POMP_INK_TARE
 * and the twin overlay animations); fades when the kart is struck or after
 * 60 frames once ITEMFX_PUMP_HIT ends. */
void Effect_PompInkDrip_Update(DrawEffect *self) {
    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        StartInkDrip(self);
    case DRAWEFFECT_STATE_RUN:
        break;
    }

    if (self->work.timers[0] == 0 && self->work.driver->itemBus->HasFlag(ITEMFX_ITEM_STRUCK)) {
        self->work.inkDrip.ending = 1;
    }
    if (self->work.timers[1] == 0 && !self->work.driver->itemBus->HasFlag(ITEMFX_PUMP_HIT)) {
        self->work.inkDrip.ending = 1;
    }
    if (self->work.inkDrip.ending) {
        self->work.fade.level -= 0.1f;
    }

    AnimState *anim = self->work.animations[0];
    StepInkDrip(self, anim);

    EndInkDrip(self);
}

void PompInkDrip_AddDraw(void *arg) {
    Vec place = { 0.0f, 0.0f, 1.0f };
    Mtx44_TransformVec3(&place, g_drawEffectCamera.world, place);
    teSingleton<clDrawManager>::GetInstance()->AddSorted_NoDepthBias(PompInkDrip_Render, arg, place.x, place.y,
                                                                     place.z, 0.0f);
}

static void Camera_GetBillboardAngles(float *pitch, float *yaw) {
    Vec eye, at;
    g_courseScene3D->GetEyePosition(&eye);
    g_courseScene3D->GetInterest(&at);
    *pitch = Vec3_PitchTo(&at, &eye);
    *yaw = Vec3_HorizontalYawTo(&at, &eye);
}

/* Draws the drip model twice, at two screen
 * points (the second turned round), facing the camera, sized and faded by
 * the overlay animation and the effect's level. */
void PompInkDrip_Render(void *arg) {
    DrawEffect *self = (DrawEffect *)arg;

    if (self->work.children[1] != 0 && self->work.animations[1] != 0) {
        Vec offsets[3] = {{300.0f, -40.0f, 0.0f}, {340.0f, -100.0f, 0.0f}, {0.0f, 0.0f, 0.0f}};
        /* Never read: another set of the two sprites' offsets and angles. */
        Vec oldOffsets[3] = {{90.0f, -22.0f, 0.0f}, {300.0f, -80.0f, 0.0f}, {642.0f, -40.0f, 0.0f}};
        float oldYaws[3] = {DEG_TO_RAD(100.0f), 0.0f, DEG_TO_RAD(200.0f)};
        float yaws[2] = {0.0f, DEG_TO_RAD(180.0f)};
        cLNormal3DWrap_Slot *wrap = self->work.children[1]->slot.slot;
        float sx = self->work.animations[1]->GetTotalScaleX();
        float sy = self->work.animations[1]->GetTotalScaleY();
        float alpha = self->work.animations[1]->GetTotalValue();
        sx *= 0.04f;
        sy *= 0.04f;
        alpha *= self->work.fade.level;
        wrap->SetColor(1.0f, 1.0f, 1.0f, alpha);
        for (int i = 0; i < 2; i++) {
            float m[4][4];
            float rowMajor[3][4];
            Vec pos;
            float pitch;
            float yaw;
            ScreenToWorld(&pos, offsets[i]);
            Camera_GetBillboardAngles(&pitch, &yaw);
            Matrix4_Identity(m);
            Matrix4_PreMultiplyRotY(yaws[i], m, m);
            Mtx44_Scale_PerAxis(m, m, sx, sy, 1.0f);
            Matrix4_PreMultiplyRotX(pitch, m, m);
            Matrix4_PreMultiplyRotY(yaw, m, m);
            Mtx44_Translate(m, m, pos);
            Mtx_TransposeFromMtx44(rowMajor, m);
            wrap->SetMatrixSource(rowMajor);
            wrap->Render();
        }
    }
}

/* A car of the banana train (ITEMMODEL_IT_K_03_TRIPLE_BANANA_MODEL_96) thrown
 * off when the train hits a kart (Item_Tick_BananaTrain), launched in a
 * random direction from the kart. It follows the kart's movement, spins,
 * sinks slowly and fades out after 10 frames. */
void Item_BananaTrainScatter_Update(ItemObject *self) {
    ItemWorkCommon *work = &self->common;
    switch (self->state) {
    case ITEM_STATE_SPAWN:
        self->sprite.Init(ITEMMODEL_IT_K_03_TRIPLE_BANANA_MODEL_96);
        Vec3_Set(&self->velocity, 0.0f, 0.0f, Rand_RangeFloat(1.5f, 2.0f));
        Vec2_RotateX(&self->velocity, &self->velocity, DEG_TO_RAD(Rand_RangeFloat(-90.0f, -45.0f)));
        Vec2_RotateY(&self->velocity, &self->velocity, DEG_TO_RAD(Rand_RangeFloat(-180.0f, 180.0f)));
        if (work->target != 0) {
            work->target->GetRootPosition(&work->anchor);
        }
        (work->timers[0]) = 10;
        self->state++;
    case ITEM_STATE_ACTIVE:
        break;
    }

    if ((work->timers[0]) == 0) {
        if (self->FadeStep(0.1f)) {
            self->FreeToPool();
            return;
        }
    }
    self->rotation.x = Angle_Wrap((DEG_TO_RAD(-10.0f)) + self->rotation.x);
    self->velocity.y += -0.1f;
    if (work->target != 0) {
        Vec kartPos;
        Vec delta;
        work->target->GetRootPosition(&kartPos);
        Vec3_Subtract_DestFirst(&delta, &kartPos, &work->anchor);
        Vec3_Add_DestFirst(&self->position, &self->position, &delta);
        Vec3_Copy(&work->anchor, &kartPos);
    }
    self->Move();
    self->sprite.SetTransform(self->position, self->rotation, self->scale);
    Timers_Tick(work->timers);
}

/* A car of the banana train that stays with the kart the train hit
 * (Item_Tick_BananaTrain): it circles that kart around the offset it had when
 * it was hit, and is freed when the orbit ends. */
void Item_BananaTrainOrbit_Update(ItemObject *self) {
    ItemWorkCommon *work = &self->common;

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        self->sprite.Init(ITEMMODEL_IT_K_03_TRIPLE_BANANA_MODEL_96);
        Vec3_Subtract_DestFirst(&work->anchor, &self->position, &self->hitBy->position);
        self->state++;
        break;
    case ITEM_STATE_ACTIVE:
        break;
    }
    if (self->OrbitAnchorKart(&work->anchor, work->timers[0], DEG_TO_RAD(15.0f), DEG_TO_RAD(15.0f))) {
        self->FreeToPool();
        return;
    }
    self->Move();
    self->sprite.SetTransform(self->position, self->rotation, self->scale);
    Timers_Tick(work->timers);
}

const char *g_charaPopJointNames[15] = {
    "chara_pop_01_joint",
    "chara_pop_02_joint",
    "chara_pop_03_joint",
    "chara_pop_04_joint",
    "chara_pop_05_joint",
    "chara_pop_06_joint",
    "chara_pop_07_joint",
    "chara_pop_08_joint",
    "chara_pop_09_joint",
    "chara_pop_10_joint",
    "chara_pop_11_joint",
    "chara_pop_12_joint",
    "chara_null1_joint",
    "chara_pop_00_joint",
    0
};

/* One of the twelve parts of the character "pop" model (ITEMMODEL_AT_DEMO_CUT10, joints
 * g_charaPopJointNames) flying off: the other joints are hidden, the part
 * keeps its offset from the model origin and is flung outward with a spin for
 * 55 frames. */
void Item_CharaPop_Part_Update(ItemObject *self) {
    ItemWorkCommon *work = &self->common;
    switch (self->state) {
    case ITEM_STATE_SPAWN: {
        self->sprite.Init(ITEMMODEL_AT_DEMO_CUT10);
        self->scale = 1.0f;
        self->sprite.SetTransform(self->position, self->rotation, self->scale);
        self->sprite.TickAnim();
        self->sprite.SetMatrixSourceEnabled(1);
        for (int i = 0; i < 14; i++) {
            if (self->variant != i) {
                self->sprite.HideJoint(g_charaPopJointNames[i]);
            }
        }
        JointByName_GetWorldPosition(&self->position, &self->sprite, g_charaPopJointNames[self->variant]);
        self->velocity.x = 0.1f * self->position.x;
        self->velocity.y = 0.05f * self->position.y;
        self->velocity.z = 0.1f;
        KeepAtLeast(self->velocity.y, 0.0f);
        work->vel.x = -0.01f * self->position.y;
        work->vel.y = 0.02f * self->position.x;
        work->vel.z = 0.0f;
        Vec3_Scale(-1.0f, &work->anchor, &self->position);
        (work->timers[0]) = 55;
        self->state++;
    }
    case ITEM_STATE_ACTIVE:
        break;
    }

    if ((work->timers[0]) == 0) {
        self->FreeToPool();
        return;
    }
    self->velocity.y += -0.1f;
    self->Move();
    Angle_Turn(self->rotation.x, work->vel.x);
    Angle_Turn(self->rotation.y, work->vel.y);
    Angle_Turn(self->rotation.z, work->vel.z);
    float m[4][4];
    Matrix4_Identity(m);
    Mtx44_Translate(m, m, work->anchor);
    Matrix4_PreMultiplyRotX(self->rotation.x, m, m);
    Matrix4_PreMultiplyRotY(self->rotation.y, m, m);
    Mtx44_Translate(m, m, self->position);
    self->sprite.SetMatrix(m);
    Timers_Tick(work->timers);
}

/* DRAWFX_CHARA_POP: breaks the pop model into its twelve parts. */
void Effect_CharaPop_SpawnParts(DrawEffect *self) {
    for (int i = 0; i < 12; i++) {
        ItemObject *obj = ItemObject_AllocFromPool(Item_CharaPop_Part_Update);
        if (obj != 0) {
            obj->variant = i;
            Item_CharaPop_Part_Update(obj);
        }
    }
    self->Free();
}

static const int celebDelay[17] = {1, 2, 3, 5, 7, 9, 13, 16, 18, 10, 10, 10, 10, 18, 27, 36, 47};
static const int celebAnim[17] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1};
static const int celebDuration[17] = {15, 15, 15, 15, 15, 15, 22, 24, 24, 15, 30, 30, 30, 30, 30, 30, 30};
static const int celebX0[17] = {160, 187, 116, 134, 188, 169, 215, 102, 157, 147, 160, 171, 160, 189, 197, 148, 160};
static const int celebX1[17] = {160, 187, 116, 134, 188, 169, 241, 91, 157, 147, 352, -50, 19, -4, 338, 380, 19};
static const int celebY0[17] = {120, 150, 123, 149, 114, 154, 129, 142, 103, 128, 120, 150, 120, 129, 149, 158, 120};
static const int celebY1[17] = {120, 150, 123, 149, 114, 154, 116, 150, 103, 128, -2, 243, 206, 38, 33, 168, 206};

/* Effect_ToonSmoke_Update's third state: the delay is over. */
enum { TOONSMOKE_PUFF = 2 };

/* Places the puff and works out its speed from the table. */
static inline void StartToonSmoke(DrawEffect *self) {
    if (celebAnim[self->variant] == 0) {
        self->slot.BindResourceEx(FXMODEL_AT_EF_TOONSMOKE);
    } else {
        self->slot.BindResourceEx(FXMODEL_AT_EF_TOONSMOKE_S);
    }
}

/* One of the 17 toon smoke pops of Effect_ToonSmoke_SpawnAll
 * (DRAWFX_TOON_SMOKE): waits its delay, then grows, drifts from its start to
 * its end point and fades. Its per-pop tables are file statics, read from the
 * first static object of .rodata (the speed table) with addi+lwzx. The pop
 * number is the effect's variant and its countdown timers[0]. */
void Effect_ToonSmoke_Update(DrawEffect *self) {
    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        StartToonSmoke(self);
        self->work.timers[0] = celebDelay[self->variant] - 1;
        self->slot.alpha = 1.0f;
        self->scale = 0.2f;
        self->slot.visible = 0;
        self->pos.x += 0.1f * ((float)celebX0[self->variant] - 160.0f);
        self->pos.y += 0.1f * ((float)celebY0[self->variant] - 120.0f);
        self->pos.y += 10.0f;
        self->vel.x =
            0.1f * ((float)(celebX1[self->variant] - celebX0[self->variant]) / (float)celebDuration[self->variant]);
        self->vel.y =
            0.1f * ((float)(celebY1[self->variant] - celebY0[self->variant]) / (float)celebDuration[self->variant]);
        self->vel.z = 0.0f;
        ++self->state;
    case DRAWEFFECT_STATE_RUN:
        if (self->work.timers[0]) {
            --self->work.timers[0];
        }
        if (!self->work.timers[0]) {
            self->work.timers[0] = celebDuration[self->variant];
            ++self->state;
        }
        break;
    case TOONSMOKE_PUFF:
        self->slot.visible = 1;
        if ((int)(celebDuration[self->variant] - self->work.timers[0]) < 5) {
            Float_StepUp(&self->scale, 0.2f, 1.0f);
        } else {
            self->scale += (1.2f - 1.0f) / (float)(celebDuration[self->variant] - 5);
            if (self->FadeStep(1.0f / (float)(celebDuration[self->variant] - 5))) {
                self->slot.alpha = 0.0f;
            }
        }
        self->Move();
        self->slot.SetPositionFromVec(self->pos);
        self->slot.SetScaleUniform(0.3f * self->scale);
        if (self->work.timers[0]) {
            --self->work.timers[0];
        }
        if (!self->work.timers[0]) {
            self->Free();
        }
        break;
    }
}

void Effect_ToonSmoke_SpawnAll(DrawEffect *parent) {
    for (int i = 0; i < 17; ++i) {
        DrawEffect *child = DrawEffect_SpawnDirect(Effect_ToonSmoke_Update);
        if (child) {
            child->variant = i;
            Vec3_Copy(&child->pos, &parent->pos);
        }
    }
    parent->Free();
}

/* A clear black sheet over the whole screen, for a fade. */
static inline void FillScreenBlack(ResCtrl &sheet) {
    sheet.Clear();
    sheet.mode = RESCTRL_TEV_COLOR;
    sheet.Show(320.0f, 240.0f);
    sheet.SetSize(640.0f, 480.0f);
    sheet.SetColor(0);
}

/* Sprite resource ids of the fire movie, one per frame
 * (tpl2_c26_fire_mov_00.tpl .. _67.tpl, 320x240 each). */
const int g_fireMovieFrames[68] = {
    2774, 2775, 2776, 2777, 2778, 2779, 2780, 2781,
    2782, 2783, 2784, 2785, 2786, 2787, 2788, 2789,
    2790, 2791, 2792, 2793, 2794, 2795, 2796, 2797,
    2798, 2799, 2800, 2801, 2802, 2803, 2804, 2805,
    2806, 2807, 2808, 2809, 2810, 2811, 2812, 2813,
    2814, 2815, 2816, 2817, 2818, 2819, 2820, 2821,
    2822, 2823, 2824, 2825, 2826, 2827, 2828, 2829,
    2830, 2831, 2832, 2833, 2834, 2835, 2836, 2837,
    2838, 2839, 2840, 2841,
};

/* Effect_FireMovie_Update (0x800B08FC), DRAWFX_FIRE_MOVIE: plays the 68-frame
 * fire movie (g_fireMovieFrames) full screen from frame 82 on, preloading two
 * frames ahead and releasing the previous one, then fades in a full-screen
 * overlay after frame 110 and tears both sprites down after frame 190. */
void Effect_FireMovie_Update(DrawEffect *self)
{
    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP: {
        {
            ResCtrl movie;

            movie.Clear();
            movie.resId = g_fireMovieFrames[0];
            movie.Show(320.0f, 240.0f);
            movie.SetScale(2.0f);
            movie.blendMode = GX_BM_BLEND;
            movie.blendSrc = GX_BL_SRCALPHA;
            movie.blendDst = GX_BL_ONE;
            self->work.handle[0] = movie.CreateHandle(6);
            SpriteHandle_SetActiveFlag(self->work.handle[0], 0);
        }
        ResCtrl overlay;
        FillScreenBlack(overlay);
        self->work.handle[1] = overlay.CreateHandle(0);
        SpriteHandle_SetActiveFlag(self->work.handle[1], 0);

        self->work.fade.level = 0.0f;
        self->work.timers[0] = 0;
        self->state++;
    }
    case DRAWEFFECT_STATE_RUN: {
        self->work.timers[0]++;
        int frame = self->work.timers[0] - 82;
        int ahead = frame + 2;
        int behind = frame - 1;
        if (frame >= 0 && frame < 68) {
            SpriteLayer_SetResource(self->work.handle[0], g_fireMovieFrames[frame]);
            SpriteHandle_Show(self->work.handle[0]);
        } else {
            SpriteHandle_SetActiveFlag(self->work.handle[0], 0);
        }
        if (ahead >= 0 && ahead < 68) {
            PreloadResource(g_fireMovieFrames[ahead]);
        }
        if (behind >= 0 && behind < 68) {
            ReleaseResource(g_fireMovieFrames[behind]);
        }
        if (self->work.timers[0] > 110) {
            Float_StepUp(&self->work.fade.level, 0.1f, 1.0f);
            SpriteHandle_SetCornerAlpha(self->work.handle[1],
                                        (int)(255.0f * self->work.fade.level));
            SpriteHandle_Show(self->work.handle[1]);
        }
        if (self->work.timers[0] > 190) {
            SpriteHandle_Destroy(self->work.handle[0]);
            SpriteHandle_Destroy(self->work.handle[1]);
            self->Free();
        }
        break;
    }
    }
}

/* Fades the whole screen to black over 22 frames, then frees the effect. */
static void FadeToBlack(DrawEffect *self) {
    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP: {
        ResCtrl sheet;
        FillScreenBlack(sheet);
        self->work.handle[0] = sheet.CreateHandle(0);
        self->work.fade.level = 0.0f;
        self->work.timers[0] = 22;
        ++self->state;
        break;
    }
    case DRAWEFFECT_STATE_RUN: break;
    }
    if (self->work.timers[0])
        --self->work.timers[0];
    if (self->work.timers[0] == 0) {
        SpriteHandle_Destroy(self->work.handle[0]);
        self->Free();
    } else {
        Float_StepUp(&self->work.fade.level, 0.05f, 1.0f);
        SpriteHandle_SetCornerAlpha(self->work.handle[0], (int)(255.0f * self->work.fade.level));
        SpriteHandle_RecomputeCull(self->work.handle[0]);
    }
}

/* DRAWFX_FADE_TO_BLACK_A and _B: two identical fades. */
void Effect_FadeToBlackA_Update(DrawEffect *self) {
    FadeToBlack(self);
}

void Effect_FadeToBlackB_Update(DrawEffect *self) {
    FadeToBlack(self);
}
