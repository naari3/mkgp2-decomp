/* clKPTrap (0x801706C8..0x80170EE0): the walls that spring up on the
 * Bowser cup's course (KP_jkabe.dat). Each waits until a kart still racing
 * enters its trigger zone; once Kamek's spell (MapEffectFA) is cast, its faces
 * join the special face mesh (they become solid) and it grows up with an
 * overshoot. Draw, update, destructor and constructor: deferred code
 * generation emits the definitions in reverse source order. */
#include "game/types/clPlaneHitManager.h"
#include "game/miyazakishare/DListUtil.h"
#include "game/types/clKPTrap.h"
#include "game/singleton.h"

extern "C" {
extern int g_longRoundFlag, g_reverseRoundFlag;
#include "game/Debug.h"
/* a sysdolphin helper no header in include/ declares */
int HSD_GetNbBits(unsigned int);
#include "game/types/operator_new.h"
/* SDK, C library and runtime prototypes: this unit cannot include the dolphin
 * or MSL headers (they clash with the game's Vec/Mtx types or are not on its
 * include path), and no shared game header declares these. */
int sprintf(char *, const char *, ...);
#include "game/clNormal3D.h"
#include "sysdolphin/baselib/jobj.h"
/* SDK and C library prototypes; see the note above */
void __assert(const char *, int, const char *);
}

/* Original constant pool. Named arrays precede the compiler RTTI strings;
 * the deferred destructor and constructor supply the following literals. */
#include "game/speed_curves.h"
/* Never read: the names of a first version of the trap. The compiler drops the
 * table and leaves the strings. */
static const char *sOldJointNames[3] = {
    "_jkabe_A_joint", "_kabe_atari_A_joint", "_kabe_hani_A_joint",
};

static inline HSD_PObj *GetPObj(HSD_DObj *d) {
    if (d) {
        return d->pobj;
    }
    return 0;
}
static inline HSD_PObj *GetJointPObj(HSD_JObj *j) {
    return GetPObj(HSD_JObjGetDObj(j));
}
static inline Vec *GetPosition(HSD_JObj *j) {
    if (!j) {
        __assert("jobj.h", 0x3E4, "jobj");
    }
    return &j->translate;
}

extern "C" {
#include "game/RaceClock.h"
#include "game/clGame.h"
#include "game/KartItem.h"
#include "game/clPlaneHitManager.h"
}
#include "game/JObjNav.h"


#include "game/JObjMtxDirty.h"

static inline void HSD_JObjSetScaleY(HSD_JObj *jobj, float y) {
    if (jobj == 0) {
        __assert("jobj.h", 0x333, "jobj");
    }
    jobj->scale.y = y;
    if (!(jobj->flags & JOBJ_MTX_INDEPEND_SRT) && jobj != 0) {
        JObj_SetMtxDirtyAsserted(jobj);
    }
}

/* Sets up the walls the round uses (by number: 1, 2, 4 on the short round,
 * 2, 4, 8 reversed; 1, 3, 5, 6, 7 on the long round, 3, 5, 6, 7, 8
 * reversed): the trigger zone from the first quad of its "hani" joint, the
 * faces it adds when it rises from its "atari" joint, and a Kamek
 * (MapEffectFA) at the wall. A wall missing a joint is skipped. */
clKPTrap::clKPTrap() {
    int bit;
    unsigned int mask;
    int used;
    DebugPrintf(" CreateMapEffect : clKPTrap\n");
    model = 0;
    entries = 0;
    count = 0;
    model = new clNormal3D("KP_jkabe.dat", 0);
    if (!model) {
        return;
    }
    if (g_longRoundFlag == 0) {
        if (g_reverseRoundFlag == 0) {
            mask = 0x16;
        } else {
            mask = 0x114;
        }
    } else {
        if (g_reverseRoundFlag == 0) {
            mask = 0xEA;
        } else {
            mask = 0x1E8;
        }
    }
    count = HSD_GetNbBits(mask);
    if (count == 0) {
        return;
    }
    used = 0;
    entries = new GrowEntry[count];
    /* The clear loop shares `bit` with the bit loop below: only a multi-def
     * counter keeps `li r29,0; mr r30,r29` for the entry offset
     * (regalloc_patterns 73). */
    for (bit = 0; bit < count; bit++) {
        entries[bit].jobj = 0;
        entries[bit].faces = 0;
        entries[bit].faceCount = 0;
        entries[bit].trigger = 0;
        entries[bit].state = GROW_WAIT;
        entries[bit].t = 0.0f;
        entries[bit].scale = 0.0f;
        entries[bit].sub = 0;
    }
    for (bit = 0; bit < 32; bit++) {
        if (mask & (1 << bit)) {
            GrowEntry *e = &entries[used];
            char name[32];
            sprintf(name, "KP_castle_jkabe_%02d_atari_joint", bit);
            HSD_JObj *a = model->ResolveJointByName(name);
            sprintf(name, "KP_castle_jkabe_%02d_hani_joint", bit);
            HSD_JObj *b = model->ResolveJointByName(name);
            sprintf(name, "KP_castle_jkabe_%02d_joint", bit);
            e->jobj = model->ResolveJointByName(name);
            if (!e->jobj || !a || !b) {
                continue;
            }
            DListQuadInfo face;
            if (DList_GetWorldQuads(b, GetJointPObj(b), &face, 1)) {
                e->trigger = new ZoneVolume((const ZoneSrc *)&face, 1);
            }
            HSD_PObj *pobj = GetJointPObj(a);
            e->faceCount = DList_CountFaces(pobj);
            if (e->faceCount) {
                e->faces = new SpecialFaceSource[e->faceCount];
                int n = DList_GetWorldFaces(a, pobj, e->faces, e->faceCount);
                if (n < e->faceCount) {
                    e->faceCount = n;
                }
            }
            /* The target copies the joint position into a stack Vec member by
             * member (lfs/stfs) and keeps it in memory across the MapEffectFA
             * allocation; a plain struct copy uses lwz/stw instead. */
            Vec *pp = GetPosition(e->jobj);
            Vec pos;
            Vec *ppos = &pos;
            ppos->x = pp->x;
            ppos->y = pp->y;
            ppos->z = pp->z;
            e->sub = new MapEffectFA;
            e->sub->position = *ppos;
            e->sub->radius = 2.0f;
            if (++used >= count) {
                break;
            }
        }
    }
}

clKPTrap::~clKPTrap() {
    int i;

    if (model) {
        delete model;
    }
    if (entries) {
        for (i = 0; i < count; i++) {
            if (entries[i].faces) {
                delete[] entries[i].faces;
                entries[i].faces = 0;
                entries[i].faceCount = 0;
            }
            if (entries[i].trigger) {
                delete entries[i].trigger;
                entries[i].trigger = 0;
            }
            if (entries[i].sub) {
                delete entries[i].sub;
                entries[i].sub = 0;
            }
        }
        delete[] entries;
    }
    DebugPrintf(" DeleteMapEffect : clKPTrap\n");
}

/* A waiting wall arms its spell when a kart that has not finished is in
 * its trigger zone. When the spell lets go, its faces join the special
 * face mesh and it grows in 20 frames: up to 1.5 times its height over the
 * first 15 on a sine, then back to its full height. */
void clKPTrap::Update() {
    int i;
    GrowEntry *e;

    for (i = 0; i < count; i++) {
        e = &entries[i];
        if (e->state == GROW_WAIT && e->trigger) {
            int k;
            for (k = 0; k < 8; k++) {
                KartDriver *kart = RaceSlot_GetDriverPtr(k);
                if (kart && kart->lap < g_totalLaps) {
                    Vec p;
                    p.x = kart->GetKartRootMtx()[0][3];
                    p.y = kart->GetKartRootMtx()[1][3];
                    p.z = kart->GetKartRootMtx()[2][3];
                    if (e->trigger->Contains(&p)) {
                        e->state = GROW_TRIGGERED;
                        e->sub->active = 1;
                        break;
                    }
                }
            }
        }
        e->sub->Update();
        switch (e->state) {
        case GROW_TRIGGERED: {
            unsigned char done = e->sub->released;
            e->sub->released = 0;
            if (done) {
                clPlaneHitManager *mesh;
                int f;
                e->state = GROW_GROWING;
                mesh = teSingleton<clPlaneHitManager>::GetInstance();
                for (f = 0; f < e->faceCount; f++) {
                    mesh->AddFace(&e->faces[f]);
                }
            }
            break;
        }
        case GROW_GROWING:
            e->t += 0.05f;
            if (e->t < 1.0f) {
                if (e->t <= 0.75f) {
                    e->scale = 1.5f * LUT_Sin12Bit(120.0f * e->t);
                } else {
                    e->scale = 0.5f * LUT_Sin12Bit(360.0f * (e->t - 0.75f) + 90.0f) + 1.0f;
                }
            } else {
                e->state = GROW_UP;
                e->t = 0.0f;
                e->scale = 1.0f;
            }
            break;
        }
    }
}

void clKPTrap::Draw() {
    int i;
    GrowEntry *e;
    HSD_JObj *jobj;

    for (i = 0; i < count; i++) {
        e = &entries[i];

        if (e->state >= GROW_GROWING) {
            for (jobj = HSD_JObjGetChild(e->jobj); jobj != 0; jobj = HSD_JObjGetNext(jobj)) {
                HSD_JObjSetScaleY(jobj, e->scale);
            }
            HSD_JObjDispAll(e->jobj, 0, 7, 0);
        }
        e->sub->Draw();
    }
}
