/*
 * 0x801954F4..0x80196028: clWater, the animated water models of the DK
 * courses (puddles, the jungle waterfall and its ripples, the dinosaur
 * course's ripples). Each model is a Group; each named joint of it an Item
 * that is drawn only when its bounding sphere is in view and whose texture
 * scrolls by the Item's speed.
 *
 * One TU (was objview/fn_801954F4.c, fn_8019561C.c, fn_8019571C.c,
 * fn_801957AC.cpp, fn_80195A7C.cpp, MapWaterEffect_Init.c, fn_80195CD4.c,
 * fn_80195DA8.cpp and fn_80195F54.c), compiled with -inline deferred: the
 * definitions are in reverse address order. It owns .rodata
 * 0x8037D220..0x8037D884, .data 0x80495F48..0x80495F98, .sdata
 * 0x806CFCB0..0x806CFCC0 and .sdata2 0x806D9550..0x806D9560; the compiler
 * emits the class names, RTTI, base list and __vt__9clCGameKP.
 */
#include "game/types/clMapEffectParts.h"
#include "game/types/clNormal3D.h"
#include "game/types/Vec3.h"

struct HSD_JObj;

extern "C" {
void DebugPrintf(const char *fmt, ...);
HSD_JObj *Archive_GetRootJObj(clNormal3D *model);
HSD_JObj *ResolveJointByName(clNormal3D *model, const char *name);
void JObjTree_GetBounds(HSD_JObj *jobj, Vec3 *min, Vec3 *max);
void Vec3_Subtract(Vec3 *a, Vec3 *b, Vec3 *out);
float Vec3_Magnitude(Vec3 *v);
void HSD_JObjClearFlags(HSD_JObj *jobj, unsigned int flags);
unsigned char Cull_SphereVisible(Vec3 *pos, float radius);
void JObjTree_TranslateTObjs(HSD_JObj *jobj, float u, float v);
void HSD_JObjDispAll(HSD_JObj *jobj, void *a, int b, int c);
unsigned char IsRaceStarted(void);
float (*KartDriver_GetKartRootMtx(void *kart))[4];
extern void *g_playerRenderObj;
extern unsigned int g_cupId;
extern int g_longRoundFlag;
}

/* One joint of a water model and its texture scroll. */
struct WaterJointParams {
    const char *name; /* 0: the whole model */
    float scrollU;
    float scrollV;
};

/* One water model. */
struct WaterModelParams {
    const char *model;
    const WaterJointParams *joints;
    int count;
};

struct Item {
    Item *next;
    const WaterJointParams *params;
    HSD_JObj *jobj;
    Vec3 pos;
    float radius;

    Item(const WaterJointParams *p, clNormal3D *model) {
        next = 0;
        jobj = 0;
        pos.x = 0.0f;
        pos.y = 0.0f;
        pos.z = 0.0f;
        radius = 0.0f;
        params = p;
        if (params->name == 0) {
            jobj = Archive_GetRootJObj(model);
        } else {
            jobj = ResolveJointByName(model, params->name);
        }
        if (jobj == 0) {
            DebugPrintf(" ****** ERROR : symbol is not found!\n");
        } else {
            Vec3 min;
            Vec3 max;
            min.x = 0.0f;
            min.y = 0.0f;
            min.z = 0.0f;
            max.x = 0.0f;
            max.y = 0.0f;
            max.z = 0.0f;
            JObjTree_GetBounds(jobj, &min, &max);
            pos.x = 0.5f * (min.x + max.x);
            pos.y = 0.5f * (min.y + max.y);
            pos.z = 0.5f * (min.z + max.z);
            Vec3_Subtract(&max, &pos, &min);
            radius = Vec3_Magnitude(&min);
            HSD_JObjClearFlags(jobj, 0x10);
        }
    }
    ~Item() {
        if (next) delete next;
    }
    void Append(Item *item) {
        if (next != 0) {
            next->Append(item);
        } else {
            next = item;
        }
    }
    void Draw() {
        if (jobj != 0 && Cull_SphereVisible(&pos, radius)) {
            JObjTree_TranslateTObjs(jobj, params->scrollU, params->scrollV);
            HSD_JObjDispAll(jobj, 0, 7, 0);
        }
    }
};

struct Group {
    Group *next;
    clNormal3D *model;
    Item *items;

    Group(const WaterModelParams *p) {
        int i;
        next = 0;
        items = 0;
        model = new clNormal3D(p->model, 0);
        for (i = 0; i < p->count; i++) {
            Item *it = new Item(&p->joints[i], model);
            if (items != 0) {
                items->Append(it);
            } else {
                items = it;
            }
        }
    }
    ~Group() {
        if (next) delete next;
        if (items) delete items;
        if (model) delete model;
    }
    void Append(Group *g) {
        if (next != 0) {
            next->Append(g);
        } else {
            next = g;
        }
    }
};

class clWater : public clMapEffectParts {
public:
    Group *groups;
    int type; /* the cup */
    unsigned char inside; /* the player is inside sBounds (cup 8) */

    clWater();
    virtual ~clWater();
    virtual void Update();
    virtual void Draw();
    void DrawAll() {
        Item *it;
        Group *g;
        for (g = groups; g != 0; g = g->next) {
            for (it = g->items; it != 0; it = it->next) {
                it->Draw();
            }
        }
    }
};

/* Kart table every unit including the shared header carries (unused here). */
static const float sKartTable[255] = {
    1.0f, 0.7f, 0.9f, 0.0f, 0.0f, 500.0f, 66.66667f, 1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f, 66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f, 66.66667f, 1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f, 66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f, 66.66667f, 1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f, 66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f, 66.66667f, 1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f, 66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f, 66.66667f, 1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f, 66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f, 66.66667f, 1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f, 66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f, 66.66667f, 1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f, 66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f, 66.66667f, 1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f, 66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f, 66.66667f, 1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f, 66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f, 66.66667f, 1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f, 66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f, 66.66667f, 1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f, 66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f, 66.66667f, 1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f, 66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f, 83.333336f, 1000.0f, 83.333336f, 2000.0f, 83.333336f, 3000.0f, 83.333336f, 4000.0f, 83.333336f, 5000.0f, 83.333336f, 0.0f, 0.0f, 500.0f, 83.333336f, 1000.0f, 83.333336f, 2000.0f, 83.333336f, 3000.0f, 83.333336f, 4000.0f, 83.333336f, 5000.0f, 83.333336f, 0.0f, 0.0f, 500.0f, 83.333336f, 1000.0f, 83.333336f, 2000.0f, 83.333336f, 3000.0f, 83.333336f, 4000.0f, 83.333336f, 5000.0f, 83.333336f, 0.0f, 0.0f, 500.0f, 83.333336f, 1000.0f, 83.333336f, 2000.0f, 83.333336f, 3000.0f, 83.333336f, 4000.0f, 83.333336f, 5000.0f, 83.333336f, 0.0f, 0.0f, 500.0f, 83.333336f, 1000.0f, 83.333336f, 2000.0f, 83.333336f, 3000.0f, 83.333336f, 4000.0f, 83.333336f, 5000.0f, 83.333336f, 0.0f, 0.0f, 500.0f, 83.333336f, 1000.0f, 83.333336f, 2000.0f, 83.333336f, 3000.0f, 83.333336f, 4000.0f, 83.333336f, 5000.0f, 83.333336f
};

/* DK Jungle puddle */
static const WaterJointParams sPuddleJoints[1] = {
    { 0, 0.0f, -0.01f },
};
/* DK Jungle river surface, ripples and waterfalls */
static const WaterJointParams sJungleJoints[10] = {
    { "DK_jungle_chika_joint", 0.0f, 0.002f },
    { "DK_jungle_hamon_a_joint", 0.002f, 0.0f },
    { "DK_jungle_hamon_b_joint", 0.002f, 0.0f },
    { "DK_jungle_hamon_c_joint", 0.002f, 0.0f },
    { "DK_jungle_hamon_d_joint", 0.002f, 0.0f },
    { "DK_jungle_komen_joint", 0.002f, 0.0f },
    { "DK_jungle_taki_a_joint", 0.0f, -0.01f },
    { "DK_jungle_taki_b_joint", 0.0f, -0.01f },
    { "DK_jungle_taki_c_joint", 0.0f, -0.01f },
    { "DK_jungle_taki_d_joint", 0.0f, -0.01f },
};
static const WaterModelParams sPuddle[1] = {
    { "DKA_mizutamari.dat", sPuddleJoints, 1 },
};
static const WaterModelParams sJungle[1] = {
    { "DKA_waterfall.dat", sJungleJoints, 10 },
};
/* Dino Dino Jungle ripples */
static const WaterJointParams sDinoJoints[1] = {
    { 0, 0.0f, -0.004f },
};
static const WaterModelParams sDino[1] = {
    { "ef_st_dino_sazanami.dat", sDinoJoints, 1 },
};
/* x min, x max, z min, z max of the area where cup 8's water is hidden */
static const float sBounds[4] = { 2000.0f, 5000.0f, -8000.0f, -2000.0f };

/* Definitions in reverse address order: -inline deferred emits them backwards. */

clWater::clWater() {
    const WaterModelParams *params;
    int count;
    int i;

    DebugPrintf(" CreateMapEffect : clWater\n");
    groups = 0;
    type = g_cupId;
    params = 0;
    count = 0;
    switch (g_cupId) {
    case 0:
        break;
    case 1:
        break;
    case 3:
        break;
    case 4:
        break;
    case 2:
        if (g_longRoundFlag == 0) {
            params = sPuddle;
            count = 1;
        } else {
            params = sJungle;
            count = 1;
        }
        break;
    case 10:
        params = sPuddle;
        count = 1;
        break;
    case 8:
        if (g_longRoundFlag == 1) {
            params = sDino;
            count = 1;
        }
        break;
    }
    if (params == 0 || count == 0) return;
    for (i = 0; i < count; i++) {
        Group *g = new Group(&params[i]);
        if (groups) groups->Append(g);
        else groups = g;
    }
}

clWater::~clWater() {
    if (groups != 0) delete groups;
    DebugPrintf(" DeleteMapEffect : clWater\n");
}

void clWater::Update() {
    void *kart;
    float (*m)[4];
    Group *g;
    Item *e;

    if (type == 8) {
        if ((kart = g_playerRenderObj) != 0 && IsRaceStarted() == 1) {
            m = KartDriver_GetKartRootMtx(kart);
            inside = 1;
            if (m[0][3] < sBounds[0]) return;
            if (m[0][3] > sBounds[1]) return;
            if (m[2][3] < sBounds[2]) return;
            if (m[2][3] > sBounds[3]) return;
        }
        inside = 0;
        for (g = groups; g != 0; g = g->next) {
            for (e = g->items; e != 0; e = e->next) {
            }
        }
    } else {
        Item *e2;
        Group *g2;
        for (g2 = groups; g2 != 0; g2 = g2->next) {
            for (e2 = g2->items; e2 != 0; e2 = e2->next) {
            }
        }
    }
}

void clWater::Draw() {
    Group *g;
    Item *it;
    if (type == 8) {
        if (inside == 1) {
            return;
        }
        DrawAll();
    } else {
        for (g = groups; g != 0; g = g->next) {
            for (it = g->items; it != 0; it = it->next) {
                it->Draw();
            }
        }
    }
}
