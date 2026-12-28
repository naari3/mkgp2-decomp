#include <dolphin/gx/GXEnum.h>
#include "game/ItemMotionInline.h"
#include "game/ItemSpriteInline.h"
#include "game/AnimState.h"
#include "game/types/HSD_JObj.h"
#include "game/ItemObjectManager.h"
#include "game/clNormal3D.h"

#include "game/types/ResCtrl.h"
#include "game/GameIds.h"
#include "game/types/size_t.h"
#include "game/types/DebrisResponder.h"

#include "game/DrawEffectAccess.h"
#include "game/types/DrawEffect.h"
#include "game/DrawEffectSlotInline.h"
#include "game/types/Vec.h"
#include "game/types/ItemObject.h"
#include "game/ItemTimer.h"
#include "game/types/ItemWorkCommon.h"
#include "game/ItemEffectBusPrivate.h"
#include "game/types/AnimState.h"
#include "game/types/KartDriver.h"
#include "game/types/TwinYaws.h"
#include "game/types/CameraView.h"
#include "game/types/PlayerData.h"
#include "game/types/PcbLinkSlot.h"
#include "game/types/Vec2.h"
#include "game/types/Int4.h"
#include "game/DrawEffectSpriteFx.h"
#include "game/MathLib.h"
#include "game/SpriteHandle.h"
#include <dolphin/gx.h>
#undef Mtx44_Translate /* PompInkDrip_Render passes an address */
#include "game/types/VfxSlot.h"
/* .rodata 0x80328EB8..0x80329908 starts with the shared speed table; the
 * file's static tables are addressed from it. */
#include "game/speed_curves.h"

#include "game/types/AnimEntry.h"
#include "game/Item.h"
#include "game/BootDispatcher.h"
#include "game/types/SpriteSlot.h"
#include "game/JointByName.h"
#include "game/clGame.h"
#include "game/Scene3D.h"
#include "game/cLNormal3DWrap.h"
#include "game/types/mtx_fns.h"
#include "game/clDrawManager.h"
#include "game/DrawEffectPool.h"
#include "game/types/teSingleton.h"
#include "sysdolphin/baselib/cobj.h"
#include "sysdolphin/baselib/state.h"
#include "game/FaceEffect.h"
#include "game/SoundMgr_SE.h"
#include "game/types/math_fns.h"
#include "game/ResourceTable.h"
#include "sysdolphin/baselib/displayfunc.h"
#include "game/types/operator_new.h"
#include "game/clItemBox.h"

/* .data: the carrot offsets per character, the two AnimState descriptions
 * of PompInkDrip and the chara pop joint names. */
Vec g_carrotEffectOffsets[CHARA_COUNT] = {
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
    { ANIMTRACK_KEYS, { 0, 0, 0 }, &g_twinOverlayAnimA_track0 },
    { ANIMTRACK_SCALE_X, { 0, 0, 0 }, &g_twinOverlayAnimA_track8 },
    { ANIMTRACK_SCALE_Y, { 0, 0, 0 }, &g_twinOverlayAnimA_track9 },
    { ANIMTRACK_VALUE, { 0, 0, 0 }, &g_twinOverlayAnimA_track11 },
    { ANIMTRACK_END, { 0, 0, 0 }, 0 }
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
    { ANIMTRACK_KEYS, { 0, 0, 0 }, &g_twinOverlayAnimB_track0 },
    { ANIMTRACK_SCALE_X, { 0, 0, 0 }, &g_twinOverlayAnimB_track8 },
    { ANIMTRACK_SCALE_Y, { 0, 0, 0 }, &g_twinOverlayAnimB_track9 },
    { ANIMTRACK_KEYS, { 0, 0, 0 }, &g_twinOverlayAnimB_track0b },
    { ANIMTRACK_VALUE, { 0, 0, 0 }, &g_twinOverlayAnimB_track11 },
    { ANIMTRACK_END, { 0, 0, 0 }, 0 }
};

const unsigned char g_particleBurstColors[20] = { 0xFF, 0xFF, 0xFF, 0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00, 0xFF, 0xFF, 0xFF, 0x00, 0xFF, 0x00, 0xFF, 0x00, 0x00 };

void ToonSmoke_Update(DrawEffect *e);
/* ToonSmoke_Update. Its per-pop tables are file statics, read from the
 * first static object of .rodata (the speed table) with addi+lwzx. The pop
 * number is the effect's variant and its countdown timers[0].
 */
void CharaPop_Part_Update(ItemObject *self);
/*
 * PompInkDrip @ 0x800B1670..0x800B1C88.
 *
 * Two-sprite overlay effect: Update spawns two DrawEffect children and two
 * AnimState instances, registers AddDraw as the draw callback; AddDraw
 * queues Render in the sorted draw list; Render draws the child sprite
 * twice, billboarded towards the camera at two fixed screen offsets.
 */
struct TwinOffsets {
    Vec v[3];
};
class clDrawManager;
/* state.h leaves it out: the GX enum header does not go with every unit that
 * includes state.h (clCSSceneTest.cpp). */
extern "C" void HSD_StateSetCullMode(GXCullMode mode);
/* GX state for the carrot and ribbon trails: camera view matrix, alpha
 * blend, one texture; position (f32), color (rgba8) and texcoord (f32)
 * sent direct. 0 when there is no current camera. */
static inline unsigned char SpriteFx_SetupGX() {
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
static inline void ScreenToWorld(Vec *out, Vec screen) {
    Vec v;
    v.x = 0.0021f * (screen.x - 320.0f);
    v.y = (-0.0021f) * (screen.y - 240.0f);
    v.z = screen.z - 1.0f;
    PSMTXMultVec(g_courseScene3D->GetProjMatrix_Cached(), &v, &v);
    Vec3_Copy(out, &v);
}
static inline void Carrot_Billboard(float m[4][4]) {
    Vec eye, at;
    float yaw;
    float pitch;
    g_courseScene3D->GetEyePosition(&eye);
    g_courseScene3D->GetInterest(&at);
    pitch = Vec3_PitchTo(&at, &eye);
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
struct RibbonPts { Vec p[8]; };
struct RibbonSigns { int s[8][2]; };
struct RibbonF4 { float v[4]; };
struct RibbonUvIdx { int i[4][2]; };
extern "C" unsigned int __cvt_fp2unsigned(float f); /* compiler runtime helper, no header */
static inline int Ribbon_GetKind(int id) {
    switch (id) {
    case 0xC49:
    case 0xC4A:
    case 0xC4B:
    case 0xC4C:
    case 0xC51:
    case 0xC52:
    case 0xC53:
    case 0xC54:
    case 0xC59:
    case 0xC5A:
    case 0xC5B:
    case 0xC5C:
    case 0xC5E:
    case 0xC61:
    case 0xC62:
        return 0;
    case 0xC32:
    case 0xC33:
    case 0xC34:
    case 0xC35:
    case 0xC36:
    case 0xC37:
    case 0xC38:
    case 0xC39:
    case 0xC3A:
    case 0xC3B:
    case 0xC3C:
    case 0xC3D:
    case 0xC3E:
        return 1;
    default:
        return 2;
    }
}
struct RibbonTexIds { int id[4]; };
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
void ParticleBurst_Draw(DrawEffect *self);
/* Named apart from the sinf and cosf that dolphin/types.h declares through
 * cmath.h. */
static inline float BurstSin(float x) {
    return (float)sin(x);
}
static inline float BurstCos(float x) {
    return (float)cos(x);
}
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
struct DebrisResponder;
/* Narrow layout from target access and existing DrawForward ABI. */
void DebrisArray_DrawForward(DrawEffect *);


void PompInkDrip_Render(void *arg);

void PompInkDrip_AddDraw(VfxSlot *self);

void PompSquash_Update(DrawEffect *self);

void InkTip_Update(DrawEffect *self);

void OjamaScreen_Render(ItemObject *self);

void OjamaScreen_AddDraw(char *self);

void OjamaFrameBoardDraw(DrawEffect *self);

void OjamaFrameBoard_DrawCb(DrawEffect *self);


void ParticleBurst_DrawCb(DrawEffect *self);

void ParticleBurst_Update(DrawEffect *self);

void RisingTextSprite_Update(ItemObject *self);


void DebrisArray_DrawCb(DrawEffect *self);

/* DebrisArray_Update (the bikuri hako's shards): Item_BikuriHako spawns it
 * where the box breaks, at its position and velocity. A DebrisResponder owns
 * and moves the pieces; the effect is freed when they are done. */
extern "C" void DebrisArray_Update(DrawEffect *self)
{
    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        self->work.responder = new DebrisResponder(self->pos, self->vel);
        self->slot.draw = reinterpret_cast<void (*)(VfxSlot *)>(DebrisArray_DrawCb);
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

void DebrisArray_DrawCb(DrawEffect *self) {
    teSingleton<clDrawManager>::GetInstance()->AddSorted_DepthRange((void (*)(void *))DebrisArray_DrawForward, self, self->pos.x,
                                           self->pos.y, self->pos.z, 0.0f);
}

void DebrisArray_DrawForward(DrawEffect *self) {
    self->work.responder->Rebind();
}

/* SpawnRisingTextAndBurst: what the bikuri hako shows the kart it hits
 * (Item_BikuriHako, when that kart draws effects): the rising text sprite
 * at the box and the screen burst, then this one-shot effect frees itself. */
void SpawnRisingTextAndBurst(DrawEffect *effect) {
    Vec3_Copy(
        &(ItemObject_AllocFromPool((void (*)(ItemObject *))RisingTextSprite_Update))->position,
        &effect->pos);
    DrawEffect_SpawnDirect(ParticleBurst_Update);
    effect->Free();
}

/* RisingTextSprite_Update (0x800B4804): screen-space text sprite (model
 * 0x91, it_w_04_effect.dat) that rises from the screen centre while growing, then is freed once it
 * leaves the top of the 640x480 view. Speed and growth come from the
 * tunable globals in .sdata. Screen coords are unprojected through the
 * course scene's cached projection matrix. */
void RisingTextSprite_Update(ItemObject *self) {
    ItemWorkCommon *w = &self->common;
    switch (self->state) {
    case ITEM_STATE_SPAWN:
        self->sprite.InitLoop(0x91); /* it_w_04_effect.dat */
        self->sprite.flags = 1;
        self->sprite.SetAnimFrameAndApplyScale(3, 0.0f);
        Vec3_Set(&self->position, 320.0f, 240.0f, 0.0f);
        self->velocity.y = g_risingTextVelocityY;
        self->scale = 0.0f;
        (w->timers[0]) = g_risingTextDuration;
        self->state = ITEM_STATE_ACTIVE;
    case ITEM_STATE_ACTIVE:
        if ((w->timers[0]) != 0) {
            self->velocity.y += g_risingTextBoostAccel;
        } else {
            self->velocity.y += g_risingTextAccel;
        }
        self->position.y += self->velocity.y;
        if ((w->timers[0]) != 0) {
            self->scale += g_risingTextBoostGrowth;
        } else {
            self->scale += g_risingTextGrowth;
        }
        if (g_risingTextMaxScale < self->scale) {
            self->scale = g_risingTextMaxScale;
        }
        if (720.0f < self->position.y) {
            ItemObject_FreeToPool(self);
            return;
        }
        break;
    }

    {
        Vec pos;
        float sc;
        ScreenToWorld(&pos, self->position);
        sc = 0.02f * self->scale;
        self->sprite.SetTransform(pos, self->rotation, sc);
    }
    DrawEffect_TickTimers(w->timers);
}

void ParticleBurst_Update(DrawEffect *self) {
    float edge;
    float angle;
    int i;
    int allDead;
    float speed;
    BurstLayer late;

    allDead = 1;
    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        self->slot.active = 1;
        self->work.particles = new BurstParticle[36];
        for (i = 0; i < 36; i++) {
            late = i >= 36 / 2 ? BURST_FAR : BURST_NEAR;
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
            angle = 0.017453289f * (180.0f + Rand_RangeFloat(-90.0f, 90.0f));
            self->work.particles[i].vx = speed * BurstSin(angle);
            self->work.particles[i].vy = speed * BurstCos(angle);
            self->work.particles[i].rot = BuildOrientationFromYaw(0.017453289f * Rand_RangeFloatMax(360.0f));
            self->work.particles[i].vrot = Rand_RangeFloat(0.087266445f, 0.17453289f);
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
        self->slot.draw = (void (*)(VfxSlot *))ParticleBurst_DrawCb;
        self->slot.drawArg = self;
        self->state++;
    case DRAWEFFECT_STATE_RUN:
        edge = 50.0f;
        for (i = 0; i < 36; i++) {
            if (self->work.particles[i].dead == 0) {
                if (self->work.particles[i].delay != 0) {
                    self->work.particles[i].delay--;
                } else {
                    self->work.particles[i].vy += 0.1f;
                    self->work.particles[i].x += self->work.particles[i].vx;
                    self->work.particles[i].y += self->work.particles[i].vy;
                    self->work.particles[i].rot =
                        BuildOrientationFromYaw(self->work.particles[i].rot + self->work.particles[i].vrot);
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

void ParticleBurst_DrawCb(DrawEffect *self) {
    Vec p = { 0.0f, 0.0f, 1.0f };
    Mtx44_TransformVec3(&p, g_drawEffectCamera.world, p);
    teSingleton<clDrawManager>::GetInstance()->AddSorted_NoDepthBias((void (*)(void *))ParticleBurst_Draw,
                                                                     self, p.x, p.y, p.z, 0.0f);
}

void ParticleBurst_Draw(DrawEffect *self) {
    float m[4][4];
    float m34[3][4];
    BurstParticle *p;
    const unsigned char *c;
    float x;
    float y;
    float z;
    float n;
    float h;
    float zero;
    int r;
    int g;
    int b;
    int i;

    HSD_StateSetCullMode(GX_CULL_NONE);
    HSD_StateInitDirect(0, 0x40000002);
    GXSetZMode(1, GX_LEQUAL, 1);
    n = 0.02f;
    n = -n;
    for (i = 0; i < 36; i++) {
        p = &self->work.particles[i];
        if (p->dead == 0 && p->delay == 0) {
            x = 0.0021f * (p->x - 320.0f);
            y = (-0.0021f) * (p->y - 240.0f);
            z = p->z - 1.0f;
            c = ((const unsigned char(*)[3])g_particleBurstColors)[i % 6];
            r = c[0];
            g = c[1];
            b = c[2];
            Matrix4_Identity(m);
            Matrix4_PreMultiplyRotZ(self->work.particles[i].rot, m, m);
            Matrix4_PreMultiplyTranslation(x, y, z, m, m);
            Mtx_TransposeFromMtx44(m34, m);
            GXLoadPosMtxImm(m34, GX_PNMTX0);
            GXSetCurrentMtx(GX_PNMTX0);
            GXBegin(GX_QUADS, GX_VTXFMT0, 4);
            zero = 0.0f;
            h = 0.02f;
            GXPosition3f32(n, n, zero);
            GXColor4u8(r, g, b, 0xFF);
            GXPosition3f32(h, n, zero);
            GXColor4u8(r, g, b, 0xFF);
            GXPosition3f32(h, h, zero);
            GXColor4u8(r, g, b, 0xFF);
            GXPosition3f32(n, h, zero);
            GXColor4u8(r, g, b, 0xFF);
        }
    }
}

/* The rotating ring (ef_magnet_glow/_ring.dat) that follows the magnet item
 * (Item_Tick_Magnet.cpp), 0x800B3C8C..0x800B4164: a DrawEffect entry whose
 * work area is a MagnetRingWork (DrawEffect::ring). */
void MagnetRing_Draw(DrawEffect *self);
void MagnetRing_DrawCb(DrawEffect *self);

/* The ring's per-frame callback. On the first frame it spawns the two
 * magnet effects (models 0x90 and 0x91 [ef_magnet_glow/_ring.dat], hidden; Draw shows them itself)
 * and installs MagnetRing_DrawCb; once the owner sets finished it
 * frees them and itself. */
void MagnetRing_Update(DrawEffect *self) {
    if (self->state == DRAWEFFECT_STATE_SETUP) {
        self->ring.slotA = DrawEffect_SpawnDirect(DrawEffect_NoopUpdate);
        self->ring.slotB = DrawEffect_SpawnDirect(DrawEffect_NoopUpdate);
        self->ring.slotA->slot.BindResource(0x90); /* ef_magnet_glow.dat */
        self->ring.slotB->slot.BindResource(0x91); /* ef_magnet_ring.dat */
        self->ring.slotA->slot.visible = 0;
        self->ring.slotB->slot.visible = 0;
        self->ring.masterPhase = 0.0f;
        self->slot.draw = (void (*)(VfxSlot *))MagnetRing_DrawCb;
        self->slot.drawArg = self;
        self->state = self->state + 1;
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
 *
 * The master phase is advanced with `++`: written `+= 1.0f` the 1.0 and
 * the 90.0 of the wrap test swap their registers (f0 / f1), which used to
 * be worked around with `#pragma opt_common_subs off`.
 */
void MagnetRing_FollowItem(DrawEffect *self, float itemMtx[3][4], float alpha) {
    int i;

    if (self != 0) {
        Mtx_TransposeToMtx44((float(*)[4])self->ring.mtx, itemMtx);
        self->slot.alpha = alpha;
        Mtx44_GetTranslation_ColMajor(&self->pos, (float(*)[4])self->ring.mtx);

        self->ring.masterPhase++;
        if (90.0f < self->ring.masterPhase) {
            self->ring.masterPhase -= 90.0f;
        }

        self->ring.phaseSin = self->ring.masterPhase;
        while (30.0f < self->ring.phaseSin) {
            self->ring.phaseSin -= 30.0f;
        }
        self->ring.phaseSin = self->ring.phaseSin / 30.0f;
        self->ring.phaseSin = (float)sin(6.283184f * self->ring.phaseSin);

        {
            float stag[3] = { 0.0f, 15.0f, 30.0f };

            for (i = 0; i < 3; ++i) {
                self->ring.phases[i] = self->ring.masterPhase + stag[i];
                while (45.0f < self->ring.phases[i]) {
                    self->ring.phases[i] -= 45.0f;
                }
                self->ring.phases[i] = self->ring.phases[i] / 45.0f;
                self->ring.phases[i] = 1.5f * (1.0f - self->ring.phases[i]);
            }
        }
    }
}

void MagnetRing_DrawCb(DrawEffect *self) {
    Vec pos;
    Vec tmp;
    clDrawManager *mgr;
    float mag;

    Vec3_Subtract_DestFirst(&tmp, &g_drawEffectCamera.eye, &self->pos);
    mag = Vec3_Magnitude(&tmp);
    Vec3_Scale(1.0f / mag, &tmp, &tmp);
    Vec3_Add_DestFirst(&pos, &self->pos, &tmp);
    mgr = teSingleton<clDrawManager>::GetInstance();
    mgr->AddSorted_DepthRange((void (*)(void *))MagnetRing_Draw, self, pos.x, pos.y, pos.z, 0.0f);
}

/*
 * MagnetRing_Draw (0x800B3C8C size:0x1AC) +
 * MagnetRing_DrawCb (0x800B3E38 size:0x9C)
 *
 * Draw path of the rotating magnet ring. DrawCb computes a
 * camera-biased depth-sort position and registers Draw with the draw
 * manager; Draw renders 3 arms x 2 mirrored pieces via cLNormal3DWrap.
 *
 * Both matched 100% (SHA-1 OK). Notes:
 * - g_drawEffectCamera.eye (camera position): the two-step addi (lis/addi +
 *   addi 0x80) comes out of the plain member address.
 * - 0.0f is declared `extern const float` (repo convention for
 *   sdata2 literal-pool floats), but Draw must RELOAD it at each call
 *   site inside the loop (target has no loop-invariant hoist). The
 *   `*(volatile float *)&0.0f` read into a local defeats the
 *   const hoist while keeping the lfs+fmr arg pattern.
 * - Draw GPR callee-saved webs follow decl order (fx, i, slot ->
 *   r30, r29, r28); m must be declared before xf for the stack layout
 *   (later decl = lower address).
 */
void MagnetRing_Draw(DrawEffect *self) {
    float m[4][4];
    float xf[3][4];
    MagnetRingWork *fx;
    int i;
    struct cLNormal3DWrap_Slot *slot;
    float scale;
    DrawEffect *actor;

    actor = self->ring.slotB;
    fx = &self->ring;
    if (actor != 0) {
        slot = actor->slot.slot;
        slot->SetColor(1.0f, 1.0f, 1.0f, self->slot.alpha);
        for (i = 0; i < 3; i++) {
            scale = 0.4f * fx->phases[i];
            Matrix4_Identity(m);
            Matrix4_PreMultiplyTranslation((-3.0f), 0.0f, 0.0f, m, m);
            Mtx44_Scale_Uniform(scale, m, m);
            Matrix4_PreMultiplyTranslation(1.2f, 5.5f, (-0.5f), m, m);
            Matrix4_Multiply(m, m, (float(*)[4])fx->mtx);
            Mtx_TransposeFromMtx44(xf, m);
            slot->SetMatrixSource(xf);
            slot->Render();

            Matrix4_Identity(m);
            Matrix4_PreMultiplyTranslation((-3.0f), 0.0f, 0.0f, m, m);
            Matrix4_PreMultiplyRotZ(3.141592f, m, m);
            Mtx44_Scale_Uniform(scale, m, m);
            Matrix4_PreMultiplyTranslation((-1.2f), 5.5f, (-0.5f), m, m);
            Matrix4_Multiply(m, m, (float(*)[4])fx->mtx);
            Mtx_TransposeFromMtx44(xf, m);
            slot->SetMatrixSource(xf);
            slot->Render();
        }
    }
}

/* Picks the name sprite and the voice-line sprite of a kart's driver and
 * preloads them: ids[0] the name, ids[1] the line. Shared by the carrots of
 * OjamaScreen_Update and the ojama frame's board, so its table is emitted
 * once. */
static inline void NameSprites_Select(int *ids, KartDriver *driver) {
    ids[0] = -1;
    ids[1] = -1;
    {
        int lines[4] = { 0x2B00, 0x2B01, 0x2B02, 0x2B03 };
        int slot = driver->slot;
        if (g_gameMode == GAMEMODE_GP) {
            if (CameraAvailable_Get() && CameraOff_Get() != 1 && g_playerData.camera && g_namCamPhotoTaken &&
                slot != 6) {
                ids[0] = FaceEffect_GetNameRes(slot, driver->chara, 0);
                ids[1] = lines[slot];
            }
        } else if (g_gameMode == GAMEMODE_VS && slot != 6 &&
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
}

/* OjamaFrameBoard_Update (0x800B3AA8): the board that ITEM_OJAMA_FRAME
 * carries (Item_Tick_OjamaFrame spawns it and sets work.driver to the
 * thrower). On its first tick it picks and preloads the thrower's two
 * sprites (NameSprites_Select) and installs the draw callback; once
 * finished it releases them and frees itself. */
void OjamaFrameBoard_Update(DrawEffect *self) {
    if (!self->state) {
        NameSprites_Select(&self->work.handle[0], self->work.driver);
        self->slot.draw = (void (*)(VfxSlot *))OjamaFrameBoard_DrawCb;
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

void OjamaFrameBoard_DrawCb(DrawEffect *self) {
    Vec at;
    Vec dir;

    Vec3_Subtract_DestFirst(&dir, &g_drawEffectCamera.eye, &self->pos);
    Vec3_Scale(1.0f / Vec3_Magnitude(&dir), &dir, &dir);
    Vec3_Add_DestFirst(&at, &self->pos, &dir);
    teSingleton<clDrawManager>::GetInstance()->AddSorted_DepthRange((void (*)(void *))OjamaFrameBoardDraw,
                                                                    self, at.x, at.y, at.z, 0.0f);
}

/* OjamaFrameBoardDraw's tables (copied into locals): panel corners (back
 * then front), the corner signs, two zeroed scratch rows and the uv corners. */
static const RibbonPts sRibbonPts = {{
    {-1.61452f, 1.54501f, 0.28736f},
    {1.58029f, 1.54501f, 0.28736f},
    {1.58029f, 5.03625f, 0.28736f},
    {-1.61452f, 5.03625f, 0.28736f},
    {-1.61452f, 1.54501f, 0.087359995f},
    {1.58029f, 1.54501f, 0.087359995f},
    {1.58029f, 5.03625f, 0.087359995f},
    {-1.61452f, 5.03625f, 0.087359995f}
}};
static const RibbonSigns sRibbonSigns = {{{-1, -1}, {1, -1}, {1, 1}, {-1, 1}, {-1, -1}, {1, -1}, {1, 1}, {-1, 1}}};
static const RibbonF4 sRibbonDims = {{0.0f, 0.0f, 0.0f, 0.0f}};
static const RibbonF4 sRibbonCtr = {{0.0f, 0.0f, 0.0f, 0.0f}};
static const RibbonUvIdx sRibbonUvIdx = {{{0, 1}, {1, 1}, {1, 0}, {0, 0}}};

/* OjamaFrameBoardDraw (0x800B3250): draws the ojama frame's board. It sets
 * up a one-texture, vertex-colour GX pass, then draws the back panel
 * (work.handle[1], the line sprite) and the front picture (work.handle[0],
 * the name sprite) as quads through the effect's transposed world matrix.
 * Front sprites outside Ribbon_GetKind's kind 0 are rebuilt from the
 * texture's own size, centred on the panel. Its tables are file statics, which the compiler reads from
 * the first static object of .rodata (the speed table) plus an offset.
 *
 * The stretched-ribbon loop shares its half-scale value with the width
 * calculation. */
void OjamaFrameBoardDraw(DrawEffect *self) {
    if (SpriteFx_SetupGX()) {
        int color;
        Vec pts[8];
        float m[4][4];
        int signs[8][2];
        Vec out[4];
        int uvIdx[4][2];
        float dims[4];
        float ctr[4];
        float uv0[2][2];
        Vec v;
        Vec p;
        float uv1[2][2];
        int i;

        /* 64-bit mask: GC/1.3.2 then loads -0x100 and ORs it (li, or) instead of oris/ori. */
        color = (int)(__cvt_fp2unsigned(255.0f * self->slot.alpha) | 0xFFFFFFFFFFFFFF00LL);
        Mtx_TransposeToMtx44(m, self->slot.mtx);
        *(RibbonPts *)pts = sRibbonPts;
        *(RibbonSigns *)signs = sRibbonSigns;
        *(RibbonF4 *)dims = sRibbonDims;
        dims[0] = FAbs_FloatAsDouble(pts[0].x - pts[1].x);
        dims[1] = FAbs_FloatAsDouble(pts[1].y - pts[2].y);
        dims[2] = FAbs_FloatAsDouble(pts[4].x - pts[5].x);
        dims[3] = FAbs_FloatAsDouble(pts[5].y - pts[6].y);
        *(RibbonF4 *)ctr = sRibbonCtr;
        ctr[0] = (pts[0].x + pts[1].x) / 2.0f;
        ctr[1] = (pts[1].y + pts[2].y) / 2.0f;
        ctr[2] = (pts[4].x + pts[5].x) / 2.0f;
        ctr[3] = (pts[5].y + pts[6].y) / 2.0f;
        *(RibbonUvIdx *)uvIdx = sRibbonUvIdx;

        if (self->work.handle[1] != -1) {
            if (!Resource_LoadTexUV(self->work.handle[1], uv0[0], 0)) {
                return;
            }
            GXBegin(GX_QUADS, GX_VTXFMT0, 4);
            for (i = 0; i < 4; i++) {
                Mtx44_TransformVec3(&v, m, pts[i + 4]);
                GXPosition3f32(v.x, v.y, v.z);
                GXColor1u32(color);
                GXTexCoord2f32(uv0[uvIdx[i][0]][0], uv0[uvIdx[i][1]][1]);
            }
        }

        if (self->work.handle[0] != -1) {
            int id = self->work.handle[0];
            int kind = Ribbon_GetKind(id);

            if (kind == 0) {
                for (i = 0; i < 4; i++) {
                    Mtx44_TransformVec3(&out[i], m, pts[i]);
                }
            } else {
                float sx;
                float sy;
                float h;
                float cy;
                float scale = 1.0f / (1.4f * g_faceIconScaleX);
                float off = 0.0f;

                if (kind == 1) {
                    off = 10.0f;
                }
                ResourceTable_GetSizeXY(id, &sx, &sy);
                h = dims[1];
                cy = ctr[1];
                for (i = 0; i < 4; i++) {
                    p.x = pts[i].x;
                    p.y = pts[i].y;
                    p.z = pts[i].z;
                    p.x = scale * (dims[0] / 2.0f / 64.0f * (sx / 2.0f));
                    if (signs[i][0] == 1) {
                        p.x = ctr[0] + p.x;
                    } else {
                        p.x = ctr[0] - p.x;
                    }
                    if (signs[i][1] == 1) {
                        p.y = scale * (h / 2.0f / 64.0f * (sy / 2.0f + off));
                    } else {
                        p.y = scale * (h / 2.0f / 64.0f * (sy / 2.0f - off));
                    }
                    if (signs[i][1] == 1) {
                        p.y = cy + p.y;
                    } else {
                        p.y = cy - p.y;
                    }
                    Mtx44_TransformVec3(&out[i], m, p);
                }
            }

            if (!Resource_LoadTexUV(self->work.handle[0], uv1[0], 0)) {
                return;
            }
            GXBegin(GX_QUADS, GX_VTXFMT0, 4);
            for (i = 0; i < 4; i++) {
                GXPosition3f32(out[i].x, out[i].y, out[i].z);
                GXColor1u32(color);
                GXTexCoord2f32(uv1[uvIdx[i][0]][0], uv1[uvIdx[i][1]][1]);
            }
        }
        HSD_StateInvalidate(-1);
    }
}

/* OjamaScreen_Update's karts: the thrower and the kart it hit. */
void OjamaScreen_BindKarts(ItemObject *self, KartDriver *thrower, KartDriver *victim) {
    Carrots *c = (Carrots *)self->work;
    c->thrower = thrower;
    c->victim = victim;
}

/* OjamaScreen_Update (0x800B2AF8): what ITEM_OJAMA_FRAME puts on the screen
 * of the kart it hits (Item_OjamaFrame spawns it; model 0x8D,
 * it_w_01_ojama.dat). Three carrots wander around the screen, bouncing off
 * its edges, while the horn SE loops; once the timer runs out they leave the
 * screen and the effect frees itself. Picks the character voice lines on its first frame. */
void OjamaScreen_Update(ItemObject *self) {
    Carrots *c = (Carrots *)self->work;
    int i;

    switch (self->state) {
    case ITEM_STATE_SPAWN: {
        self->sprite.InitNonLoop(0x8D); /* it_w_01_ojama.dat */
        self->sprite.flags = 1;
        self->draw = (void (*)(void *))OjamaScreen_AddDraw;
        self->drawArg = self;
        NameSprites_Select(c->names, c->thrower);
        c->timer = 600;
        c->skipDelay = 3;
        c->holdDelay = 3;
        for (i = 0; i < 3; i++) {
            Vec yaw = { 0.0f, 2.0943947f, 4.1887894f };
            c->pos[i].x = 320.0f;
            c->pos[i].y = 240.0f;
            c->yaw[i] = (&yaw.x)[i];
            c->gone[i] = 0;
        }
        c->se = -1;
        self->state++;
    }
    case ITEM_STATE_ACTIVE:
        break;
    }

    if (c->se < 0) {
        c->se = SoundMgr_CountActiveSEInstances(0xCD);
        if (c->se >= 0) {
            SoundMgr_PlaySE_Positional(0xCD, g_drawEffectCamera.eye, c->se);
        }
    } else {
        SoundMgr_PlaySE_WithChannel(0xCD, g_drawEffectCamera.eye, c->se);
    }

    for (i = 0; i < 3; i++) {
        if (c->gone[i]) {
            continue;
        }
        c->pos[i].x += 10.0f * (float)sin(c->yaw[i]);
        c->pos[i].y += 10.0f * (float)cos(c->yaw[i]);
        if (c->timer != 0) {
            int hit = 0;
            if (c->pos[i].x < 50.0f || 590.0f < c->pos[i].x) {
                if (c->pos[i].x < 50.0f) {
                    c->pos[i].x = 50.0f;
                } else {
                    c->pos[i].x = 590.0f;
                }
                c->yaw[i] = BuildOrientationFromYaw(c->yaw[i]);
                c->yaw[i] *= -1.0f;
                c->yaw[i] = BuildOrientationFromYaw(c->yaw[i]);
                hit = 1;
            }
            if (c->pos[i].y < 140.0f || 520.0f < c->pos[i].y) {
                if (c->pos[i].y < 140.0f) {
                    c->pos[i].y = 140.0f;
                } else {
                    c->pos[i].y = 520.0f;
                }
                c->yaw[i] = BuildOrientationFromYaw(1.570796f + c->yaw[i]);
                c->yaw[i] *= -1.0f;
                c->yaw[i] = BuildOrientationFromYaw(c->yaw[i] - 1.570796f);
                hit = 1;
            }
            if (hit) {
                float a = c->yaw[i];
                if (a < -1.570796f) {
                    if (a < -2.356194f) {
                        c->yaw[i] =
                            BuildOrientationFromYaw(0.017453289f * Rand_RangeFloatMax(30.0f) + c->yaw[i]);
                    } else {
                        c->yaw[i] =
                            BuildOrientationFromYaw(c->yaw[i] - 0.017453289f * Rand_RangeFloatMax(30.0f));
                    }
                } else if (a < 0.0f) {
                    if (a < -0.785398f) {
                        c->yaw[i] =
                            BuildOrientationFromYaw(0.017453289f * Rand_RangeFloatMax(30.0f) + c->yaw[i]);
                    } else {
                        c->yaw[i] =
                            BuildOrientationFromYaw(c->yaw[i] - 0.017453289f * Rand_RangeFloatMax(30.0f));
                    }
                } else if (a < 1.570796f) {
                    if (a < 0.785398f) {
                        c->yaw[i] =
                            BuildOrientationFromYaw(0.017453289f * Rand_RangeFloatMax(30.0f) + c->yaw[i]);
                    } else {
                        c->yaw[i] =
                            BuildOrientationFromYaw(c->yaw[i] - 0.017453289f * Rand_RangeFloatMax(30.0f));
                    }
                } else if (a < 2.356194f) {
                    c->yaw[i] = BuildOrientationFromYaw(0.017453289f * Rand_RangeFloatMax(30.0f) + c->yaw[i]);
                } else {
                    c->yaw[i] = BuildOrientationFromYaw(c->yaw[i] - 0.017453289f * Rand_RangeFloatMax(30.0f));
                }
            }
        } else {
            if (c->pos[i].x < -640.0f) {
                c->gone[i] = 1;
            }
            if (c->pos[i].y < -480.0f) {
                c->gone[i] = 1;
            }
            if (1280.0f < c->pos[i].x) {
                c->gone[i] = 1;
            }
            if (960.0f < c->pos[i].y) {
                c->gone[i] = 1;
            }
        }
    }

    if (c->skipDelay == 0 && (c->victim->itemBus->mask & ITEMFX_ITEM_STRUCK)) {
        c->timer = 0;
    }
    if (c->holdDelay == 0 && !(c->victim->itemBus->mask & ITEMFX_OJAMA_FRAME)) {
        c->timer = 0;
    }

    if (c->gone[0] && c->gone[1] && c->gone[2]) {
        if (c->se >= 0) {
            SoundMgr_StopSE_OrSpecial(0xCD, c->se);
            c->se = -1;
        }
        if (c->names[0] != -1) {
            ReleaseResource(c->names[0]);
        }
        if (c->names[1] != -1) {
            ReleaseResource(c->names[1]);
        }
        ItemObject_FreeToPool(self);
        return;
    }

    if (c->timer != 0) {
        c->timer--;
    }
    if (c->skipDelay != 0) {
        c->skipDelay--;
    }
    if (c->holdDelay != 0) {
        c->holdDelay--;
    }
    if (c->counter != 0) {
        c->counter--;
    }
}

/* OjamaScreen_AddDraw: queue OjamaScreen_Render in the sorted draw
 * list at the camera-transformed anchor (same shape as
 * PompInkDrip_AddDraw). */
void OjamaScreen_AddDraw(char *self) {
    Vec p = { 0.0f, 0.0f, 1.0f };
    Mtx44_TransformVec3(&p, g_drawEffectCamera.world, p);
    teSingleton<clDrawManager>::GetInstance()->AddSorted_NoDepthBias(
        (void (*)(void *))OjamaScreen_Render, self, p.x, p.y, p.z, 0.0f);
}

/* OjamaScreen_Render (0x800B23CC): draws OjamaScreen_Update's three
 * carrots. The models are placed at their screen points projected through
 * the course camera and rendered, then the thrower's two sprites (names[])
 * are drawn as quads through each carrot's matrix. Its tables are initialized locals, whose
 * templates the compiler reads from the first static object of .rodata. */
void OjamaScreen_Render(ItemObject *self) {
    int i;
    int k;
    int j;
    Carrots *carrots = (Carrots *)self->work;
    Vec out[2][3][4];
    float m34[3][3][4];
    float m[3][4][4];

    for (i = 0; i < 3; i++) {
        float depth[3] = { 0.0f, 0.01f, 0.02f };
        Vec pos;
        Vec3_Set(&pos, carrots->pos[i].x, carrots->pos[i].y, depth[i]);
        ScreenToWorld(&pos, pos);
        Carrot_Billboard(m[i]);
        Mtx44_Translate(m[i], m[i], pos);
        Mtx_TransposeFromMtx44(m34[i], m[i]);
    }
    for (i = 0; i < 3; i++) {
        self->sprite.object->BindMatrixSource(m34[i], 0);
        self->sprite.object->DriveAnimMatrix();
        self->sprite.object->RenderJObjTree(7);
    }

    if (SpriteFx_SetupGX()) {
        Vec pts[8] = { { -1.61452f, 1.54501f, 0.18735999f },  { 1.58029f, 1.54501f, 0.18735999f },
                       { 1.58029f, 5.03625f, 0.18735999f },   { -1.61452f, 5.03625f, 0.18735999f },
                       { -1.61452f, 1.54501f, 0.087359995f }, { 1.58029f, 1.54501f, 0.087359995f },
                       { 1.58029f, 5.03625f, 0.087359995f },  { -1.61452f, 5.03625f, 0.087359995f } };
        int uvIdx[4][2] = { { 0, 1 }, { 1, 1 }, { 1, 0 }, { 0, 0 } };
        float uv[2][2];
        if (carrots->names[1] != -1) {
            if (!FaceEffect_IsEmblemId__Fi(carrots->names[0])) {
                for (k = 0; k < 4; k++) {
                    pts[k].y += 0.47f;
                }
            } else {
                float s = 1.4f;
                for (k = 0; k < 4; k++) {
                    Vec *p = &pts[k];
                    p->x *= s;
                    p->y *= s;
                    p->y -= 1.32f;
                }
            }
        }
        for (j = 0; j < 3; j++) {
            for (k = 0; k < 4; k++) {
                Mtx44_TransformVec3(&out[0][j][k], m[j], pts[k]);
                Mtx44_TransformVec3(&out[1][j][k], m[j], pts[k + 4]);
            }
        }
        for (i = 1; i >= 0; i--) {
            if (carrots->names[i] != -1) {
                if (!Resource_LoadTexUV(carrots->names[i], uv[0], 0)) {
                    return;
                }
                for (j = 0; j < 3; j++) {
                    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
                    for (k = 0; k < 4; k++) {
                        GXPosition3f32(out[i][j][k].x, out[i][j][k].y, out[i][j][k].z);
                        GXColor1u32(-1);
                        GXTexCoord2f32(uv[uvIdx[k][0]][0], uv[uvIdx[k][1]][1]);
                    }
                }
            }
        }
        HSD_StateInvalidate(-1);
    }
}

/* CarrotItemEffect_Update (0x800B2164): the carrot worn on the driver's head.
 * The first tick sets up the sprite and the 600-frame life; the effect ends
 * early once its bus bit is gone (or, after 3 frames, when bit 16 is set it
 * clears bit 49).  While visible the sprite follows joint 15 of the kart,
 * scaled by 2 and offset per character. */
void CarrotItemEffect_Update(ItemObject *self) {
    ItemEffectBus *bus;
    float joint[4][4];
    float m[4][4];

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        self->sprite.InitNonLoop(0x8E); /* it_w_02_rabbit_jump.dat */
        self->sprite.SetAnimFrameAndApplyScale(1, 0.0f);
        self->sprite.SetJointVisibilityByName("item_carrot_1_joint", JOBJ_HIDDEN, 1);
        self->sprite.SetMatrixSourceEnabled_WithReseed(1);
        self->common.timers[0] = 600;
        self->common.timers[1] = 3;
        self->common.timers[2] = 60;
        self->state++;
    case ITEM_STATE_ACTIVE:
        break;
    }

    if (self->common.timers[1] == 0) {
        bus = self->common.target->itemBus;
        if ((bus->mask & ITEMFX_ITEM_STRUCK) != 0) {
            self->common.timers[0] = 0;
            bus->ClearMask(ITEMFX_USA_MIMI);
        }
    }
    if (self->common.timers[2] == 0 && (self->common.target->itemBus->mask & ITEMFX_USA_MIMI) == 0) {
        self->common.timers[0] = 0;
    }

    Item_HideInFirstPerson(self, self->common.target);

    if (self->common.timers[0] == 0) {
        ItemObject_FreeToPool(self);
        return;
    }

    if (self->sprite.animated) {
        Mtx_TransposeToMtx44(joint, KartDriver_GetJointByIdx(self->common.target, 15));
        Matrix4_Identity(m);
        Mtx44_Scale_Uniform(2.0f, m, m);
        Mtx44_Translate(m, m, g_carrotEffectOffsets[self->common.target->GetCharaIndex()]);
        Matrix4_Multiply(m, m, joint);
        Mtx_TransposeFromMtx44(self->sprite.matrix, m);
        Mtx44_GetTranslation_RowMajor(&self->position, self->sprite.matrix);
    }

    if (self->common.timers[0] != 0) {
        self->common.timers[0]--;
    }
    if (self->common.timers[1] != 0) {
        self->common.timers[1]--;
    }
    if (self->common.timers[2] != 0) {
        self->common.timers[2]--;
    }
    if (self->common.timers[3] != 0) {
        self->common.timers[3]--;
    }
}

/* PompSplat_Spawn (0x800B1FBC): one-shot DrawEffect callback that
 * spawns a pump squash (PompSquash_Update) at the parent's translation plus
 * 6 ink tips (InkTip_Update) fanned around Z by the angle table, then frees
 * itself. */
void PompSplat_Spawn(DrawEffect *self) {
    float m[4][4];
    Vec pos;
    DrawEffect *child;
    float *angle;
    int i;

    float angles[6] = { -90.0f, -54.0f, -18.0f, 18.0f, 54.0f, 90.0f };
    Mtx_TransposeToMtx44(m, self->slot.mtx);
    Mtx44_GetTranslation_ColMajor(&pos, m);
    Matrix4_PreMultiplyTranslation(-pos.x, -pos.y, -pos.z, m, m);

    child = DrawEffect_SpawnDirect(PompSquash_Update);
    Vec3_Copy(&child->pos, &pos);
    child->work.driver = self->work.driver;

    angle = angles;
    for (i = 0; i < 6; i++) {
        child = DrawEffect_SpawnDirect(InkTip_Update);
        Vec3_Copy(&child->pos, &pos);
        Vec3_Set(&child->vel, 0.0f, Rand_RangeFloat(0.4f, 0.6f), 0.0f);
        Vec2_RotateX(&child->vel, &child->vel, 0.785398f);
        Vec2_RotateZ(&child->vel, &child->vel, 0.017453289f * (*angle + Rand_RangeFloat(-18.0f, 18.0f)));
        Vec2_RotateY(&child->vel, &child->vel, -1.570796f);
        Mtx44_TransformVec3(&child->vel, m, child->vel);
        child->work.driver = self->work.driver;
        angle++;
    }
    self->Free();
}

/* InkTip_Update (0x800B1DB0): one ink drop of the kart burst (resource
 * 0x81 [eff_tip_ink.dat]). It spins, drifts by its velocity, starts falling after a random
 * delay and follows the kart's movement for 20 frames. */
void InkTip_Update(DrawEffect *self) {
    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        self->slot.BindResourceEx(0x81, 0); /* eff_tip_ink.dat */
        self->scale = 0.5f * Rand_RangeFloat(0.7f, 1.3f);
        self->rot.z = 0.017453289f * Rand_RangeFloat((-180.0f), 180.0f);
        self->work.roll.step = 0.017453289f * Rand_RangeFloat((-10.0f), 10.0f);
        self->work.timers[0] = 0x14;
        self->work.timers[1] = Rand_RangeInt(5, 0xF);
        if (self->work.driver != 0) {
            Mtx44_GetTranslation_RowMajor(&self->work.offset, self->work.driver->GetKartRootMtx());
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
        self->vel.y += (-0.1f);
    }
    self->rot.z = BuildOrientationFromYaw(self->rot.z + self->work.roll.step);
    Vec3_Add_DestFirst(&self->pos, &self->pos, &self->vel);
    if (self->work.driver != 0) {
        Vec now;
        Vec delta;
        Mtx44_GetTranslation_RowMajor(&now, self->work.driver->GetKartRootMtx());
        Vec3_Subtract_DestFirst(&delta, &now, &self->work.offset);
        Vec3_Add_DestFirst(&self->pos, &self->pos, &delta);
        Vec3_Copy(&self->work.offset, &now);
    }
    { self->slot.SetPositionFromVec(self->pos); }
    DrawEffect_UpdateSlotRotScale(self);
    DrawEffect_TickTimers(self->work.timers);
}

void PompSquash_Update(DrawEffect *self) {
    Vec root;

    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        self->slot.BindResourceEx(0x92, 0); /* ef_pomp_squash.dat */
        self->work.ramp.t = 0.0f;
        Mtx44_GetTranslation_RowMajor(&self->work.offset, self->work.driver->GetKartRootMtx());
        Vec3_Subtract_DestFirst(&self->work.offset, &self->pos, &self->work.offset);
        self->state++;
        break;
    case DRAWEFFECT_STATE_RUN:
        break;
    }
    self->work.ramp.t += 0.14285715f;
    if (1.0f < self->work.ramp.t) {
        self->Free();
        return;
    }
    self->scale = 3.0f * self->work.ramp.t;
    self->slot.alpha = 1.0f - self->work.ramp.t;
    Mtx44_GetTranslation_RowMajor(&root, self->work.driver->GetKartRootMtx());
    Vec3_Add_DestFirst(&self->pos, &root, &self->work.offset);
    self->slot.SetPositionFromVec(self->pos);
    self->slot.SetScaleUniform(self->scale);
}

void PompInkDrip_Update(DrawEffect *self) {
    AnimState *anim;
    int doneA;
    int doneB;

    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        self->slot.active = 1;
        self->work.children[0] = DrawEffect_SpawnDirect(DrawEffect_NoopUpdate);
        self->work.children[1] = DrawEffect_SpawnDirect(DrawEffect_NoopUpdate);
        self->work.children[1]->slot.BindResource(0x94); /* ef_pomp_ink_tare.dat */
        self->work.children[0]->slot.visible = 0;
        self->work.children[1]->slot.visible = 0;
        self->work.animations[0] = AnimStatePool_Alloc(g_twinOverlayAnimA);
        self->work.animations[1] = AnimStatePool_Alloc(g_twinOverlayAnimB);
        self->slot.draw = PompInkDrip_AddDraw;
        self->slot.drawArg = self;
        self->work.flags[0] = 0;
        self->work.fade.level = 1.0f;
        self->work.timers[0] = 3;
        self->work.timers[1] = 60;
        self->state++;
    case DRAWEFFECT_STATE_RUN:
        break;
    }

    if (self->work.timers[0] == 0 && (self->work.driver->itemBus->mask & ITEMFX_ITEM_STRUCK) != 0) {
        self->work.flags[0] = 1;
    }
    if (self->work.timers[1] == 0 && (self->work.driver->itemBus->mask & ITEMFX_PUMP_HIT) == 0) {
        self->work.flags[0] = 1;
    }
    if (self->work.flags[0]) {
        self->work.fade.level -= 0.1f;
    }

    anim = self->work.animations[0];
    if (anim != 0 && self->work.animations[1] != 0) {
        doneA = anim->Step();
        doneB = self->work.animations[1]->Step();
        if ((unsigned char)doneA || (unsigned char)doneB) {
            self->finished = 1;
        }
    } else {
        self->finished = 1;
    }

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
        if (self->work.timers[0] != 0) {
            self->work.timers[0]--;
        }
        if (self->work.timers[1] != 0) {
            self->work.timers[1]--;
        }
        if (self->work.timers[2] != 0) {
            self->work.timers[2]--;
        }
        if (self->work.timers[3] != 0) {
            self->work.timers[3]--;
        }
    }
}

void PompInkDrip_AddDraw(VfxSlot *self) {
    Vec p = { 0.0f, 0.0f, 1.0f };
    Mtx44_TransformVec3(&p, g_drawEffectCamera.world, p);
    teSingleton<clDrawManager>::GetInstance()->AddSorted_NoDepthBias(PompInkDrip_Render, self, p.x, p.y,
                                                                     p.z, 0.0f);
}

/* Screen offsets of the twin overlay sprites; Render copies the first three. */
const Vec g_twinSpriteOffsets[7] = {
    {300.0f, -40.0f, 0.0f},
    {340.0f, -100.0f, 0.0f},
    {0.0f, 0.0f, 0.0f},
    {90.0f, -22.0f, 0.0f},
    {300.0f, -80.0f, 0.0f},
    {642.0f, -40.0f, 0.0f},
    {1.7453289f, 0.0f, 3.4906578f},
};

static const TwinYaws twinYaws = {{0.0f, 3.141592f}};
static inline void Camera_GetBillboardAngles(float *pitch, float *yaw) {
    Vec eye, at;
    g_courseScene3D->GetEyePosition(&eye);
    g_courseScene3D->GetInterest(&at);
    *pitch = Vec3_PitchTo(&at, &eye);
    *yaw = Vec3_HorizontalYawTo(&at, &eye);
}
void PompInkDrip_Render(void *arg) {
    DrawEffect *self = (DrawEffect *)arg;
    TwinYaws yaws;
    TwinOffsets offsets;
    float m[4][4];
    float m34[3][4];
    Vec pos;
    struct cLNormal3DWrap_Slot *wrap;
    float scaleX;
    float scaleY;
    float sx;
    float sy;
    float w;
    float pitch;
    float yaw;
    int i;

    if (self->work.children[1] != 0 && self->work.animations[1] != 0) {
        offsets = (*(TwinOffsets *)g_twinSpriteOffsets);
        yaws = twinYaws;
        wrap = self->work.children[1]->slot.slot;
        sx = self->work.animations[1]->GetTotalScaleX();
        sy = self->work.animations[1]->GetTotalScaleY();
        w = self->work.animations[1]->GetTotalWeight();
        {
            float k = 0.04f;
            scaleX = sx * k;
            scaleY = sy * k;
        }
        w *= self->work.fade.level;
        wrap->SetColor(1.0f, 1.0f, 1.0f, w);
        for (i = 0; i < 2; i++) {
            ScreenToWorld(&pos, offsets.v[i]);
            Camera_GetBillboardAngles(&pitch, &yaw);
            Matrix4_Identity(m);
            Matrix4_PreMultiplyRotY(yaws.y[i], m, m);
            Mtx44_Scale_PerAxis(m, m, scaleX, scaleY, 1.0f);
            Matrix4_PreMultiplyRotX(pitch, m, m);
            Matrix4_PreMultiplyRotY(yaw, m, m);
            Mtx44_Translate(m, m, pos);
            Mtx_TransposeFromMtx44(m34, m);
            wrap->SetMatrixSource(m34);
            wrap->Render();
        }
    }
}

/* BananaTrainScatter_Update (0x800B1444): a car of the banana train
 * (model 0x96, it_k_03_triple_banana_model.dat) thrown off when the train
 * hits a kart (Item_Tick_BananaTrain), launched in a random direction from
 * the kart. It follows the kart's movement,
 * spins, sinks slowly and fades out after 10 frames. */
void BananaTrainScatter_Update(ItemObject *self) {
    ItemWorkCommon *w = &self->common;
    switch (self->state) {
    case ITEM_STATE_SPAWN:
        self->sprite.InitNonLoop(0x96); /* it_k_03_triple_banana_model.dat */
        Vec3_Set(&self->velocity, 0.0f, 0.0f, Rand_RangeFloat(1.5f, 2.0f));
        Vec2_RotateX(&self->velocity, &self->velocity, 0.017453289f * Rand_RangeFloat((-90.0f), (-45.0f)));
        Vec2_RotateY(&self->velocity, &self->velocity, 0.017453289f * Rand_RangeFloat((-180.0f), 180.0f));
        if (w->target != 0) {
            Mtx44_GetTranslation_RowMajor((&w->anchor), w->target->GetKartRootMtx());
        }
        (w->timers[0]) = 10;
        self->state++;
    case ITEM_STATE_ACTIVE:
        break;
    }

    if ((w->timers[0]) == 0) {
        self->sprite.alpha -= 0.1f;
        if (self->sprite.alpha < 0.0f) {
            ItemObject_FreeToPool(self);
            return;
        }
    }
    self->rotation.x = BuildOrientationFromYaw((-0.17453289f) + self->rotation.x);
    self->velocity.y += (-0.1f);
    if (w->target != 0) {
        Vec kartPos;
        Vec delta;
        Mtx44_GetTranslation_RowMajor(&kartPos, w->target->GetKartRootMtx());
        Vec3_Subtract_DestFirst(&delta, &kartPos, (&w->anchor));
        Vec3_Add_DestFirst(&self->position, &self->position, &delta);
        Vec3_Copy((&w->anchor), &kartPos);
    }
    Item_Move(self);
    self->sprite.SetTransform(self->position, self->rotation, self->scale);
    DrawEffect_TickTimers(w->timers);
}

/* BananaTrainOrbit_Update (0x800B1300): a car of the banana train that
 * stays with the kart the train hit (Item_Tick_BananaTrain): it circles that
 * kart around the offset it had when it was hit, and is freed when the
 * orbit ends. */
void BananaTrainOrbit_Update(ItemObject *self) {
    ItemWorkCommon *w = &self->common;

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        self->sprite.InitNonLoop(0x96); /* it_k_03_triple_banana_model.dat */
        Vec3_Subtract_DestFirst(&w->anchor, &self->position, &self->hitBy->position);
        self->state++;
        break;
    case ITEM_STATE_ACTIVE:
        break;
    }
    if (Item_OrbitAnchorKart(self, &w->anchor, w->timers[0], 0.26179934f, 0.26179934f)) {
        ItemObject_FreeToPool(self);
        return;
    }
    Vec3_Add_DestFirst(&self->position, &self->position, &self->velocity);
    self->sprite.SetTransform(self->position, self->rotation, self->scale);
    ItemObject_TickTimers(w->timers);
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

/* CharaPop_Part_Update (0x800B1014): one of the twelve parts of the
 * character "pop" model (sprite 0x9A, joints g_charaPopJointNames) flying
 * off: the other joints are
 * hidden, the part keeps its offset from the model origin and is flung
 * outward with a spin for 55 frames. */
void CharaPop_Part_Update(ItemObject *self) {
    ItemWorkCommon *w = &self->common;
    switch (self->state) {
    case ITEM_STATE_SPAWN: {
        int i;

        self->sprite.InitNonLoop(0x9A); /* AT_demo_cut10.dat */
        self->scale = 1.0f;
        self->sprite.SetTransform(self->position, self->rotation, self->scale);
        self->sprite.TickAnim();
        self->sprite.SetMatrixSourceEnabled_WithReseed(1);
        for (i = 0; i < 14; i++) {
            if (self->variant != i) {
                self->sprite.SetJointVisibilityByName(g_charaPopJointNames[i], JOBJ_HIDDEN, 1);
            }
        }
        JointByName_GetWorldPosition(&self->position, &self->sprite, g_charaPopJointNames[self->variant]);
        self->velocity.x = 0.1f * self->position.x;
        self->velocity.y = 0.05f * self->position.y;
        self->velocity.z = 0.1f;
        if (self->velocity.y < 0.0f) {
            self->velocity.y = 0.0f;
        }
        (w->vel.x) = (-0.01f) * self->position.y;
        (w->vel.y) = 0.02f * self->position.x;
        (w->vel.z) = 0.0f;
        Vec3_Scale((-1.0f), (&w->anchor), &self->position);
        (w->timers[0]) = 55;
        self->state++;
    }
    case ITEM_STATE_ACTIVE:
        break;
    }

    if ((w->timers[0]) == 0) {
        ItemObject_FreeToPool(self);
        return;
    }
    self->velocity.y += (-0.1f);
    Item_Move(self);
    self->rotation.x = BuildOrientationFromYaw(self->rotation.x + (w->vel.x));
    self->rotation.y = BuildOrientationFromYaw(self->rotation.y + (w->vel.y));
    self->rotation.z = BuildOrientationFromYaw(self->rotation.z + (w->vel.z));
    {
        float m[4][4];
        Matrix4_Identity(m);
        Mtx44_Translate(m, m, *(&w->anchor));
        Matrix4_PreMultiplyRotX(self->rotation.x, m, m);
        Matrix4_PreMultiplyRotY(self->rotation.y, m, m);
        Mtx44_Translate(m, m, self->position);
        Mtx_TransposeFromMtx44(self->sprite.matrix, m);
    }
    DrawEffect_TickTimers(w->timers);
}

/* Effect type 12: breaks the pop model into its twelve parts. */
void CharaPop_SpawnParts(DrawEffect *effect) {
    int i;

    for (i = 0; i < 12; i++) {
        ItemObject *obj = ItemObject_AllocFromPool((void (*)(ItemObject *))CharaPop_Part_Update);
        if (obj != 0) {
            obj->variant = i;
            CharaPop_Part_Update(obj);
        }
    }
    effect->Free();
}

static const int celebDelay[17] = {1, 2, 3, 5, 7, 9, 13, 16, 18, 10, 10, 10, 10, 18, 27, 36, 47};
static const int celebAnim[17] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1};
static const int celebDuration[17] = {15, 15, 15, 15, 15, 15, 22, 24, 24, 15, 30, 30, 30, 30, 30, 30, 30};
static const int celebX0[17] = {160, 187, 116, 134, 188, 169, 215, 102, 157, 147, 160, 171, 160, 189, 197, 148, 160};
static const int celebX1[17] = {160, 187, 116, 134, 188, 169, 241, 91, 157, 147, 352, -50, 19, -4, 338, 380, 19};
static const int celebY0[17] = {120, 150, 123, 149, 114, 154, 129, 142, 103, 128, 120, 150, 120, 129, 149, 158, 120};
static const int celebY1[17] = {120, 150, 123, 149, 114, 154, 116, 150, 103, 128, -2, 243, 206, 38, 33, 168, 206};

void ToonSmoke_Update(DrawEffect *e) {
    switch (e->state) {
    case 0:
        if (celebAnim[e->variant] == 0) {
            e->slot.BindResourceEx(0x95, 0); /* at_ef_toonsmoke.dat */
        } else {
            e->slot.BindResourceEx(0x96, 0); /* at_ef_toonsmoke_s.dat */
        }
        e->work.timers[0] = celebDelay[e->variant] - 1;
        e->slot.alpha = 1.0f;
        e->scale = 0.2f;
        e->slot.visible = 0;
        e->pos.x += 0.1f * ((float)celebX0[e->variant] - 160.0f);
        e->pos.y += 0.1f * ((float)celebY0[e->variant] - 120.0f);
        e->pos.y += 10.0f;
        e->vel.x =
            0.1f * ((float)(celebX1[e->variant] - celebX0[e->variant]) / (float)celebDuration[e->variant]);
        e->vel.y =
            0.1f * ((float)(celebY1[e->variant] - celebY0[e->variant]) / (float)celebDuration[e->variant]);
        e->vel.z = 0.0f;
        ++e->state;
    case 1:
        if (e->work.timers[0]) {
            --e->work.timers[0];
        }
        if (!e->work.timers[0]) {
            e->work.timers[0] = celebDuration[e->variant];
            ++e->state;
        }
        break;
    case 2:
        e->slot.visible = 1;
        if ((int)(celebDuration[e->variant] - e->work.timers[0]) < 5) {
            e->scale += 0.2f;
            if (1.0f < e->scale) {
                e->scale = 1.0f;
            }
        } else {
            e->scale += 0.20000005f / (float)(celebDuration[e->variant] - 5);
            e->slot.alpha -= 1.0f / (float)(celebDuration[e->variant] - 5);
            if (e->slot.alpha < 0.0f) {
                e->slot.alpha = 0.0f;
            }
        }
        Vec3_Add_DestFirst(&e->pos, &e->pos, &e->vel);
        e->slot.SetPositionFromVec(e->pos);
        e->slot.SetScaleUniform(0.3f * e->scale);
        if (e->work.timers[0]) {
            --e->work.timers[0];
        }
        if (!e->work.timers[0]) {
            e->Free();
        }
        break;
    }
}

void ToonSmoke_SpawnAll(DrawEffect *parent) {
    int i;
    for (i = 0; i < 17; ++i) {
        DrawEffect *child = DrawEffect_SpawnDirect(ToonSmoke_Update);
        if (child) {
            child->variant = i;
            Vec3_Copy(&child->pos, &parent->pos);
        }
    }
    parent->Free();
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

/* DrawEffect_FireMovie_Tick (0x800B08FC), effect type 14: plays the
 * 68-frame fire movie (g_fireMovieFrames) full screen from frame 82 on, preloading two frames ahead and
 * releasing the previous one, then fades in a full-screen overlay after
 * frame 110 and tears both sprites down after frame 190. */
extern "C" void DrawEffect_FireMovie_Tick(DrawEffect *self)
{
    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP: {
        {
            ResCtrl movie;

            movie.Clear();
            movie.resId = g_fireMovieFrames[0];
            movie.flag = 1;
            movie.x = 320.0f;
            movie.y = 240.0f;
            movie.z = 1.0f;
            movie.scaleX = 2.0f;
            movie.scaleY = 2.0f;
            movie.blendMode = 1;
            movie.blendSrc = 4;
            movie.blendDst = 1;
            self->work.handle[0] = movie.CreateHandle(6);
            SpriteHandle_SetActiveFlag(self->work.handle[0], 0);
        }
        {
            ResCtrl overlay;
            overlay.Clear();
            overlay.mode = RESCTRL_TEV_COLOR;
            overlay.flag = 1;
            overlay.x = 320.0f;
            overlay.y = 240.0f;
            overlay.z = 1.0f;
            overlay.width = 640.0f;
            overlay.height = 480.0f;
            overlay.SetColor(0);
            self->work.handle[1] = overlay.CreateHandle(0);
            SpriteHandle_SetActiveFlag(self->work.handle[1], 0);
        }

        self->work.fade.level = 0.0f;
        self->work.timers[0] = 0;
        self->state++;
    }
    case DRAWEFFECT_STATE_RUN: {
        int frame;
        int ahead;
        int behind;

        self->work.timers[0]++;
        frame = self->work.timers[0] - 82;
        ahead = frame + 2;
        behind = frame - 1;
        if (frame >= 0 && frame < 68) {
            SpriteLayer_SetResource(self->work.handle[0], g_fireMovieFrames[frame]);
            SpriteHandle_SetActiveFlag(self->work.handle[0], 1);
            SpriteHandle_RecomputeCull(self->work.handle[0]);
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
            self->work.fade.level += 0.1f;
            if (1.0f < self->work.fade.level) {
                self->work.fade.level = 1.0f;
            }
            SpriteHandle_SetCornerAlpha(self->work.handle[1],
                                        (unsigned char)(int)(255.0f * self->work.fade.level));
            SpriteHandle_SetActiveFlag(self->work.handle[1], 1);
            SpriteHandle_RecomputeCull(self->work.handle[1]);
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

/* Effect types 15 and 16 (g_drawEffectTypeCallbacks): two identical fades
 * of the whole screen to black over 22 frames. */
extern "C" void DrawEffect_FadeToBlackA_Tick(DrawEffect *p) {
 switch(p->state) {
 case DRAWEFFECT_STATE_SETUP: {
     ResCtrl r;
     r.Clear();
     r.mode = RESCTRL_TEV_COLOR;
     r.flag = 1;
     r.x = 320.0f;
     r.y = 240.0f;
     r.z = 1.0f;
     r.width = 640.0f;
     r.height = 480.0f;
     r.colors[0] = 0;
     r.colors[1] = 0;
     r.colors[2] = 0;
     r.colors[3] = 0;
     p->work.handle[0] = r.CreateHandle(0);
     p->work.fade.level = 0.0f;
     p->work.timers[0] = 22;
     ++p->state;
     break;
 }
 case DRAWEFFECT_STATE_RUN: break;
 }
 if(p->work.timers[0]) --p->work.timers[0];
 if (p->work.timers[0] == 0) {
     SpriteHandle_Destroy(p->work.handle[0]);
     p->Free();
 } else {
     float step, limit, alpha;
     alpha = p->work.fade.level;
     step = 0.05f;
     limit = 1.0f;
     p->work.fade.level = alpha + step;
     if (limit < p->work.fade.level)
         p->work.fade.level = limit;
     SpriteHandle_SetCornerAlpha(p->work.handle[0], (unsigned char)(int)(255.0f * p->work.fade.level));
     SpriteHandle_RecomputeCull(p->work.handle[0]);
 }
}

extern "C" void DrawEffect_FadeToBlackB_Tick(DrawEffect *p) {
 switch(p->state) {
 case DRAWEFFECT_STATE_SETUP: {
     ResCtrl r;
     r.Clear();
     r.mode = RESCTRL_TEV_COLOR;
     r.flag = 1;
     r.x = 320.0f;
     r.y = 240.0f;
     r.z = 1.0f;
     r.width = 640.0f;
     r.height = 480.0f;
     r.colors[0] = 0;
     r.colors[1] = 0;
     r.colors[2] = 0;
     r.colors[3] = 0;
     p->work.handle[0] = r.CreateHandle(0);
     p->work.fade.level = 0.0f;
     p->work.timers[0] = 22;
     ++p->state;
     break;
 }
 case DRAWEFFECT_STATE_RUN: break;
 }
 if(p->work.timers[0]) --p->work.timers[0];
 if (p->work.timers[0] == 0) {
     SpriteHandle_Destroy(p->work.handle[0]);
     p->Free();
 } else {
     float step, limit, alpha;
     alpha = p->work.fade.level;
     step = 0.05f;
     limit = 1.0f;
     p->work.fade.level = alpha + step;
     if (limit < p->work.fade.level)
         p->work.fade.level = limit;
     SpriteHandle_SetCornerAlpha(p->work.handle[0], (unsigned char)(int)(255.0f * p->work.fade.level));
     SpriteHandle_RecomputeCull(p->work.handle[0]);
 }
}
