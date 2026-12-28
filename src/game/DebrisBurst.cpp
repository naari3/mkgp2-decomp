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

#include "game/types/clNormal3D.h"

#include "game/types/clLavaSplash.h"

#include "game/types/CastleDebris.h"

extern "C" {
/* SDK, C library and runtime prototypes: this unit cannot include the dolphin
 * or MSL headers (they clash with the game's Vec/Mtx types or are not on its
 * include path), and no shared game header declares these. */
void __assert(char *, int, char *);
#include "game/clNormal3D.h"
#include "game/types/mtx_fns.h"
#include "sysdolphin/baselib/jobj.h"
#include "game/types/operator_new.h"
/* SDK and C library prototypes; see the note above */
int sprintf(char *, const char *, ...);
}

/* Castle pieces (KP_castle_hontai01..04_joint), one group each. */
enum { DEBRIS_GROUPS = 4 };
static const DebrisSpawn sDebrisSpawn[DEBRIS_GROUPS] = {
    {13, {-43.5f, -55.0f, -4.0f}},
    {11, {40.0f, -55.0f, -5.5f}},
    {10, {68.5f, -55.0f, 72.0f}},
    {9, {-70.5f, -55.0f, 70.5f}},
};

#include "game/JObjInline.h"

CastleDebris::CastleDebris() {
    unsigned int g;
    int i;
    char name[0x100];

    model = new clNormal3D("KP_challenge_ashi.dat", 0);
    groups = new DebrisGroup[DEBRIS_GROUPS];
    for (g = 0; g < DEBRIS_GROUPS; g++) {
        sprintf(name, "KP_castle_hontai%02d_joint", g + 1);
        groups[g].root = model->ResolveJointByName(name);
        groups[g].active = 0;
        groups[g].items = new Debris[sDebrisSpawn[g].count];
        for (i = 0; i < sDebrisSpawn[g].count; i++) {
            sprintf(name, "KP_castle_hahen_%02d_%02d_joint", g + 1, i);
            groups[g].items[i].jobj = model->ResolveJointByName(name);
            HSD_JObjSetFlags(groups[g].items[i].jobj, JOBJ_HIDDEN);
        }
    }
    splash = new clLavaSplash();
    randIdx = 0;
}

CastleDebris::~CastleDebris() {
    unsigned int g;

    for (g = 0; g < DEBRIS_GROUPS; g++) {
        delete[] groups[g].items;
    }
    delete[] groups;
    delete model;
    delete splash;
}

unsigned char CastleDebris::AllActive() {
    unsigned int g;

    for (g = 0; g < DEBRIS_GROUPS; g++) {
        if (this->groups[g].active == 0) {
            return 0;
        }
    }
    return 1;
}

int CastleDebris::CountActive() {
    int n = 0;
    unsigned int g;

    for (g = 0; g < DEBRIS_GROUPS; g++) {
        if (this->groups[g].active == 1) {
            n++;
        }
    }
    return n;
}

static inline float DebrisBurst_Rand(CastleDebris *self) {
    if (++self->randIdx >= 64) {
        self->randIdx = 0;
    }
    return g_randTable64[self->randIdx];
}

/* Bursts the first resting debris group whose spawn point is within radius +
 * 10 of at (on the ground plane): hides the whole wall, shows its pieces and
 * throws them at random up and out. Returns the group, -1 when none is near.
 * */
int CastleDebris::TriggerNear(Vec *at, float radius) {
    unsigned int g;
    int i;
    float range;
    Vec d;

    range = 10.0f + radius;
    range = range * range;
    for (g = 0; g < DEBRIS_GROUPS; g++) {
        if (!this->groups[g].active) {
            PSVECSubtract(at, &sDebrisSpawn[g].pos, &d);
            d.y = 0.0f;
            if (PSVECSquareMag(&d) < range) {
                HSD_JObjSetFlagsAll(this->groups[g].root, JOBJ_HIDDEN);
                for (i = 0; i < sDebrisSpawn[g].count; i++) {
                    HSD_JObjClearFlags(this->groups[g].items[i].jobj, JOBJ_HIDDEN);
                    this->groups[g].items[i].alive = 1;
                    float angle = 360.0f * DebrisBurst_Rand(this);
                    float speed = 5.0f * DebrisBurst_Rand(this);
                    this->groups[g].items[i].vel.x = speed * LUT_Sin12Bit(angle);
                    this->groups[g].items[i].vel.y = speed * LUT_Sin12Bit(90.0f * DebrisBurst_Rand(this));
                    this->groups[g].items[i].vel.z = speed * LUT_CosineDeg(angle);
                }
                this->groups[g].active = 1;
                return g;
            }
        }
    }
    return -1;
}

void CastleDebris::Update() {
    unsigned int g;
    int i;
    Vec pos;

    for (g = 0; g < DEBRIS_GROUPS; g++) {
        if (this->groups[g].active) {
            for (i = 0; i < sDebrisSpawn[g].count; i++) {
                if (this->groups[g].items[i].alive) {
                    HSD_JObjGetTranslation(this->groups[g].items[i].jobj, &pos);
                    if (this->groups[g].items[i].vel.y > -10.0f) {
                        this->groups[g].items[i].vel.y -= 0.2f;
                    }
                    PSVECAdd(&pos, &this->groups[g].items[i].vel, &pos);
                    HSD_JObjSetTranslate(this->groups[g].items[i].jobj, &pos);
                    if (pos.y < -110.0f) {
                        this->splash->Spawn(pos.x, pos.y, pos.z, 2.5f);
                        HSD_JObjSetFlags(this->groups[g].items[i].jobj, JOBJ_HIDDEN);
                        this->groups[g].items[i].alive = 0;
                    }
                }
            }
        }
    }
    this->splash->Update();
}

void CastleDebris::Draw() {
    this->model->RenderJObjTree(7);
    this->splash->Draw();
}
