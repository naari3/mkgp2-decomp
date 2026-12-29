/*
 * 0x8016DA30..0x8016E1C0: CastleDebris, the four castle pieces of the Bowser
 * challenge (KP_challenge_ashi.dat, joints KP_castle_hontaiNN). A shell that
 * lands near one (clCGameKP calls TriggerNear) hides the piece and throws
 * its fragments (KP_castle_hahen_NN_MM) out at random; they fall and splash
 * into the lava (clLavaSplash) below y -110. CountActive and AllActive tell
 * the challenge how many pieces are broken. The TU owns .rodata
 * 0x8036D690..0x8036D728 (spawn table and names), which CW addresses
 * through one hoisted base.
 */

#include "game/miyazakishare/DListUtil.h"
#include "game/types/Vec.h"

#include "game/types/HSD_JObj.h"
#include "game/types/clNormal3D.h"
#include "game/types/clLavaSplash.h"
#include "game/types/CastleDebris.h"
#include <dolphin/mtx.h>
#include "sysdolphin/baselib/jobj.h"
#include "game/types/operator_new.h"
#include "game/JObjInline.h"
#include "libc/stdio.h"

struct Debris {
    HSD_JObj *jobj;
    unsigned char alive;
    char pad05[0x3];
    Vec vel;
    char pad14[0xC];
};

struct DebrisGroup {
    HSD_JObj *root;
    unsigned char active;
    char pad05[0x3];
    Debris *items;
};

struct DebrisSpawn {
    int count;
    Vec pos;
};

#include "game/clNormal3D.h"

/* Castle pieces (KP_castle_hontai01..04_joint), one group each. */
enum { DEBRIS_GROUPS = 4 };
static const DebrisSpawn sDebrisSpawn[DEBRIS_GROUPS] = {
    {13, {-43.5f, -55.0f, -4.0f}},
    {11, {40.0f, -55.0f, -5.5f}},
    {10, {68.5f, -55.0f, 72.0f}},
    {9, {-70.5f, -55.0f, 70.5f}},
};

CastleDebris::CastleDebris() {
    char name[0x100];

    model = new clNormal3D("KP_challenge_ashi.dat", 0);
    groups = new DebrisGroup[DEBRIS_GROUPS];
    for (unsigned int g = 0; g < DEBRIS_GROUPS; g++) {
        sprintf(name, "KP_castle_hontai%02d_joint", g + 1);
        groups[g].root = model->ResolveJointByName(name);
        groups[g].active = 0;
        groups[g].items = new Debris[sDebrisSpawn[g].count];
        for (int i = 0; i < sDebrisSpawn[g].count; i++) {
            sprintf(name, "KP_castle_hahen_%02d_%02d_joint", g + 1, i);
            groups[g].items[i].jobj = model->ResolveJointByName(name);
            HSD_JObjSetFlags(groups[g].items[i].jobj, JOBJ_HIDDEN);
        }
    }
    splash = new clLavaSplash();
    randIdx = 0;
}

CastleDebris::~CastleDebris() {
    for (unsigned int g = 0; g < DEBRIS_GROUPS; g++) {
        delete[] groups[g].items;
    }
    delete[] groups;
    delete model;
    delete splash;
}

unsigned char CastleDebris::AllActive() {
    for (unsigned int g = 0; g < DEBRIS_GROUPS; g++) {
        if (groups[g].active == 0) {
            return 0;
        }
    }
    return 1;
}

int CastleDebris::CountActive() {
    int n = 0;

    for (unsigned int g = 0; g < DEBRIS_GROUPS; g++) {
        if (groups[g].active == 1) {
            n++;
        }
    }
    return n;
}

float CastleDebris::Rand() {
    if (++randIdx >= 64) {
        randIdx = 0;
    }
    return g_randTable64[randIdx];
}

/* Bursts the first resting debris group whose spawn point is within
 * radius + 10 of at (on the ground plane): hides the group as a whole, shows
 * its pieces and throws them out at random. Returns the group, -1 when none
 * is near. */
int CastleDebris::TriggerNear(Vec *at, float radius) {
    Vec d;

    float range = 10.0f + radius;
    range *= range;
    for (unsigned int g = 0; g < DEBRIS_GROUPS; g++) {
        if (!groups[g].active) {
            PSVECSubtract(at, &sDebrisSpawn[g].pos, &d);
            d.y = 0.0f;
            if (PSVECSquareMag(&d) < range) {
                HSD_JObjSetFlagsAll(groups[g].root, JOBJ_HIDDEN);
                for (int i = 0; i < sDebrisSpawn[g].count; i++) {
                    HSD_JObjClearFlags(groups[g].items[i].jobj, JOBJ_HIDDEN);
                    groups[g].items[i].alive = 1;
                    float angle = 360.0f * Rand();
                    float speed = 5.0f * Rand();
                    groups[g].items[i].vel.x = speed * LUT_Sin12Bit(angle);
                    groups[g].items[i].vel.y = speed * LUT_Sin12Bit(90.0f * Rand());
                    groups[g].items[i].vel.z = speed * LUT_CosineDeg(angle);
                }
                groups[g].active = 1;
                return g;
            }
        }
    }
    return -1;
}

/* Lets each live piece of the castle fall (gravity 0.2 a frame, at most
 * 10); below -110 it splashes into the lava and hides. */
void CastleDebris::Update() {
    Vec pos;

    for (unsigned int g = 0; g < DEBRIS_GROUPS; g++) {
        if (groups[g].active) {
            for (int i = 0; i < sDebrisSpawn[g].count; i++) {
                if (groups[g].items[i].alive) {
                    HSD_JObjGetTranslation(groups[g].items[i].jobj, &pos);
                    if (groups[g].items[i].vel.y > -10.0f) {
                        groups[g].items[i].vel.y -= 0.2f;
                    }
                    PSVECAdd(&pos, &groups[g].items[i].vel, &pos);
                    HSD_JObjSetTranslate(groups[g].items[i].jobj, &pos);
                    if (pos.y < -110.0f) {
                        splash->Spawn(pos.x, pos.y, pos.z, 2.5f);
                        HSD_JObjSetFlags(groups[g].items[i].jobj, JOBJ_HIDDEN);
                        groups[g].items[i].alive = 0;
                    }
                }
            }
        }
    }
    splash->Update();
}

void CastleDebris::Draw() {
    model->RenderJObjTree(7);
    splash->Draw();
}
