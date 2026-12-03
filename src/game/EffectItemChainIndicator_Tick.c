/* EffectItemChainIndicator_Tick (0x800BF5B0): a chain of six ribbon
 * segments that trails a kart joint. The head effect (index 0) follows
 * the joint, spawns five child segments and, whenever it has moved far
 * enough, shifts every segment's pose one link down the chain; each
 * segment rebuilds its billboard matrix and the two end points the
 * ribbon renderer joins. Command 1 detaches the children, command 2
 * fades the chain out.
 */

#include "game/types/DrawEffect.h"
#include "game/types/KartDriver.h"
#include "game/types/Vec.h"

extern int g_gameMode;
extern int g_kartVariant;
extern int g_cupId;
extern const float EffectItemChainIndicator_Tick_rodata_8032A36C[];
extern const float lbl_806D51BC; /* 2.0 */
extern const float lbl_806D51C0; /* 0.0 */
extern const float lbl_806D51C4; /* 1.0 */
extern const float lbl_806D5208; /* 0.8 */
extern const float lbl_806D5230; /* -1.0 */
extern const float lbl_806D5270; /* 6.0 */
extern const float lbl_806D5284; /* 0.02 */
extern const float lbl_806D528C; /* 0.01 */
extern const float lbl_806D5374; /* 0.85 */

extern void TireSprite_Queue(void);
extern float *KartDriver_GetJointByIdx(void *kart, int idx);
extern void Mtx_TransposeToMtx44(float m[4][4], float *src);
extern void Mtx44_GetTranslation_ColMajor(Vec *out, float m[4][4]);
#ifdef __MWERKS__
extern char ItemObject_GetGroundTypeAt(Vec pos, float *y, void *n);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern char ItemObject_GetGroundTypeAt(Vec *, float *, void *);
static inline char ItemObject_GetGroundTypeAt_ByValue(Vec pos, float *y, void *n) { return ItemObject_GetGroundTypeAt(&pos, y, n); }
#define ItemObject_GetGroundTypeAt ItemObject_GetGroundTypeAt_ByValue
#endif
extern void Vec3_Copy(void *dst, const void *src);
extern unsigned char *DrawEffect_SpawnDirect(void *callback);
extern unsigned char *PcbSlot_GetByIndex(int idx);
extern float Vec3_DistanceSqrt(const Vec *a, const void *b);
extern void Vec3_Subtract_DestFirst(void *out, const void *a, const void *b);
extern float Vec3_ToPitch(const void *v);
extern float Vec3_ToYaw(const void *v);
extern float Vec3_Magnitude_Wrapper(const void *v);
#ifdef __MWERKS__
extern float Item_ProbeLateralGroundPitch(Vec pos, float yaw, float a, float b);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern float Item_ProbeLateralGroundPitch(Vec *, float, float, float);
static inline float Item_ProbeLateralGroundPitch_ByValue(Vec pos, float yaw, float a, float b) { return Item_ProbeLateralGroundPitch(&pos, yaw, a, b); }
#define Item_ProbeLateralGroundPitch Item_ProbeLateralGroundPitch_ByValue
#endif
extern void Matrix4_Identity(float m[4][4]);
extern void Matrix4_PreMultiplyTranslation(float x, float y, float z, float dst[4][4], float src[4][4]);
extern void Matrix4_PreMultiplyRotZ(float a, float dst[4][4], float src[4][4]);
extern void Matrix4_PreMultiplyRotX(float a, float dst[4][4], float src[4][4]);
extern void Matrix4_PreMultiplyRotY(float a, float dst[4][4], float src[4][4]);
#ifdef __MWERKS__
extern void Mtx44_Translate(float dst[4][4], float src[4][4], Vec t);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Mtx44_Translate(float dst[4][4], float src[4][4], Vec *);
static inline void Mtx44_Translate_ByValue(float dst[4][4], float src[4][4], Vec t) { Mtx44_Translate(dst, src, &t); }
#define Mtx44_Translate Mtx44_Translate_ByValue
#endif
extern void DbgScene_CopyMatrix3x4Transpose(void *dst, float src[4][4]);
extern void PSMTXMultVec(void *m, const Vec *src, Vec *dst);
extern void DrawEffect_Free(void *self);
extern unsigned char FinalLapCoinJump_CheckActiveForObject(void *kart);

void EffectItemChainIndicator_Tick(DrawEffect *self);

/* The chain's own view of the effect from 0xCC on (child = 0xDC,
 * kart = driver, type..color = flags[0..3]). */
typedef struct ChainData {
    unsigned char pad0[0x10];
    DrawEffect *child[5];    /* 0x10 */
    unsigned char pad24[0x2C];
    KartDriver *kart;        /* 0x50 */
    Vec prevPos;             /* 0x54 */
    unsigned char pad60[0x64];
    signed char type;        /* 0xC4 */
    signed char variant;     /* 0xC5 */
    signed char visCheck;    /* 0xC6 */
    unsigned char color;     /* 0xC7 */
} ChainData;

#define CHILD(c, i) ((c)->child[i])
#define KART(c) ((c)->kart)

static inline int Chain_GetColorIndex(KartDriver *kart)
{
    int ch;
    int v;

    if (kart == 0) {
        return -1;
    }
    ch = kart->slot;
    if (ch < 0 || ch > 3) {
        return -1;
    }
    if (g_gameMode == 2) {
        if ((unsigned int)((PcbSlot_GetByIndex(ch)[6] >> 1) & 3) < 2) {
            return -1;
        }
    } else if (g_kartVariant < 2) {
        return -1;
    } else if (g_cupId >= 9) {
        return -1;
    }
    v = kart->chara;
    if (v < 0 || v >= 15) {
        return -1;
    }
    return v;
}

static inline void Chain_BuildMatrix(DrawEffect *e, float m[4][4])
{
    if (e != 0) {
        Matrix4_Identity(m);
        Matrix4_PreMultiplyTranslation(lbl_806D51C0, lbl_806D51C0, lbl_806D5230, m, m);
        Matrix4_PreMultiplyRotZ(e->rot.z, m, m);
        Matrix4_PreMultiplyRotX(e->rot.x, m, m);
        Matrix4_PreMultiplyRotY(e->rot.y, m, m);
        Mtx44_Translate(m, m, e->pos);
        DbgScene_CopyMatrix3x4Transpose(e->slot.mtx, m);
    }
}

static inline void Chain_UpdateEnds(DrawEffect *e, Vec *ends, Vec *right)
{
    Vec v;

    if (e != 0) {
        v.z = lbl_806D51C0;
        v.y = lbl_806D51C0;
        v.x = -e->flags[3];
        PSMTXMultVec(e->slot.mtx, &v, &ends[0]);
        v.x = e->flags[3];
        PSMTXMultVec(e->slot.mtx, &v, right);
        e->slot.mtx[0][2] = ends[0].x;
        e->slot.mtx[1][2] = ends[0].y;
        e->slot.mtx[2][2] = ends[0].z;
        e->slot.mtx[0][3] = ends[1].x;
        e->slot.mtx[1][3] = ends[1].y;
        e->slot.mtx[2][3] = ends[1].z;
    }
}

static inline void Chain_Link(DrawEffect *cur, DrawEffect *prev)
{
    if (cur != 0 && prev != 0) {
        cur->slot.mtx[0][0] = prev->slot.mtx[0][3];
        cur->slot.mtx[1][0] = prev->slot.mtx[1][3];
        cur->slot.mtx[2][0] = prev->slot.mtx[2][3];
        cur->slot.mtx[0][1] = prev->slot.mtx[0][2];
        cur->slot.mtx[1][1] = prev->slot.mtx[1][2];
        cur->slot.mtx[2][1] = prev->slot.mtx[2][2];
    }
}

/* fakematch (permuter): sharing the caller's index keeps it in r29 while
 * the saved output pointer is initialized before the child cursor.
 * natural: a loop-local index with &ends[1] computed in Chain_UpdateEnds. */
static inline void Chain_UpdateChildren(ChainData *c, const Vec *pos, float matrix[4][4],
                                        Vec ends[2], int *index)
{
    Vec *right = &ends[1];
    for (*index = 0; *index < 5; ++*index) {
        if (CHILD(c, *index) != 0) {
            Vec3_Copy(&CHILD(c, *index)->slot.fixedPos, pos);
        }
        Chain_BuildMatrix(CHILD(c, *index), matrix);
        Chain_UpdateEnds(CHILD(c, *index), ends, right);
    }
}

static inline void Chain_RebuildHead(DrawEffect *self, float matrix[4][4], Vec ends[2])
{
    Chain_BuildMatrix(self, matrix);
    Chain_UpdateEnds(self, ends, &ends[1]);
}

void EffectItemChainIndicator_Tick(DrawEffect *self)
{
    ChainData *c = (ChainData *)&self->target;
    float m[4][4];
    float mc[4][4];
    float ms[4][4];
    Vec ec[2];
    Vec es[2];
    Vec pos;
    Vec d;
    int i;

    if (self->flags[0] == 0) {
        switch (self->variant) {
        case 0:
            Mtx_TransposeToMtx44(m, KartDriver_GetJointByIdx(KART(c), 6));
            break;
        case 1:
            Mtx_TransposeToMtx44(m, KartDriver_GetJointByIdx(KART(c), 7));
            break;
        case 2:
            Mtx_TransposeToMtx44(m, KartDriver_GetJointByIdx(KART(c), 4));
            break;
        case 3:
            Mtx_TransposeToMtx44(m, KartDriver_GetJointByIdx(KART(c), 5));
            break;
        }
        {
            float groundY;

            Mtx44_GetTranslation_ColMajor(&pos, m);
            if (ItemObject_GetGroundTypeAt(pos, &groundY, 0)) {
                pos.y = lbl_806D5374 + groundY;
            }
        }
    }

    switch (self->state) {
    case 0: {
        int idx;

        switch (c->variant) {
        case 1:
            self->slot.active = 0;
            break;
        case 3:
            self->slot.active = 2;
            break;
        case 2:
            self->slot.active = 4;
            break;
        default:
            self->slot.active = 0;
            break;
        }
        if (c->type == 5) {
            self->slot.active++;
        }
        self->slot.draw = (void (*)(VfxSlot *))TireSprite_Queue;
        self->slot.alpha = lbl_806D5208;
        self->slot.visible = 0;
        c->visCheck = 0;
        if (c->type == 0) {
            Vec3_Copy(&c->prevPos, &pos);
            for (i = 0; i < 5; i++) {
                CHILD(c, i) = (DrawEffect *)DrawEffect_SpawnDirect(EffectItemChainIndicator_Tick);
                if (CHILD(c, i) != 0) {
                    CHILD(c, i)->flags[0] = i + 1;
                    CHILD(c, i)->flags[1] = c->variant;
                    CHILD(c, i)->driver = KART(c);
                }
            }
        }
        idx = Chain_GetColorIndex(KART(c));
        if (idx < 0) {
            c->color = 2;
        } else {
            c->color = (int)EffectItemChainIndicator_Tick_rodata_8032A36C[idx];
        }
        self->state++;
    }
    case 1:
        if (c->type == 0) {
            if (lbl_806D5270 < Vec3_DistanceSqrt(&pos, &c->prevPos)) {
                for (i = 4; i >= 1; i--) {
                    DrawEffect *cur = CHILD(c, i);
                    if (cur != 0 && CHILD(c, i - 1) != 0) {
                        Vec3_Copy(&cur->pos, &CHILD(c, i - 1)->pos);
                        Vec3_Copy(&CHILD(c, i)->rot, &CHILD(c, i - 1)->rot);
                        CHILD(c, i)->scale = CHILD(c, i - 1)->scale;
                        CHILD(c, i)->flags[2] = CHILD(c, i - 1)->flags[2];
                    }
                }
                if (CHILD(c, 0) != 0) {
                    Vec3_Subtract_DestFirst(&d, &pos, &c->prevPos);
                    Vec3_Copy(&CHILD(c, 0)->pos, &pos);
                    CHILD(c, 0)->rot.x = Vec3_ToPitch(&d);
                    CHILD(c, 0)->rot.y = Vec3_ToYaw(&d);
                    CHILD(c, 0)->rot.z = Item_ProbeLateralGroundPitch(CHILD(c, 0)->pos,
                                                                         CHILD(c, 0)->rot.y, lbl_806D51BC,
                                                                         lbl_806D51C4);
                    CHILD(c, 0)->scale = Vec3_Magnitude_Wrapper(&d);
                    CHILD(c, 0)->flags[2] = 1;
                }
                Chain_UpdateChildren(c, &pos, mc, ec, &i);
                for (i = 4; i > 0; i--) {
                    Chain_Link(CHILD(c, i), CHILD(c, i - 1));
                    if (CHILD(c, i) != 0 && CHILD(c, i - 1) != 0) {
                        if (CHILD(c, i)->flags[2] == 0) {
                            CHILD(c, i - 1)->slot.active |= 1;
                        } else {
                            *(signed char *)&CHILD(c, i - 1)->slot.active &= ~1;  /* read as signed here (clrrwi) */
                        }
                    }
                }
                Vec3_Copy(&c->prevPos, &pos);
            }
            Vec3_Copy(&self->pos, &pos);
            Vec3_Subtract_DestFirst(&self->vel, &self->pos, &c->prevPos);
            self->scale = Vec3_Magnitude_Wrapper(&self->vel);
            self->rot.x = Vec3_ToPitch(&self->vel);
            self->rot.y = Vec3_ToYaw(&self->vel);
            self->rot.z = Item_ProbeLateralGroundPitch(self->pos, self->rot.y, lbl_806D51BC,
                                                         lbl_806D51C4);
            Chain_RebuildHead(self, ms, es);
            Chain_Link(CHILD(c, 0), self);
            Vec3_Copy(&self->slot.fixedPos, &pos);
        }
        if (self->finished == 1) {
            if (c->type == 0) {
                for (i = 0; i < 5; i++) {
                    if (CHILD(c, i) != 0) {
                        CHILD(c, i)->finished = 1;
                    }
                    CHILD(c, i) = 0;
                }
            }
            self->state++;
            return;
        }
        if (self->finished == 2) {
            self->slot.alpha -= lbl_806D5284;
            for (i = 0; i < 5; i++) {
                if (CHILD(c, i) != 0) {
                    CHILD(c, i)->slot.alpha = self->slot.alpha;
                }
            }
            if (self->slot.alpha < lbl_806D51C0) {
                for (i = 0; i < 5; i++) {
                    if (CHILD(c, i) != 0) {
                        DrawEffect_Free(CHILD(c, i));
                    }
                    CHILD(c, i) = 0;
                }
                DrawEffect_Free(self);
                return;
            }
        }
        break;
    case 2:
        self->slot.alpha -= lbl_806D528C;
        if (self->slot.alpha < lbl_806D51C0) {
            DrawEffect_Free(self);
            return;
        }
        break;
    }

    if (c->visCheck) {
        if (KART(c)->visible_238 == 0) {
            self->slot.visible = 0;
        } else if (FinalLapCoinJump_CheckActiveForObject(KART(c))) {
            self->slot.visible = 0;
        } else {
            self->slot.visible = 1;
        }
    }
}
