/*
 * clDNBress (dnBress.cpp), the dinosaur's fire breath on Waluigi Stadium (its
 * joint is named DNA_ef_ice_joint). When the race leader (or the player) comes
 * close, the dinosaur animation plays and breath particles are spawned through
 * pointer-to-member tables: white puffs that turn red, with one of two motions
 * picked by the reverse-course flag. The breath is drawn and heard only while
 * the player is inside g_dnBressPlayerAreaRect. Four smoke puffs rise from a
 * box beside it.
 *
 * One TU (docs/notes/rtti_classes.md, "clDNBress"): deferred code generation,
 * so the definitions are in reverse address order. Its .rodata starts with the
 * dinosaur and start gate animation data (clDNBress_anim.inc); the constructor
 * reaches its file names and strings off that section's base. The squared
 * radii, turn rates and the smoke box sizes are dynamically initialized
 * (the static initializer at 0x80227FA4 is the compiler's).
 */
/* A file setting: zero-initialised data stays in .sdata / .data where it is
 * written with an initialiser (without it this file's image changes). */
#pragma explicit_zero_data on
#include "game/DegToRad.h"
#include "game/SoundIds.h"
#include "game/RaceSound.h"
#include "game/MtxTranslationInline.h"
#include "game/KartItem.h"
#include "game/clNormal3D.h"
#include "game/types/clCarObject.h"
#include "game/GameIds.h"
#include "game/miyazakishare/DListUtil.h"
#include "game/types/HSD_RenderMode.h"
#include "game/types/pmf.h"

#include "game/types/operator_new.h"

#include "game/types/Vec.h"
#include "game/types/HSD_JObj.h"
#include "game/types/clMapAnimManager.h"
#include "game/types/KartDriver.h"
#include "game/types/GXChannel.h"
#include "game/types/BressParticle.h"
#include "game/types/clMapEffectParts.h"
#include "game/types/clDNBress.h"
#include "sysdolphin/baselib/debug.h"
#include "sysdolphin/baselib/jobj.h"
#include <dolphin/mtx.h>
#include "game/LUT_Trig.h"
#include "game/Debug.h"
#include "game/clGame.h"
#include "game/JObjInline.h"
#include "game/SafeDelete.h"

/* Whether (x, z) is inside the rectangle { minX, minZ, maxX, maxZ }. */
static bool InRect(float x, float z, const float *rect) {
    if (x < rect[0]) {
        return 0;
    }
    if (x > rect[2]) {
        return 0;
    }
    if (z < rect[1]) {
        return 0;
    }
    if (z > rect[3]) {
        return 0;
    }
    return 1;
}

#include "src/game/clDNBress_anim.inc"
/* After the animation tables: second in .sdata2, behind kYIA_waterfall_Names.
 * The wind-up frame (by type) at which the breath sound starts at the joint. */
extern "C" const int g_dnBressWindupSoundFrame[2] = {55, 10};

static const TrackGroup kDinoEMotions[3] = {
    { "DNA_dino_e.dat", kDNA_dino_e_Joints, 0, 0 },
    { "DNA_dino_er.dat", kDNA_dino_er_Joints, 0, 0 },
    { 0, 0, 0, 0 }
};
static const TrackGroup kStartGateMotions[2] = {
    { "DNA_startgate_a.dat", kDNA_startgate_a_Joints, 0, 0 },
    { 0, 0, 0, 0 }
};

extern "C" {
/* fakematch (hand): the smoke box sizes are read two points past each list
 * (probably meant `end[t] - start[t]`: the second row runs into the rectangle
 * and the next table). MWCC cannot move a read outside an object's known
 * bounds across the initializer's stores, and the original does move them:
 * it did not know the lists' sizes here. These block-scope declarations hide
 * the bounds; how the original was written is unknown.
 * Tried 12-23 (target initializer 340 bytes): file-scope `extern const
 * Vec x[];` with the two tables defined after the spread array 252 (the
 * initializer is compiled at the end of the file, where the sizes are known
 * again); the end points as Vec[2] with the rectangle as its own table
 * 252; start, end and rectangle as one struct 316; as one float array read
 * through a cast 348. 12-27: with the sizes visible every way to write
 * the read gives the same 252 (2D arrays, structs, casts, constant pointers and
 * references, helpers, class statics), Vec constructors and operators 312,
 * the spread array before the other tables 256.
 * 12-31: a read further than the object's size gets no alias entry unless the
 * object is an array of unknown size (Alias.c, make_alias), so no wording
 * helps while the sizes are known. 140 forms agree (a class with a
 * constructor that loops over the boxes or their components, one constructor
 * per box, pointers, references and copies): 125 lines at best. */
inline const Vec *SmokeStart() {
    extern const Vec g_dnBressSmokeOrigin[];
    return g_dnBressSmokeOrigin;
}
inline const Vec *SmokeEnd() {
    extern const float g_dnBressSmokeEnd[];
    return (const Vec *)g_dnBressSmokeEnd;
}

extern const int g_dnBressPhaseFrames[4][2] = {
    { 130, 60 },
    { 150, 160 },
    { 60, 50 },
    { 120, 120 }
};
extern const float g_dnBressSmokeColor[3] = {
    1.0f, 0.3f, 0.3f
};
extern const Vec g_dnBressBreathColor = {
    1.0f, 1.0f, 1.0f
};
extern const float g_dnBressPlayerAreaRect[10] = {
    2000.0f, -4200.0f, 5000.0f, -2000.0f, 0.6f, 0.75f, 0.6f, 70.0f,
    70.0f, 70.0f
};
extern const Vec g_dnBressSmokeOrigin[2] = {
    { 3670.0f, 150.0f, -3250.0f },
    { 3880.0f, 150.0f, -2846.0f }
};
extern const float g_dnBressSmokeEnd[10] = {
    3750.0f, 230.0f, -2971.0f, 4049.0f, 230.0f, -2800.0f, 3122.0f, 4412.0f,
    -3700.0f, -2390.0f
};

float g_dnBressTriggerDist0 = 1000.0f;
float g_dnBressTriggerDist1 = 1000.0f;
float g_dnBressTriggerDistSq[2] = {
    g_dnBressTriggerDist0 * g_dnBressTriggerDist0,
    g_dnBressTriggerDist1 * g_dnBressTriggerDist1
};
float g_dnBressRangeDist0 = 800.0f;
float g_dnBressRangeDist1 = 1300.0f;
float g_dnBressRangeDistSq[2] = {
    g_dnBressRangeDist0 * g_dnBressRangeDist0,
    g_dnBressRangeDist1 * g_dnBressRangeDist1
};
float g_dnBressAngleA0 = 45.0f;
float g_dnBressAngleA1 = 60.0f;
float g_dnBressAngleARad[2] = {
    -(DEG_TO_RAD(g_dnBressAngleA0)),
    -(DEG_TO_RAD(g_dnBressAngleA1))
};
float g_dnBressAngleB0 = 15.0f;
float g_dnBressAngleB1 = 135.0f;
float g_dnBressAngleBRad[2] = {
    -(DEG_TO_RAD(g_dnBressAngleB0)),
    -(DEG_TO_RAD(g_dnBressAngleB1))
};
float g_dnBressBreathDirX = 0.0f;
float g_dnBressBreathDirY = 0.0f;
float g_dnBressBreathDirZ = -1.0f;

Vec g_dnBressSmokeSpread[2] = {
    { SmokeEnd()[2].x - SmokeStart()[2].x, SmokeEnd()[2].y - SmokeStart()[2].y, SmokeEnd()[2].z - SmokeStart()[2].z },
    { SmokeEnd()[3].x - SmokeStart()[3].x, SmokeEnd()[3].y - SmokeStart()[3].y, SmokeEnd()[3].z - SmokeStart()[3].z }
};
}

/* The fire-breathing dinosaur of Waluigi Stadium's long course (none on the
 * short one); the reverse course has its own model and breath (SpawnFire1, the
 * forward course SpawnFire2). Both branches look up the same breath joint. */
clDNBress::clDNBress(HSD_JObj *) {
    type = 0;
    unusedC = 0;
    anim = 0;
    unusedModel14 = 0;
    fx = 0;
    joint = 0;
    unused20 = 0.0f;
    randIdx = 0;
    sePlaying = 0;
    cooldown = 0;
    state = STATE_WAIT_KART;
    phase = 0;
    timer = 0;
    unused54 = 0.0f;
    hidden = 0;
    breathFrame = 0;
    freeSlot = 0;
    DebugPrintf(" CreateMapEffect : clDNBress\n");
    model = 0;
    if (g_longRoundFlag == 0) {
        return;
    }
    if (g_reverseRoundFlag == 1) {
        type++;
    }
    anim = new clMapAnimManager;
    if (type == 0) {
        model = new clNormal3D("DNA_dino_e.dat", 0);
        anim->LoadGroup("DNA_dino_e.dat", 0, model, kDinoEMotions);
    } else {
        model = new clNormal3D("DNA_dino_er.dat", 0);
        anim->LoadGroup("DNA_dino_er.dat", 0, model, kDinoEMotions);
    }
    if (model) {
        model->SetAnimLoop();
    }
    if (model) {
        if (type == 0) {
            joint = model->ResolveJointByName("DNA_ef_ice_joint");
        } else {
            joint = model->ResolveJointByName("DNA_ef_ice_joint");
        }
    }
    if (joint == 0) {
        DebugPrintf("getJointError!! - dnBress.cpp Line:222\n");
        return;
    }
    fx = new clNormal3D("ef_dino_bress.dat", 1);
    if (fx) {
        fx->HideJObj(fx->GetRootJObj(), 4);
        JObjTree_SetPEPreset(fx->GetRootJObj(), PE_PRESET_ADD);
        HSD_JObjSetFlags(fx->GetRootJObj(), JOBJ_BILLBOARD);
    }
    for (int i = 0; i < 20; i++) {
        breath[i].active = 0;
        breath[i].c[0] = breath[i].c[1] = breath[i].c[2] = 1.0f;
    }
    for (int i = 0; i < 4; i++) {
        smoke[i].active = 0;
        smoke[i].delay = i * 12 + 45;
        smoke[i].c[0] = 1.0f;
        smoke[i].c[1] = smoke[i].c[2] = 0.6f;
    }
    pos.x = pos.y = pos.z = 0.0f;
    dir.x = dir.y = dir.z = 0.0f;
    unused58.x = unused58.y = unused58.z = 0.0f;
    if (type == 1) {
        spawn = PMF_OF(&clDNBress::SpawnFire1);
        upd = PMF_OF(&clDNBress::UpdFire1);
    } else {
        spawn = PMF_OF(&clDNBress::SpawnFire2);
        upd = PMF_OF(&clDNBress::UpdFire2);
    }
}

clDNBress::~clDNBress() {
    SoundMgr_Stop(SE_DINO_BREATH);
    SAFE_DELETE(anim);
    SAFE_DELETE(model);
    SAFE_DELETE(unusedModel14);
    SAFE_DELETE(fx);
    DebugPrintf(" DeleteMapEffect : clDNBress\n");
}

/* The breathing phase, four breath cycles long: new breath is spawned (and
 * heard, except in a linked game) only while the player is inside the area;
 * sePlaying doubles as that flag. */
void clDNBress::Breathe() {
    anim->Update();
    hidden = 1;
    KartDriver *k;
    if ((k = g_playerRenderObj) != 0) {
        float x = k->GetKartRootMtx()[0][3];
        float z = k->GetKartRootMtx()[2][3];
        if (InRect(x, z, g_dnBressPlayerAreaRect) == 1) {
            hidden = 0;
            if (!sePlaying) {
                if (g_gameMode != GAMEMODE_VS) {
                    SoundMgr_PlaySE(SE_DINO_BREATH);
                }
                sePlaying = 1;
            }
        } else if (sePlaying) {
            SoundMgr_Stop(SE_DINO_BREATH);
            sePlaying = 0;
        }
    }
    if (breathFrame < 0) {
        SoundMgr_Stop(SE_DINO_BREATH);
        sePlaying = 0;
    }
    if (sePlaying == 1) {
        dir.x = g_dnBressBreathDirX;
        dir.y = g_dnBressBreathDirY;
        dir.z = g_dnBressBreathDirZ;
        HSD_JObj *jobj = joint;
        HSD_JObjSetupMatrix(jobj);
        float(*m)[4] = jobj->mtx;
        PSMTXMultVecSR(m, &dir, &dir);
        Mtx_GetTranslation(&pos, m);
        SoundMgr_SetPos(SE_DINO_BREATH, &pos);
    }
    Tick();
    if (cooldown == 0 && sePlaying == 1) {
        PMF_CALL(this, spawn)();
    }
    if (cooldown != 0) {
        cooldown--;
    }
    if (++breathFrame >= g_dnBressPhaseFrames[1][type]) {
        anim->SeekMapAnims(0, g_dnBressPhaseFrames[0][type]);
        breathFrame = 0;
    }
    if (++timer >= g_dnBressPhaseFrames[1][type] * 4) {
        unused20 = 0.0f;
        breathFrame = 0;
        timer = 0;
        sePlaying = 0;
        state = STATE_RECOVER;
        anim->SeekMapAnims(0, g_dnBressPhaseFrames[1][type] + g_dnBressPhaseFrames[0][type]);
        SoundMgr_Stop(SE_DINO_BREATH);
    }
}

/* Forward course: a breath puff thrown out and down from the mouth, spread
 * sideways by a random angle; every 4 frames. */
void clDNBress::SpawnFire2() {
    BressParticle *p = freeSlot;
    if (p == 0) {
        return;
    }
    p->v.x = dir.x;
    freeSlot->v.y = 3.0f * dir.y;
    freeSlot->v.z = dir.z;
    freeSlot->pos.x = pos.x;
    freeSlot->pos.y = pos.y;
    freeSlot->pos.z = pos.z;
    freeSlot->scale = 3.0f;
    freeSlot->alpha = 1.0f;
    freeSlot->speed = 0.4f * g_randTable48[randIdx] + 1.2f;
    freeSlot->grow = 0.1f * g_randTable48[randIdx] + 0.1f;
    freeSlot->active = 1;
    *(Vec *)freeSlot->c = g_dnBressBreathColor;
    float a = DEG_TO_RAD(180.0f) * g_randTable48[randIdx] - DEG_TO_RAD(90.0f);
    freeSlot->dvx = dir.x * LUTTrig_SinRad(a);
    freeSlot->dvz = dir.z * LUTTrig_CosRad(a);
    freeSlot->dvy = -0.015f;
    if (++randIdx >= 48) {
        randIdx = 0;
    }
    cooldown = 4;
    freeSlot = 0;
}

/* Arcs down, slows, and turns from the breath colour to red as it fades. */
void clDNBress::UpdFire2(BressParticle *p) {
    if (p == 0) {
        return;
    }
    p->pos.x += p->v.x * p->speed;
    p->pos.y += p->v.y * p->speed;
    p->pos.z += p->v.z * p->speed;
    p->scale += p->grow;
    p->v.y += p->dvy;
    if (p->v.y > 0.05f) {
        p->dvy = 0.0f;
    } else if (p->v.y > -0.15f) {
        p->speed -= 0.06f;
        p->v.x *= 0.93f;
        p->v.z *= 0.93f;
        p->c[1] = p->c[2] -= 0.03f;
    } else if (p->v.y > -0.3f) {
        p->v.x *= 0.93f;
        p->v.z *= 0.93f;
        p->c[1] = p->c[2] -= 0.02f;
    }
    p->v.x += p->dvx;
    p->v.z += p->dvz;
    p->c[1] = p->c[2] -= 0.008f;
    p->speed -= 0.04f;
    if (p->speed <= 0.1f) {
        p->speed = 0.1f;
    }
    p->alpha -= 0.02f;
}

/* Reverse course: a bigger puff, drifting sideways at random and pushed up. */
void clDNBress::SpawnFire1() {
    BressParticle *p = freeSlot;
    if (p == 0) {
        return;
    }
    p->v.x = dir.x;
    freeSlot->v.y = 3.6f * dir.y;
    freeSlot->v.z = dir.z;
    freeSlot->pos.x = pos.x;
    freeSlot->pos.y = pos.y;
    freeSlot->pos.z = pos.z;
    freeSlot->scale = 5.0f;
    freeSlot->alpha = 1.0f;
    freeSlot->speed = 0.4f * g_randTable48[randIdx] + 1.3f;
    freeSlot->grow = 0.1f * g_randTable48[randIdx] + 0.1f;
    freeSlot->active = 1;
    *(Vec *)freeSlot->c = g_dnBressBreathColor;
    freeSlot->dvx = dir.x * g_randTable48[randIdx];
    if (++randIdx >= 48) {
        randIdx = 0;
    }
    freeSlot->dvz = dir.z * g_randTable48[randIdx];
    freeSlot->dvy = 0.15f;
    if (++randIdx >= 48) {
        randIdx = 0;
    }
    cooldown = 4;
    freeSlot = 0;
}

/* Rises faster and faster, slows sideways, reddens and fades. */
void clDNBress::UpdFire1(BressParticle *p) {
    if (p == 0) {
        return;
    }
    p->pos.x += p->v.x * p->speed;
    p->pos.y += p->v.y * p->speed;
    p->pos.z += p->v.z * p->speed;
    p->scale += p->grow;
    p->v.y += p->dvy;
    if (p->v.y > 0.1f) {
        p->v.x *= 0.96f;
        p->v.z *= 0.96f;
        p->v.y += 0.08f;
        p->c[1] = p->c[2] -= 0.03f;
    } else if (p->v.y > -0.1f) {
        p->v.x *= 0.95f;
        p->v.z *= 0.95f;
        p->c[1] = p->c[2] -= 0.02f;
        p->dvy *= 1.02f;
    }
    p->v.x += p->dvx;
    p->v.z += p->dvz;
    p->c[1] = p->c[2] -= 0.005f;
    p->speed -= 0.05f;
    if (p->speed <= 0.1f) {
        p->speed = 0.1f;
    }
    p->alpha -= 0.02f;
}

/* Moves the 20 breath particles (remembering a free one for the next spawn)
 * and, outside linked games, the four smoke puffs, which rise, grow and fade
 * and start again after their delay. */
void clDNBress::Tick() {
    for (int i = 0; i < 20; i++) {
        if (!breath[i].active) {
            freeSlot = &breath[i];
        } else {
            PMF_CALL(this, upd)(&breath[i]);
            if (breath[i].alpha <= 0.0f) {
                breath[i].active = 0;
            }
        }
    }
    if (g_gameMode == GAMEMODE_VS) {
        return;
    }
    for (int i = 0; i < 4; i++) {
        BressParticle *p = &smoke[i];
        if (p->active == 1) {
            p->pos.y += p->v.y * p->speed;
            p->scale += p->grow;
            p->speed -= 0.01f;
            p->alpha -= 0.01f;
            p->c[1] = p->c[2] += 0.01f;
            if (p->alpha < 0.0f) {
                p->active = 0;
            }
        } else if (p->delay > 0) {
            p->delay--;
        } else {
            p->v.y = 0.4f * g_randTable48[randIdx] + 0.7f;
            p->pos.x = g_dnBressSmokeSpread[type].x * g_randTable48[randIdx] + g_dnBressSmokeOrigin[type].x;
            if (++randIdx >= 48) {
                randIdx = 0;
            }
            p->pos.y = g_dnBressSmokeOrigin[type].y;
            p->pos.z = g_dnBressSmokeSpread[type].z * g_randTable48[randIdx] + g_dnBressSmokeOrigin[type].z;
            p->scale = 3.0f;
            p->alpha = 0.5f;
            p->speed = 0.5f * g_randTable48[randIdx] + 1.0f;
            p->grow = 0.1f * g_randTable48[randIdx] + 0.3f;
            p->active = 1;
            p->c[0] = g_dnBressSmokeColor[0];
            p->c[1] = g_dnBressSmokeColor[1];
            p->c[2] = g_dnBressSmokeColor[2];
            if (++randIdx >= 48) {
                randIdx = 0;
            }
        }
    }
}

/* The kart in first place, 0 if none. */
static KartDriver *FindLeaderKart() {
    KartDriver *kart = 0;
    for (int i = 0; i < 8; i++) {
        KartDriver *k = RaceSlot_GetDriverPtr(i);
        if (k && k->rank == 0) {
            kart = k;
            break;
        }
    }
    return kart;
}

/* STATE_WAIT_KART until the leader (or the player) is within the trigger
 * distance, then WINDUP (roar at its sound frame), BREATHE, RECOVER, REST, and
 * again from WINDUP. */
void clDNBress::Update() {
    if (model == 0 || fx == 0) {
        return;
    }
    switch (state) {
    case STATE_WAIT_KART: {
        KartDriver *kart = FindLeaderKart();
        if (kart == 0 && GetPlayerCarObject()) {
            kart = (GetPlayerCarObject())->GetDriver();
        }
        if (kart) {
            Vec d;
            HSD_JObjGetTranslation(model->GetFirstChildJObj(0), &d);
            d.x = kart->GetKartRootMtx()[0][3] - d.x;
            d.y = 0.0f;
            d.z = kart->GetKartRootMtx()[2][3] - d.z;
            if (PSVECSquareMag(&d) < g_dnBressTriggerDistSq[type]) {
                state = STATE_WINDUP;
            }
        }
        break;
    }
    case STATE_WINDUP:
        anim->Update();
        Tick();
        if (timer == 0) {
            timer = 0;
            phase = 0;
            model->SetAnimLoop();
            anim->SeekMapAnims(0, 0);
        } else if (timer == g_dnBressWindupSoundFrame[type]) {
            HSD_JObj *jobj = joint;
            HSD_JObjSetupMatrix(jobj);
            Mtx_GetTranslation(&pos, jobj->mtx);
            if (g_gameMode != GAMEMODE_VS) {
                SoundMgr_PlaySE(SE_DINO_WINDUP);
                SoundMgr_SetPos(SE_DINO_WINDUP, &pos);
                SoundMgr_SetVolumeScale(SE_DINO_WINDUP, 0.9f);
            }
        } else if (timer >= g_dnBressPhaseFrames[0][type]) {
            state = STATE_BREATHE;
            phase = 1;
            timer = 0;
            anim->SeekMapAnims(0, g_dnBressPhaseFrames[0][type]);
            break;
        }
        timer++;
        break;
    case STATE_BREATHE:
        Breathe();
        break;
    case STATE_RECOVER:
        anim->Update();
        Tick();
        if (timer == 0) {
            phase = 2;
        } else if (timer >= g_dnBressPhaseFrames[2][type]) {
            state = STATE_REST;
            timer = 0;
            break;
        }
        timer++;
        break;
    case STATE_REST:
        Tick();
        if (timer != 0 && timer >= g_dnBressPhaseFrames[3][type]) {
            state = STATE_WINDUP;
            timer = 0;
            break;
        }
        timer++;
        break;
    case STATE_OFF:
        break;
    }
    model->DriveAnimMatrix();
}

/* Draws the dinosaur, then its 20 breath puffs and, outside versus, its 4
 * smoke puffs as copies of the effect model in their own colour and alpha.
 * Its position is read and never used. */
void clDNBress::Draw() {
    Mtx m;

    if (model == 0) {
        return;
    }
    if (hidden == 1) {
        return;
    }
    Vec pos;
    HSD_JObjGetTranslation(model->GetFirstChildJObj(0), &pos);
    model->RenderJObjTree(7);
    if (fx == 0) {
        return;
    }
    GXChannel ch(fx->GetRootJObj(), HSD_JObjGetDObj(fx->GetRootJObj()), RENDER_XLU, 1);
    for (int i = 0; i < 20; i++) {
        if (breath[i].active) {
            PSMTXScale(m, breath[i].scale, breath[i].scale, breath[i].scale);
            Mtx_SetTranslation(m, breath[i].pos);
            fx->SetColorRGBA(0, breath[i].c[0], breath[i].c[1], breath[i].c[2], breath[i].alpha);
            ch.PushTransform(m);
        }
    }
    if (g_gameMode == GAMEMODE_VS) {
        return;
    }
    for (int i = 0; i < 4; i++) {
        if (smoke[i].active == 1) {
            PSMTXScale(m, smoke[i].scale, smoke[i].scale, smoke[i].scale);
            Mtx_SetTranslation(m, smoke[i].pos);
            fx->SetColorRGBA(0, smoke[i].c[0], smoke[i].c[1], smoke[i].c[2], smoke[i].alpha);
            ch.PushTransform(m);
        }
    }
}
