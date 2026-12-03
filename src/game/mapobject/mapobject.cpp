#define CLMODELGROUP_DTOR
#include "game/mapobject/mapobject.h"
#include "game/types/ModelParam.h"
#include "game/types/ZoneVisibility.h"
#include "game/types/clModelMgr.h"

static inline void HSD_JObjGetTranslation(HSD_JObj *jobj, Vec3f *translate) {
    if (jobj == 0) {
        __assert(lbl_806D8EA8, 0x3E4, lbl_806D8EB0);
    }
    *translate = jobj->translate;
}

static inline void HSD_JObjSetMtxDirty(HSD_JObj *jobj) {
    unsigned int flags;
    unsigned char clean;

    if (jobj == 0) {
        __assert(lbl_806D8EA8, 0x25D, lbl_806D8EB0);
    }
    flags = jobj->flags;
    clean = 0;
    if (!(flags & 0x00800000) && (flags & 0x40)) {
        clean = 1;
    }
    if (!clean) {
        HSD_JObjSetMtxDirtySub(jobj);
    }
}

static inline void HSD_JObjSetRotationX(HSD_JObj *jobj, float x) {
    if (jobj == 0) {
        __assert(lbl_806D8EA8, 0x2A4, lbl_806D8EB0);
    }
    if (jobj->flags & 0x20000) {
        __assert(lbl_806D8EA8, 0x2A5, "!(jobj->flags & JOBJ_USE_QUATERNION)");
    }
    jobj->rotate.x = x;
    if (!(jobj->flags & 0x02000000) && jobj != 0) {
        HSD_JObjSetMtxDirty(jobj);
    }
}

static inline void HSD_JObjSetRotationY(HSD_JObj *jobj, float y) {
    if (jobj == 0) {
        __assert(lbl_806D8EA8, 0x2B8, lbl_806D8EB0);
    }
    if (jobj->flags & 0x20000) {
        __assert(lbl_806D8EA8, 0x2B9, "!(jobj->flags & JOBJ_USE_QUATERNION)");
    }
    jobj->rotate.y = y;
    if (!(jobj->flags & 0x02000000) && jobj != 0) {
        HSD_JObjSetMtxDirty(jobj);
    }
}

static inline void HSD_JObjSetRotationZ(HSD_JObj *jobj, float z) {
    if (jobj == 0) {
        __assert(lbl_806D8EA8, 0x2CC, lbl_806D8EB0);
    }
    if (jobj->flags & 0x20000) {
        __assert(lbl_806D8EA8, 0x2CD, "!(jobj->flags & JOBJ_USE_QUATERNION)");
    }
    jobj->rotate.z = z;
    if (!(jobj->flags & 0x02000000) && jobj != 0) {
        HSD_JObjSetMtxDirty(jobj);
    }
}

static inline void HSD_JObjSetTranslate(HSD_JObj *jobj, const Vec3f *translate) {
    if (jobj == 0) {
        __assert(lbl_806D8EA8, 0x3A9, lbl_806D8EB0);
    }
    if (translate == 0) {
        __assert(lbl_806D8EA8, 0x3AA, "translate");
    }
    jobj->translate = *translate;
    if (!(jobj->flags & 0x02000000) && jobj != 0) {
        HSD_JObjSetMtxDirty(jobj);
    }
}

/* The course's placed models. The classes live in this unit's unnamed
 * namespace: their RTTI names read "@unnamed@mapobject_cpp@::clModel". */
namespace {

class clModel {
public:
    clModel *next;
    ModelDef *def;
    HSD_JObj *jobj;
    float frame;
    Vec3f offset;
    virtual void Update();
    virtual void Draw();

    clModel(clNormal3D *obj, ModelDef *d) {
        next = 0;
        def = d;
        jobj = 0;
        frame = 0.0f;
        offset.x = 0.0f;
        offset.y = 0.0f;
        offset.z = 0.0f;
        if (obj != 0 && def != 0) {
            if (def->flags & 4) {
                jobj = Archive_GetRootJObj(obj);
            } else {
                jobj = ResolveJointByName(obj, def->name);
                if (jobj == 0) {
                    DebugPrintf("    Symbol:%s is not found...\n", def->name);
                }
            }
            if (def->flags & 8) {
                offset.y = def->height;
            }
            if (def->flags & 0x10) {
                offset.y = 0.5f * def->height;
            }
        }
    }
    ~clModel();
    void Append(clModel *m);
    inline void UpdateFrame();
};

inline void clModel::UpdateFrame() {
    if (def->flags & 1) {
        if ((frame += 1.0f) > def->frameEnd) {
            frame = 0.0f;
        }
    }
}

/* The derived classes define their virtuals in the class body. The compiler
 * then emits them with the vtables at the end of the unit, class by class
 * (clModelM, clModelPR, clModelP), which is where .text, .data and the RTTI
 * name strings have them; out-of-line definitions would order the vtables in
 * reverse. */
class clModelM : public clModel {
public:
    ModelPath *path;
    Vec3f p0;
    Vec3f p1;
    Vec3f p2;
    int index;
    float t;
    Vec3f pos;
    Vec3f prevPos;
    float heading;

    clModelM(clNormal3D *obj, ModelDef *d);
    virtual void Update() {
        Vec3f d;
        t += path->speed;
        if (t >= 1.0f) {
            t -= 1.0f;
            index++;
            if (index >= path->count) {
                index = 0;
            }
            LoadSegment();
        }
        prevPos = pos;
        Curve_QuadBezier(&p0, &p1, &p2, &pos, t);
        Vec3_Subtract(&pos, &prevPos, &d);
        if (0.0f != d.x || 0.0f != d.y || 0.0f != d.z) {
            heading = atan2(d.x, d.z);
        }
        UpdateFrame();
    }

    virtual void Draw() {
        Vec3f p;
        Vec3f view;
        if (jobj == 0) {
            return;
        }
        if (def->flags & 2) {
            if (def->flags & 1) {
                HSD_JObjReqAnimAll(jobj, frame);
                HSD_JObjAnimAll(jobj);
            }
            HSD_JObjSetTranslate(jobj, &pos);
            HSD_JObjSetRotationY(jobj, heading);
            HSD_JObjDispAll(jobj, 0, 7, 0);
            return;
        }
        p = pos;
        PSVECAdd(&p, &offset, &p);
        if (Cull_SphereVisibleEx(&p, &view, def->height)) {
            if ((def->flags & 1) && view.z > def->height * g_modelCullScale) {
                HSD_JObjReqAnimAll(jobj, frame);
                HSD_JObjAnimAll(jobj);
            }
            HSD_JObjSetTranslate(jobj, &pos);
            HSD_JObjSetRotationY(jobj, heading);
            HSD_JObjDispAll(jobj, 0, 7, 0);
        }
    }

    Vec3f &Point(int i) {
        int n = path->count;
        if (i >= n) {
            i -= n;
        }
        return path->points[i];
    }
    void LoadSegment() {
        /* p0..p2 are filled by a 3-trip loop that the compiler unrolls: the
         * copies then share one pointer/float variable, so the registers
         * agree in all three (regalloc_patterns 75). */
        for (int k = 0; k < 3; k++) {
            (&p0)[k] = Point(index + k);
        }
        p0.x = 0.5f * (p0.x + p1.x);
        p0.y = 0.5f * (p0.y + p1.y);
        p0.z = 0.5f * (p0.z + p1.z);
        p2.x = 0.5f * (p1.x + p2.x);
        p2.y = 0.5f * (p1.y + p2.y);
        p2.z = 0.5f * (p1.z + p2.z);
    }
};

class clModelPR : public clModel {
public:
    ModelParam *param;
    virtual void Draw() {
        Vec3f pos;
        Vec3f view;
        if (jobj == 0) {
            return;
        }
        if (def->flags & 2) {
            if (def->flags & 1) {
                HSD_JObjReqAnimAll(jobj, frame);
                HSD_JObjAnimAll(jobj);
            }
            HSD_JObjSetTranslate(jobj, &param->pos);
            HSD_JObjSetRotationX(jobj, param->rotX);
            HSD_JObjSetRotationY(jobj, param->rotY);
            HSD_JObjSetRotationZ(jobj, param->rotZ);
            HSD_JObjDispAll(jobj, 0, 7, 0);
            return;
        }
        pos = param->pos;
        PSVECAdd(&pos, &offset, &pos);
        if (Cull_SphereVisibleEx(&pos, &view, def->height)) {
            if ((def->flags & 1) && view.z > def->height * g_modelCullScale) {
                HSD_JObjReqAnimAll(jobj, frame);
                HSD_JObjAnimAll(jobj);
            }
            HSD_JObjSetTranslate(jobj, &param->pos);
            HSD_JObjSetRotationX(jobj, param->rotX);
            HSD_JObjSetRotationY(jobj, param->rotY);
            HSD_JObjSetRotationZ(jobj, param->rotZ);
            HSD_JObjDispAll(jobj, 0, 7, 0);
        }
    }

    clModelPR(clNormal3D *obj, ModelDef *d) : clModel(obj, d) {
        param = (ModelParam *)d->param;
        if (def->flags & 0x18) {
            Mtx m;
            Mtx r;
            PSMTXRotRad(m, 'Z', param->rotZ);
            PSMTXRotRad(r, 'X', param->rotX);
            PSMTXConcat(m, r, m);
            PSMTXRotRad(r, 'Y', param->rotY);
            PSMTXConcat(m, r, m);
            offset.x = 0.0f;
            offset.y = 0.0f;
            offset.z = 0.0f;
            float h = def->height;
            float half = 0.5f * h;
            if (def->flags & 8) {
                offset.x += m[0][1] * h;
                offset.y += m[1][1] * h;
                offset.z += m[2][1] * h;
            }
            if (def->flags & 0x10) {
                offset.x += m[0][1] * half;
                offset.y += m[1][1] * half;
                offset.z += m[2][1] * half;
            }
        }
    }
};

class clModelP : public clModel {
public:
    Vec3f *param;
    virtual void Draw() {
        Vec3f pos;
        Vec3f view;
        if (jobj == 0) {
            return;
        }
        if (def->flags & 2) {
            if (def->flags & 1) {
                HSD_JObjReqAnimAll(jobj, frame);
                HSD_JObjAnimAll(jobj);
            }
            HSD_JObjSetTranslate(jobj, param);
            HSD_JObjDispAll(jobj, 0, 7, 0);
            return;
        }
        pos = *param;
        PSVECAdd(&pos, &offset, &pos);
        if (Cull_SphereVisibleEx(&pos, &view, def->height)) {
            if ((def->flags & 1) && view.z > def->height * g_modelCullScale) {
                HSD_JObjReqAnimAll(jobj, frame);
                HSD_JObjAnimAll(jobj);
            }
            HSD_JObjSetTranslate(jobj, param);
            HSD_JObjDispAll(jobj, 0, 7, 0);
        }
    }

    clModelP(clNormal3D *obj, ModelDef *d) : clModel(obj, d) {
        param = (Vec3f *)d->param;
    }
};

} /* namespace */

/* The course's model groups (mapobject.h): draws each group's models. */

static inline void GroupUpdate(clModelGroup *g) {
    for (clModel *o = g->models; o != 0; o = o->next) {
        o->Update();
    }
}

static inline void GroupDraw(clModelGroup *g, int mask) {
    for (clModel *o = g->models; o != 0; o = o->next) {
        if (o->def->mask & mask) {
            o->Draw();
        }
    }
}

extern "C" void clModelMgr_Draw(clModelMgr *mgr) {
    int mask;
    if (mgr->zones != 0 && mgr->zones->cur >= 0) {
        mask = 1 << mgr->zones->cur;
    } else {
        mask = -1;
    }
    for (clModelGroup *g = mgr->groups; g != 0; g = g->next) {
        GroupDraw(g, mask);
    }
}

/* clModel::Draw (0x8017AB28): draws a course model joint when its bounding
 * sphere (radius def->height) is in view; animated models only advance
 * their animation while they are near enough (view.z within the radius
 * times g_modelCullScale). Always-drawn models (flag 2) skip the cull. */

void clModel::Draw() {
    HSD_JObj *j = jobj;
    Vec3f pos;
    Vec3f view;
    if (j == 0) {
        return;
    }
    if (def->flags & 2) {
        if (def->flags & 1) {
            HSD_JObjReqAnimAll(j, frame);
            HSD_JObjAnimAll(jobj);
        }
        HSD_JObjDispAll(jobj, 0, 7, 0);
        return;
    }
    HSD_JObjGetTranslation(j, &pos);
    PSVECAdd(&pos, &offset, &pos);
    if (Cull_SphereVisibleEx(&pos, &view, def->height)) {
        if ((def->flags & 1) && view.z > def->height * g_modelCullScale) {
            HSD_JObjReqAnimAll(jobj, frame);
            HSD_JObjAnimAll(jobj);
        }
        HSD_JObjDispAll(jobj, 0, 7, 0);
    }
}

/* The course's model groups (mapobject.h): updates each group's models. */

extern "C" void clModelMgr_Update(clModelMgr *mgr) {
    for (clModelGroup *g = mgr->groups; g != 0; g = g->next) {
        GroupUpdate(g);
    }
}

/* clModel::Update: advances a looping model's frame. */
#pragma push
#pragma exceptions off
void clModel::Update() {
    UpdateFrame();
}
#pragma pop

typedef struct Inner Inner;
extern "C" void __dt__12clModelGroupFv(Inner *p, short flag);
extern "C" void MemoryManager_TimedFree(void *p);

typedef struct Outer {
    void *x0;
    Inner *inner;
} Outer;

extern "C" Outer *clModelMgr_Delete(Outer *self, short flag) {
    if (self) {
        if (self->inner) {
            __dt__12clModelGroupFv(self->inner, 1);
        }
        if (flag > 0) {
            MemoryManager_TimedFree(self);
        }
    }
    return self;
}

#pragma push
#pragma use_lmw_stmw on

inline clModel::~clModel() {
    if (next) delete next;
}

clModelGroup::~clModelGroup() {
    if (next) delete next;
    if (models) delete models;
    if (obj) delete obj;
}
#pragma pop

/* Course map objects: which models each course loads (clModelMgr), and the
 * tables behind them. The tables are this unit's .rodata, in address order;
 * the constructor reaches them all off one base, as it does for objects its
 * own unit defines. The strings after the tables are the compiler's: the
 * clModel code's literals and the RTTI names of the model classes. */

extern "C" {
extern int g_cupId;
extern int g_courseVariantIdx;
extern int g_longRoundFlag;
extern int g_reverseRoundFlag;
extern int g_gameMode;
extern float g_modelCullScale;
void *Alloc(unsigned long size);
}

static const ModelDef sDefs_MRA_fuusen_A[2] = {
    { 0, 0, 0.0f, 600.0f, 0x7, 0, -1 },
    { 0, -1 },
};
static const Vec3f sPathPoints_MRA_fruitsship_A[16] = {
    { 2000.0f, -330.0f, -1780.0f },
    { 1450.0f, -330.0f, -1550.0f },
    { 1200.0f, -330.0f, -1140.0f },
    { 1110.0f, -330.0f, -610.0f },
    { 980.0f, -330.0f, -50.0f },
    { 820.0f, -330.0f, 340.0f },
    { 460.0f, -330.0f, 400.0f },
    { 290.0f, -330.0f, 50.0f },
    { 200.0f, -330.0f, -460.0f },
    { 320.0f, -330.0f, -1000.0f },
    { 580.0f, -330.0f, -1450.0f },
    { 940.0f, -330.0f, -1880.0f },
    { 1390.0f, -330.0f, -2270.0f },
    { 980.0f, -330.0f, -50.0f },
    { 1810.0f, -330.0f, -2370.0f },
    { 2160.0f, -330.0f, -2130.0f },
};
static const ModelPath sPath_MRA_fruitsship_A = { (Vec3f *)sPathPoints_MRA_fruitsship_A, 16, 0.004166667f };
static const ModelDef sDefs_MRA_fruitsship_A[2] = {
    { 0, 3, 150.0f, 0.0f, 0x14, (void *)&sPath_MRA_fruitsship_A, -1 },
    { 0, -1 },
};
static const Vec3f sPos_MRA_monte = { 1082.385f, -272.146f, -3681.87f };
static const Vec3f sPos_MRA_monte_2 = { 2922.692f, -195.723f, -3789.04f };
static const Vec3f sPos_MRA_monte_3 = { 1093.147f, -257.342f, -3760.04f };
static const Vec3f sPos_MRA_monte_4 = { 2574.245f, -229.68f, -3245.33f };
static const char sMRA_chara_monte1_joint[] = "MRA_chara_monte1_joint";
static const char sMRA_chara_monte2_joint[] = "MRA_chara_monte2_joint";
static const char sMRA_chara_monte3_joint[] = "MRA_chara_monte3_joint";
static const char sMRA_chara_monte4_joint[] = "MRA_chara_monte4_joint";
static const ModelDef sDefs_MRA_monte[5] = {
    { sMRA_chara_monte1_joint, 1, 50.0f, 70.0f, 0x9, (void *)&sPos_MRA_monte, -1 },
    { sMRA_chara_monte2_joint, 1, 50.0f, 70.0f, 0x9, (void *)&sPos_MRA_monte_2, -1 },
    { sMRA_chara_monte3_joint, 1, 50.0f, 70.0f, 0x9, (void *)&sPos_MRA_monte_3, -1 },
    { sMRA_chara_monte4_joint, 1, 50.0f, 70.0f, 0x9, (void *)&sPos_MRA_monte_4, -1 },
    { 0, -1 },
};
static const Vec3f sPos_MRA_kinopio = { 2906.902f, -221.982f, -2922.8f };
static const Vec3f sPos_MRA_kinopio_4 = { 2817.781f, -245.145f, -2121.43f };
static const Vec3f sPos_MRA_kinopio_2 = { 2986.263f, -239.393f, -2301.03f };
static const Vec3f sPos_MRA_kinopio_3 = { 2735.767f, -173.646f, -1967.05f };
static const char sMRA_chara_kino_a_joint[] = "MRA_chara_kino_a_joint";
static const char sMRA_chara_kino_b_joint[] = "MRA_chara_kino_b_joint";
static const char sMRA_chara_kino_c_joint[] = "MRA_chara_kino_c_joint";
static const char sMRA_chara_kino_d_joint[] = "MRA_chara_kino_d_joint";
static const ModelDef sDefs_MRA_kinopio[5] = {
    { sMRA_chara_kino_a_joint, 1, 20.0f, 100.0f, 0x9, (void *)&sPos_MRA_kinopio, -1 },
    { sMRA_chara_kino_b_joint, 1, 20.0f, 100.0f, 0x9, (void *)&sPos_MRA_kinopio_2, -1 },
    { sMRA_chara_kino_c_joint, 1, 20.0f, 100.0f, 0x9, (void *)&sPos_MRA_kinopio_3, -1 },
    { sMRA_chara_kino_d_joint, 1, 20.0f, 100.0f, 0x9, (void *)&sPos_MRA_kinopio_4, -1 },
    { 0, -1 },
};
static const Vec3f sPathPoints_MRA_poihana[4] = {
    { 2805.012f, -243.51f, 332.5673f },
    { 2737.56f, -243.51f, 487.2328f },
    { 2579.072f, -243.51f, 444.0978f },
    { 2646.672f, -243.51f, 285.823f },
};
static const Vec3f sPathPoints_MRA_poihana_2[4] = {
    { 2945.352f, -247.736f, -558.89f },
    { 3163.506f, -247.736f, -609.875f },
    { 3143.833f, -247.736f, -819.927f },
    { 2924.097f, -247.736f, -781.062f },
};
static const Vec3f sPathPoints_MRA_poihana_3[4] = {
    { 2693.646f, -247.736f, -36.4591f },
    { 2911.8f, -247.736f, -87.4446f },
    { 2892.127f, -247.736f, -297.496f },
    { 2672.391f, -247.736f, -258.631f },
};
static const Vec3f sPathPoints_MRA_poihana_4[4] = {
    { 625.7832f, -245.579f, 1143.636f },
    { 516.1244f, -245.579f, 1334.409f },
    { 327.1905f, -245.579f, 1255.43f },
    { 435.8806f, -245.579f, 1060.282f },
};
static const ModelPath sPath_MRA_poihana = { (Vec3f *)sPathPoints_MRA_poihana, 4, 0.008333334f };
static const ModelPath sPath_MRA_poihana_2 = { (Vec3f *)sPathPoints_MRA_poihana_2, 4, 0.008333334f };
static const ModelPath sPath_MRA_poihana_3 = { (Vec3f *)sPathPoints_MRA_poihana_3, 4, 0.008333334f };
static const ModelPath sPath_MRA_poihana_4 = { (Vec3f *)sPathPoints_MRA_poihana_4, 4, 0.008333334f };
static const Vec3f sPos_MRA_poihana = { 3011.354f, -223.413f, -386.501f };
static const Vec3f sPos_MRA_poihana_2 = { 2790.392f, -223.413f, 126.5819f };
static const Vec3f sPos_MRA_poihana_3 = { 3337.182f, -223.413f, -1015.68f };
static const Vec3f sPos_MRA_poihana_4 = { 2466.243f, -223.413f, 748.0596f };
static const Vec3f sPos_MRA_poihana_5 = { 2579.112f, -220.892f, 625.8945f };
static const char sMRA_poihana_poihana_a_joint[] = "MRA_poihana_poihana_a_joint";
static const char sMRA_poihana_poihana_b_joint[] = "MRA_poihana_poihana_b_joint";
static const char sMRA_poihana_poihana_v_joint[] = "MRA_poihana_poihana_v_joint";
static const char sMRA_poihana_poihana_w_joint[] = "MRA_poihana_poihana_w_joint";
static const char sMRA_poihana_poihana_x_joint[] = "MRA_poihana_poihana_x_joint";
static const char sMRA_poihana_poihana_y_joint[] = "MRA_poihana_poihana_y_joint";
static const char sMRA_poihana_poihana_z_joint[] = "MRA_poihana_poihana_z_joint";
static const ModelDef sDefs_MRA_poihana[10] = {
    { sMRA_poihana_poihana_a_joint, 3, 30.0f, 40.0f, 0x9, (void *)&sPath_MRA_poihana, -1 },
    { sMRA_poihana_poihana_b_joint, 3, 30.0f, 40.0f, 0x9, (void *)&sPath_MRA_poihana_2, -1 },
    { sMRA_poihana_poihana_b_joint, 3, 30.0f, 40.0f, 0x9, (void *)&sPath_MRA_poihana_3, -1 },
    { sMRA_poihana_poihana_b_joint, 3, 30.0f, 40.0f, 0x9, (void *)&sPath_MRA_poihana_4, -1 },
    { sMRA_poihana_poihana_v_joint, 1, 30.0f, 0.0f, 0x0, (void *)&sPos_MRA_poihana, -1 },
    { sMRA_poihana_poihana_w_joint, 1, 30.0f, 0.0f, 0x0, (void *)&sPos_MRA_poihana_2, -1 },
    { sMRA_poihana_poihana_x_joint, 1, 30.0f, 0.0f, 0x0, (void *)&sPos_MRA_poihana_3, -1 },
    { sMRA_poihana_poihana_y_joint, 1, 30.0f, 0.0f, 0x0, (void *)&sPos_MRA_poihana_4, -1 },
    { sMRA_poihana_poihana_z_joint, 1, 30.0f, 0.0f, 0x0, (void *)&sPos_MRA_poihana_5, -1 },
    { 0, -1 },
};
static const char sMRA_fuusen_A_dat[] = "MRA_fuusen_A.dat";
static const char sMRA_fruitsship_A_dat[] = "MRA_fruitsship_A.dat";
static const char sMRA_poihana_dat[] = "MRA_poihana.dat";
static const ModelEntry sCup1Course0Short[4] = {
    { sMRA_fuusen_A_dat, (ModelDef *)sDefs_MRA_fuusen_A },
    { sMRA_fruitsship_A_dat, (ModelDef *)sDefs_MRA_fruitsship_A },
    { sMRA_poihana_dat, (ModelDef *)sDefs_MRA_poihana },
    { 0, 0 }
};
static const char sMRA_fuusen_B_dat[] = "MRA_fuusen_B.dat";
static const char sMRA_fruitsship_B_dat[] = "MRA_fruitsship_B.dat";
static const ModelEntry sCup1Course1Short[4] = {
    { sMRA_fuusen_B_dat, (ModelDef *)sDefs_MRA_fuusen_A },
    { sMRA_fruitsship_B_dat, (ModelDef *)sDefs_MRA_fruitsship_A },
    { sMRA_poihana_dat, (ModelDef *)sDefs_MRA_poihana },
    { 0, 0 }
};
static const char sMRA_fuusen_C_dat[] = "MRA_fuusen_C.dat";
static const char sMRA_fruitsship_C_dat[] = "MRA_fruitsship_C.dat";
static const ModelEntry sCup1Course2Short[4] = {
    { sMRA_fuusen_C_dat, (ModelDef *)sDefs_MRA_fuusen_A },
    { sMRA_fruitsship_C_dat, (ModelDef *)sDefs_MRA_fruitsship_A },
    { sMRA_poihana_dat, (ModelDef *)sDefs_MRA_poihana },
    { 0, 0 }
};
static const char sMRA_monte_dat[] = "MRA_monte.dat";
static const char sMRA_kinopio_dat[] = "MRA_kinopio.dat";
static const ModelEntry sCup1Course0Long[5] = {
    { sMRA_fuusen_A_dat, (ModelDef *)sDefs_MRA_fuusen_A },
    { sMRA_fruitsship_A_dat, (ModelDef *)sDefs_MRA_fruitsship_A },
    { sMRA_monte_dat, (ModelDef *)sDefs_MRA_monte },
    { sMRA_kinopio_dat, (ModelDef *)sDefs_MRA_kinopio },
    { 0, 0 }
};
static const ModelEntry sCup1Course1Long[5] = {
    { sMRA_fuusen_B_dat, (ModelDef *)sDefs_MRA_fuusen_A },
    { sMRA_fruitsship_B_dat, (ModelDef *)sDefs_MRA_fruitsship_A },
    { sMRA_monte_dat, (ModelDef *)sDefs_MRA_monte },
    { sMRA_kinopio_dat, (ModelDef *)sDefs_MRA_kinopio },
    { 0, 0 }
};
static const ModelEntry sCup1Course2Long[2] = {
    { sMRA_kinopio_dat, (ModelDef *)sDefs_MRA_kinopio },
    { 0, 0 }
};
static const ModelParam sPlace_DKA_kino = { { 1030.647f, 19.2742f, 130.6041f }, 0.0f, 0.0f, 0.0f };
static const ModelParam sPlace_DKA_kino_2_2 = { { -25.1618f, 77.9221f, -838.114f }, 0.0f, 1.5707964f, 0.0f };
static const ModelParam sPlace_DKA_kino_2 = { { 1013.969f, 23.8873f, 541.3069f }, 0.0f, 0.0f, 0.0f };
static const ModelParam sPlace_DKA_kino_3 = { { 126.2904f, 4.7678f, 354.2849f }, 0.0f, 0.93999946f, 0.0f };
static const ModelParam sPlace_DKA_kino_2_3 = { { 7.6885f, 69.2606f, -724.418f }, 0.0f, 1.0920001f, 0.0f };
static const char sDKA_chara_kino_A_joint[] = "DKA_chara_kino_A_joint";
static const char sDKA_chara_kino_B_joint[] = "DKA_chara_kino_B_joint";
static const ModelDef sDefs_DKA_kino[4] = {
    { sDKA_chara_kino_A_joint, 2, 20.0f, 100.0f, 0x9, (void *)&sPlace_DKA_kino, -1 },
    { sDKA_chara_kino_B_joint, 2, 20.0f, 100.0f, 0x9, (void *)&sPlace_DKA_kino_2, -1 },
    { sDKA_chara_kino_B_joint, 2, 20.0f, 100.0f, 0x9, (void *)&sPlace_DKA_kino_3, -1 },
    { 0, -1 },
};
static const char sDKA_chara_kino_C_joint[] = "DKA_chara_kino_C_joint";
static const ModelDef sDefs_DKA_kino_2[4] = {
    { sDKA_chara_kino_A_joint, 2, 20.0f, 100.0f, 0x9, (void *)&sPlace_DKA_kino_2_2, -1 },
    { sDKA_chara_kino_B_joint, 2, 20.0f, 100.0f, 0x9, (void *)&sPlace_DKA_kino_3, -1 },
    { sDKA_chara_kino_C_joint, 2, 20.0f, 100.0f, 0x9, (void *)&sPlace_DKA_kino_2_3, -1 },
    { 0, -1 },
};
static const ModelParam sPlace_DKA_monkey_2_2 = { { 1004.685f, 19.0025f, 393.4964f }, 0.0f, -1.6099948f, 0.0f };
static const ModelParam sPlace_DKA_monkey = { { 122.9054f, 115.9776f, 298.0747f }, 0.0f, -0.6799995f, 0.0f };
static const ModelParam sPlace_DKA_monkey_2_3 = { { 1004.597f, 21.65f, 515.552f }, 0.0f, -1.5707964f, 0.0f };
static const ModelParam sPlace_DKA_monkey_2 = { { 126.7017f, 5.528f, 396.0356f }, -0.07607366f, -0.87266463f, 0.08726646f };
static const char sDKA_chara_monkey_B_joint[] = "DKA_chara_monkey_B_joint";
static const char sDKA_chara_monkey_C_joint[] = "DKA_chara_monkey_C_joint";
static const ModelDef sDefs_DKA_monkey[3] = {
    { sDKA_chara_monkey_B_joint, 2, 20.0f, 100.0f, 0x9, (void *)&sPlace_DKA_monkey, -1 },
    { sDKA_chara_monkey_C_joint, 2, 20.0f, 100.0f, 0x9, (void *)&sPlace_DKA_monkey_2, -1 },
    { 0, -1 },
};
static const char sDKA_chara_monkey_A_joint[] = "DKA_chara_monkey_A_joint";
static const ModelDef sDefs_DKA_monkey_2[5] = {
    { sDKA_chara_monkey_A_joint, 2, 20.0f, 100.0f, 0x9, (void *)&sPlace_DKA_monkey_2_2, -1 },
    { sDKA_chara_monkey_B_joint, 2, 20.0f, 100.0f, 0x9, (void *)&sPlace_DKA_monkey, -1 },
    { sDKA_chara_monkey_B_joint, 2, 20.0f, 100.0f, 0x9, (void *)&sPlace_DKA_monkey_2_3, -1 },
    { sDKA_chara_monkey_C_joint, 2, 20.0f, 100.0f, 0x9, (void *)&sPlace_DKA_monkey_2, -1 },
    { 0, -1 },
};
static const ModelParam sPlace_DKA_sai = { { 359.334f, 6.9159f, -1838.92f }, 0.31906536f, 4.0053997f, -0.16182694f };
static const ModelParam sPlace_DKA_sai_2 = { { 690.7874f, 0.0f, -127.537f }, 0.0f, 1.8199996f, 0.0f };
static const ModelParam sPlace_DKA_sai_3 = { { 689.5113f, 0.2889f, -69.9727f }, 0.0f, 1.2561275f, 0.0f };
static const ModelParam sPlace_DKA_sai_4 = { { 1047.516f, 0.2889f, -85.4281f }, 0.0f, -1.6738737f, 0.0f };
static const char sDKA_chara_sai_A_joint[] = "DKA_chara_sai_A_joint";
static const char sDKA_chara_sai_B_joint[] = "DKA_chara_sai_B_joint";
static const char sDKA_chara_sai_C_joint[] = "DKA_chara_sai_C_joint";
static const char sDKA_chara_sai_D_joint[] = "DKA_chara_sai_D_joint";
static const ModelDef sDefs_DKA_sai[5] = {
    { sDKA_chara_sai_A_joint, 2, 30.0f, 120.0f, 0x9, (void *)&sPlace_DKA_sai, -1 },
    { sDKA_chara_sai_B_joint, 2, 30.0f, 120.0f, 0x9, (void *)&sPlace_DKA_sai_2, -1 },
    { sDKA_chara_sai_C_joint, 2, 30.0f, 120.0f, 0x9, (void *)&sPlace_DKA_sai_3, -1 },
    { sDKA_chara_sai_D_joint, 2, 30.0f, 120.0f, 0x9, (void *)&sPlace_DKA_sai_4, -1 },
    { 0, -1 },
};
static const char sDKA_kino_dat[] = "DKA_kino.dat";
static const char sDKA_monkey_dat[] = "DKA_monkey.dat";
static const char sDKA_sai_dat[] = "DKA_sai.dat";
static const ModelEntry sCup2Short[4] = {
    { sDKA_kino_dat, (ModelDef *)sDefs_DKA_kino },
    { sDKA_monkey_dat, (ModelDef *)sDefs_DKA_monkey },
    { sDKA_sai_dat, (ModelDef *)sDefs_DKA_sai },
    { 0, 0 }
};
static const ModelEntry sCup2Long[3] = {
    { sDKA_kino_dat, (ModelDef *)sDefs_DKA_kino_2 },
    { sDKA_monkey_dat, (ModelDef *)sDefs_DKA_monkey_2 },
    { 0, 0 }
};
static const ModelParam sPlace_map_chara_crane_A = { { 2490.0f, 215.0f, -3035.0f }, 0.0f, -2.740167f, 0.0f };
static const ModelParam sPlace_map_chara_crane_A_2 = { { 3795.0f, 195.0f, -3740.0f }, 0.0f, -0.5934119f, 0.0f };
static const ModelDef sDefs_map_chara_crane_A[3] = {
    { 0, 2, 350.0f, 200.0f, 0xD, (void *)&sPlace_map_chara_crane_A, -1 },
    { 0, 2, 350.0f, 200.0f, 0xD, (void *)&sPlace_map_chara_crane_A_2, -1 },
    { 0, -1 },
};
static const ModelParam sPlace_map_chara_tv_s_A = { { -276.391f, 0.0f, -4553.24f }, 0.0f, 1.0471976f, 0.0f };
static const ModelParam sPlace_map_chara_tv_A = { { 3679.787f, 8.0f, -2630.81f }, -0.017674949f, 3.9829252f, 0.025658086f };
static const ModelDef sDefs_map_chara_tv_s_A[2] = {
    { 0, 2, 130.0f, 120.0f, 0x15, (void *)&sPlace_map_chara_tv_s_A, -1 },
    { 0, -1 },
};
static const char smap_chara_tv_A_joint[] = "map_chara_tv_A_joint";
static const ModelDef sDefs_map_chara_tv_A[2] = {
    { smap_chara_tv_A_joint, 2, 150.0f, 120.0f, 0x9, (void *)&sPlace_map_chara_tv_A, -1 },
    { 0, -1 },
};
static const char smap_chara_tv_B_joint[] = "map_chara_tv_B_joint";
static const ModelDef sDefs_map_chara_tv_B[2] = {
    { smap_chara_tv_B_joint, 2, 150.0f, 120.0f, 0x9, (void *)&sPlace_map_chara_tv_A, -1 },
    { 0, -1 },
};
static const char smap_chara_tv_C_joint[] = "map_chara_tv_C_joint";
static const ModelDef sDefs_map_chara_tv_C[2] = {
    { smap_chara_tv_C_joint, 2, 150.0f, 120.0f, 0x9, (void *)&sPlace_map_chara_tv_A, -1 },
    { 0, -1 },
};
static const Vec3f sPos_map_chara_warigate_A = { 810.0f, 236.44f, 84.3475f };
static const ModelDef sDefs_map_chara_warigate_A[2] = {
    { 0, 1, 50.0f, 60.0f, 0xD, (void *)&sPos_map_chara_warigate_A, -1 },
    { 0, -1 },
};
static const char smap_chara_tv_s_A_dat[] = "map_chara_tv_s_A.dat";
static const char smap_chara_warigate_A_dat[] = "map_chara_warigate_A.dat";
static const ModelEntry sCup3Course0Short[3] = {
    { smap_chara_tv_s_A_dat, (ModelDef *)sDefs_map_chara_tv_s_A },
    { smap_chara_warigate_A_dat, (ModelDef *)sDefs_map_chara_warigate_A },
    { 0, 0 }
};
static const char smap_chara_crane_A_dat[] = "map_chara_crane_A.dat";
static const char smap_chara_tv_A_dat[] = "map_chara_tv_A.dat";
static const ModelEntry sCup3Course0Long[4] = {
    { smap_chara_crane_A_dat, (ModelDef *)sDefs_map_chara_crane_A },
    { smap_chara_tv_A_dat, (ModelDef *)sDefs_map_chara_tv_A },
    { smap_chara_warigate_A_dat, (ModelDef *)sDefs_map_chara_warigate_A },
    { 0, 0 }
};
static const char smap_chara_tv_s_B_dat[] = "map_chara_tv_s_B.dat";
static const char smap_chara_warigate_B_dat[] = "map_chara_warigate_B.dat";
static const ModelEntry sCup3Course1Short[3] = {
    { smap_chara_tv_s_B_dat, (ModelDef *)sDefs_map_chara_tv_s_A },
    { smap_chara_warigate_B_dat, (ModelDef *)sDefs_map_chara_warigate_A },
    { 0, 0 }
};
static const char smap_chara_crane_B_dat[] = "map_chara_crane_B.dat";
static const char smap_chara_tv_B_dat[] = "map_chara_tv_B.dat";
static const ModelEntry sCup3Course1Long[4] = {
    { smap_chara_crane_B_dat, (ModelDef *)sDefs_map_chara_crane_A },
    { smap_chara_tv_B_dat, (ModelDef *)sDefs_map_chara_tv_B },
    { smap_chara_warigate_B_dat, (ModelDef *)sDefs_map_chara_warigate_A },
    { 0, 0 }
};
static const char smap_chara_tv_s_C_dat[] = "map_chara_tv_s_C.dat";
static const char smap_chara_warigate_C_dat[] = "map_chara_warigate_C.dat";
static const ModelEntry sCup3Course2Short[3] = {
    { smap_chara_tv_s_C_dat, (ModelDef *)sDefs_map_chara_tv_s_A },
    { smap_chara_warigate_C_dat, (ModelDef *)sDefs_map_chara_warigate_A },
    { 0, 0 }
};
static const char smap_chara_crane_C_dat[] = "map_chara_crane_C.dat";
static const char smap_chara_tv_C_dat[] = "map_chara_tv_C.dat";
static const ModelEntry sCup3Course2Long[4] = {
    { smap_chara_crane_C_dat, (ModelDef *)sDefs_map_chara_crane_A },
    { smap_chara_tv_C_dat, (ModelDef *)sDefs_map_chara_tv_C },
    { smap_chara_warigate_C_dat, (ModelDef *)sDefs_map_chara_warigate_A },
    { 0, 0 }
};
static const ModelParam sPlace_pac_jr = { { 340.0f, 3.0f, -580.0f }, 0.0f, -1.5707964f, 0.0f };
static const ModelDef sDefs_pac_jr[2] = {
    { 0, 2, 26.0f, 60.0f, 0xC, (void *)&sPlace_pac_jr, -1 },
    { 0, -1 },
};
static const ModelDef sDefs_pac_jr_2[2] = {
    { 0, 2, 26.0f, 60.0f, 0xC, (void *)&sPlace_pac_jr, 0x2 },
    { 0, -1 },
};
static const ModelParam sPlace_pac_turi = { { -85.0f, -5.0f, -3256.0f }, 0.0f, 3.1415927f, 0.0f };
static const ModelDef sDefs_pac_turi[2] = {
    { 0, 2, 50.0f, 120.0f, 0x4, (void *)&sPlace_pac_turi, -1 },
    { 0, -1 },
};
static const ModelDef sDefs_pac_turi_2[2] = {
    { 0, 2, 50.0f, 120.0f, 0x4, (void *)&sPlace_pac_turi, 0x2 },
    { 0, -1 },
};
static const ModelParam sPlace_pac_father = { { -4064.0f, 213.0f, -607.0f }, 0.0f, -2.5307274f, 0.0f };
static const ModelParam sPlace_pac_father_2 = { { -4020.0f, 242.0f, -222.0f }, 0.0f, 0.0f, 0.0f };
static const char spac_chara_pac_father_goo_joint[] = "pac_chara_pac_father_goo_joint";
static const char spac_chara_father_pa_joint[] = "pac_chara_father_pa_joint";
static const ModelDef sDefs_pac_father[3] = {
    { spac_chara_pac_father_goo_joint, 2, 25.0f, 60.0f, 0x8, (void *)&sPlace_pac_father, -1 },
    { spac_chara_father_pa_joint, 2, 25.0f, 60.0f, 0x8, (void *)&sPlace_pac_father_2, -1 },
    { 0, -1 },
};
static const ModelDef sDefs_pac_father_2[3] = {
    { spac_chara_pac_father_goo_joint, 2, 25.0f, 60.0f, 0x8, (void *)&sPlace_pac_father, 0x2 },
    { spac_chara_father_pa_joint, 2, 25.0f, 60.0f, 0x8, (void *)&sPlace_pac_father_2, 0x2 },
    { 0, -1 },
};
static const ModelParam sPlace_pac_friend = { { 340.0f, 3.0f, -540.0f }, 0.0f, -1.5707964f, 0.0f };
static const ModelDef sDefs_pac_friend[2] = {
    { 0, 2, 20.0f, 60.0f, 0xC, (void *)&sPlace_pac_friend, -1 },
    { 0, -1 },
};
static const ModelDef sDefs_pac_friend_2[2] = {
    { 0, 2, 20.0f, 60.0f, 0xC, (void *)&sPlace_pac_friend, 0x2 },
    { 0, -1 },
};
static const ModelParam sPlace_pac_lady = { { -343.0f, 4.0f, -480.0f }, 0.0f, 1.5707964f, 0.0f };
static const ModelDef sDefs_pac_lady[2] = {
    { 0, 2, 20.0f, 60.0f, 0xC, (void *)&sPlace_pac_lady, -1 },
    { 0, -1 },
};
static const ModelDef sDefs_pac_lady_2[2] = {
    { 0, 2, 20.0f, 60.0f, 0xC, (void *)&sPlace_pac_lady, 0x2 },
    { 0, -1 },
};
static const ModelParam sPlace_pac_baby = { { -3570.0f, 183.0f, -1130.0f }, 0.0f, 0.0f, 0.0f };
static const ModelDef sDefs_pac_baby[2] = {
    { 0, 2, 15.0f, 60.0f, 0xC, (void *)&sPlace_pac_baby, -1 },
    { 0, -1 },
};
static const ModelDef sDefs_pac_baby_2[2] = {
    { 0, 2, 15.0f, 60.0f, 0xC, (void *)&sPlace_pac_baby, 0x2 },
    { 0, -1 },
};
static const ModelDef sDefs_PCA_anim_a[2] = {
    { 0, 0, 0.0f, 359.0f, 0x7, 0, -1 },
    { 0, -1 },
};
static const ModelDef sUnusedDefs_803733D8[2] = {
    { 0, 0, 0.0f, 359.0f, 0x7, 0, 0x2 },
    { 0, -1 },
};
static const ModelDef sDefs_PCA_anim_sa[2] = {
    { 0, 0, 0.0f, 359.0f, 0x7, 0, -1 },
    { 0, -1 },
};
static const ModelDef sDefs_PCA_anim_la[2] = {
    { 0, 0, 0.0f, 959.0f, 0x7, 0, 0x1 },
    { 0, -1 },
};
static const ModelDef sDefs_PCA_warp_ln[2] = {
    { 0, 0, 0.0f, 399.0f, 0x7, 0, -1 },
    { 0, -1 },
};
static const ModelDef sDefs_PCA_warp_lr[2] = {
    { 0, 0, 0.0f, 399.0f, 0x7, 0, -1 },
    { 0, -1 },
};
static const char sPCA_anim_a_dat[] = "PCA_anim_a.dat";
static const char sPCA_anim_sa_dat[] = "PCA_anim_sa.dat";
static const ModelEntry sCup4ModeShort[3] = {
    { sPCA_anim_a_dat, (ModelDef *)sDefs_PCA_anim_a },
    { sPCA_anim_sa_dat, (ModelDef *)sDefs_PCA_anim_sa },
    { 0, 0 }
};
static const char sPCA_warp_ln_dat[] = "PCA_warp_ln.dat";
static const char sPCA_anim_la_dat[] = "PCA_anim_la.dat";
static const ModelEntry sCup4ModeLong[3] = {
    { sPCA_warp_ln_dat, (ModelDef *)sDefs_PCA_warp_ln },
    { sPCA_anim_la_dat, (ModelDef *)sDefs_PCA_anim_la },
    { 0, 0 }
};
static const char sPCA_warp_lr_dat[] = "PCA_warp_lr.dat";
static const ModelEntry sCup4ModeLongReverse[3] = {
    { sPCA_anim_la_dat, (ModelDef *)sDefs_PCA_anim_la },
    { sPCA_warp_lr_dat, (ModelDef *)sDefs_PCA_warp_lr },
    { 0, 0 }
};
static const char spac_jr_dat[] = "pac_jr.dat";
static const char spac_turi_dat[] = "pac_turi.dat";
static const char spac_father_dat[] = "pac_father.dat";
static const char spac_friend_dat[] = "pac_friend.dat";
static const char spac_lady_dat[] = "pac_lady.dat";
static const char spac_baby_dat[] = "pac_baby.dat";
static const ModelEntry sCup4Course0Short[8] = {
    { spac_jr_dat, (ModelDef *)sDefs_pac_jr },
    { spac_turi_dat, (ModelDef *)sDefs_pac_turi },
    { spac_father_dat, (ModelDef *)sDefs_pac_father },
    { spac_friend_dat, (ModelDef *)sDefs_pac_friend },
    { spac_lady_dat, (ModelDef *)sDefs_pac_lady },
    { spac_baby_dat, (ModelDef *)sDefs_pac_baby },
    { sPCA_anim_sa_dat, (ModelDef *)sDefs_PCA_anim_sa },
    { 0, 0 }
};
static const ModelEntry sCup4Course0Long[9] = {
    { spac_jr_dat, (ModelDef *)sDefs_pac_jr_2 },
    { spac_turi_dat, (ModelDef *)sDefs_pac_turi_2 },
    { spac_father_dat, (ModelDef *)sDefs_pac_father_2 },
    { spac_friend_dat, (ModelDef *)sDefs_pac_friend_2 },
    { spac_lady_dat, (ModelDef *)sDefs_pac_lady_2 },
    { spac_baby_dat, (ModelDef *)sDefs_pac_baby_2 },
    { sPCA_anim_la_dat, (ModelDef *)sDefs_PCA_anim_la },
    { sPCA_warp_ln_dat, (ModelDef *)sDefs_PCA_warp_ln },
    { 0, 0 }
};
static const ModelEntry sCup4Course0LongReverse[9] = {
    { spac_jr_dat, (ModelDef *)sDefs_pac_jr_2 },
    { spac_turi_dat, (ModelDef *)sDefs_pac_turi_2 },
    { spac_father_dat, (ModelDef *)sDefs_pac_father_2 },
    { spac_friend_dat, (ModelDef *)sDefs_pac_friend_2 },
    { spac_lady_dat, (ModelDef *)sDefs_pac_lady_2 },
    { spac_baby_dat, (ModelDef *)sDefs_pac_baby_2 },
    { sPCA_anim_la_dat, (ModelDef *)sDefs_PCA_anim_la },
    { sPCA_warp_lr_dat, (ModelDef *)sDefs_PCA_warp_lr },
    { 0, 0 }
};
static const ModelEntry sCup4Course1Short[8] = {
    { spac_jr_dat, (ModelDef *)sDefs_pac_jr },
    { spac_turi_dat, (ModelDef *)sDefs_pac_turi },
    { spac_father_dat, (ModelDef *)sDefs_pac_father },
    { spac_friend_dat, (ModelDef *)sDefs_pac_friend },
    { spac_lady_dat, (ModelDef *)sDefs_pac_lady },
    { spac_baby_dat, (ModelDef *)sDefs_pac_baby },
    { sPCA_anim_sa_dat, (ModelDef *)sDefs_PCA_anim_sa },
    { 0, 0 }
};
static const ModelEntry sCup4Course1Long[9] = {
    { spac_jr_dat, (ModelDef *)sDefs_pac_jr_2 },
    { spac_turi_dat, (ModelDef *)sDefs_pac_turi_2 },
    { spac_father_dat, (ModelDef *)sDefs_pac_father_2 },
    { spac_friend_dat, (ModelDef *)sDefs_pac_friend_2 },
    { spac_lady_dat, (ModelDef *)sDefs_pac_lady_2 },
    { spac_baby_dat, (ModelDef *)sDefs_pac_baby_2 },
    { sPCA_anim_la_dat, (ModelDef *)sDefs_PCA_anim_la },
    { sPCA_warp_ln_dat, (ModelDef *)sDefs_PCA_warp_ln },
    { 0, 0 }
};
static const ModelEntry sCup4Course1LongReverse[9] = {
    { spac_jr_dat, (ModelDef *)sDefs_pac_jr_2 },
    { spac_turi_dat, (ModelDef *)sDefs_pac_turi_2 },
    { spac_father_dat, (ModelDef *)sDefs_pac_father_2 },
    { spac_friend_dat, (ModelDef *)sDefs_pac_friend_2 },
    { spac_lady_dat, (ModelDef *)sDefs_pac_lady_2 },
    { spac_baby_dat, (ModelDef *)sDefs_pac_baby_2 },
    { sPCA_anim_la_dat, (ModelDef *)sDefs_PCA_anim_la },
    { sPCA_warp_lr_dat, (ModelDef *)sDefs_PCA_warp_lr },
    { 0, 0 }
};
static const ModelEntry sCup4Course2Short[8] = {
    { spac_jr_dat, (ModelDef *)sDefs_pac_jr },
    { spac_turi_dat, (ModelDef *)sDefs_pac_turi },
    { spac_father_dat, (ModelDef *)sDefs_pac_father },
    { spac_friend_dat, (ModelDef *)sDefs_pac_friend },
    { spac_lady_dat, (ModelDef *)sDefs_pac_lady },
    { spac_baby_dat, (ModelDef *)sDefs_pac_baby },
    { sPCA_anim_sa_dat, (ModelDef *)sDefs_PCA_anim_sa },
    { 0, 0 }
};
static const ModelEntry sCup4Course2Long[9] = {
    { spac_jr_dat, (ModelDef *)sDefs_pac_jr_2 },
    { spac_turi_dat, (ModelDef *)sDefs_pac_turi_2 },
    { spac_father_dat, (ModelDef *)sDefs_pac_father_2 },
    { spac_friend_dat, (ModelDef *)sDefs_pac_friend_2 },
    { spac_lady_dat, (ModelDef *)sDefs_pac_lady_2 },
    { spac_baby_dat, (ModelDef *)sDefs_pac_baby_2 },
    { sPCA_anim_la_dat, (ModelDef *)sDefs_PCA_anim_la },
    { sPCA_warp_ln_dat, (ModelDef *)sDefs_PCA_warp_ln },
    { 0, 0 }
};
static const ModelEntry sCup4Course2LongReverse[9] = {
    { spac_jr_dat, (ModelDef *)sDefs_pac_jr_2 },
    { spac_turi_dat, (ModelDef *)sDefs_pac_turi_2 },
    { spac_father_dat, (ModelDef *)sDefs_pac_father_2 },
    { spac_friend_dat, (ModelDef *)sDefs_pac_friend_2 },
    { spac_lady_dat, (ModelDef *)sDefs_pac_lady_2 },
    { spac_baby_dat, (ModelDef *)sDefs_pac_baby_2 },
    { sPCA_anim_la_dat, (ModelDef *)sDefs_PCA_anim_la },
    { sPCA_warp_lr_dat, (ModelDef *)sDefs_PCA_warp_lr },
    { 0, 0 }
};
static const ModelEntry sCup4Course3Short[8] = {
    { spac_jr_dat, (ModelDef *)sDefs_pac_jr },
    { spac_turi_dat, (ModelDef *)sDefs_pac_turi },
    { spac_father_dat, (ModelDef *)sDefs_pac_father },
    { spac_friend_dat, (ModelDef *)sDefs_pac_friend },
    { spac_lady_dat, (ModelDef *)sDefs_pac_lady },
    { spac_baby_dat, (ModelDef *)sDefs_pac_baby },
    { sPCA_anim_sa_dat, (ModelDef *)sDefs_PCA_anim_sa },
    { 0, 0 }
};
static const ModelEntry sCup4Course3Long[9] = {
    { spac_jr_dat, (ModelDef *)sDefs_pac_jr_2 },
    { spac_turi_dat, (ModelDef *)sDefs_pac_turi_2 },
    { spac_father_dat, (ModelDef *)sDefs_pac_father_2 },
    { spac_friend_dat, (ModelDef *)sDefs_pac_friend_2 },
    { spac_lady_dat, (ModelDef *)sDefs_pac_lady_2 },
    { spac_baby_dat, (ModelDef *)sDefs_pac_baby_2 },
    { sPCA_anim_la_dat, (ModelDef *)sDefs_PCA_anim_la },
    { sPCA_warp_ln_dat, (ModelDef *)sDefs_PCA_warp_ln },
    { 0, 0 }
};
static const ModelEntry sCup4Course3LongReverse[9] = {
    { spac_jr_dat, (ModelDef *)sDefs_pac_jr_2 },
    { spac_turi_dat, (ModelDef *)sDefs_pac_turi_2 },
    { spac_father_dat, (ModelDef *)sDefs_pac_father_2 },
    { spac_friend_dat, (ModelDef *)sDefs_pac_friend_2 },
    { spac_lady_dat, (ModelDef *)sDefs_pac_lady_2 },
    { spac_baby_dat, (ModelDef *)sDefs_pac_baby_2 },
    { sPCA_anim_la_dat, (ModelDef *)sDefs_PCA_anim_la },
    { sPCA_warp_lr_dat, (ModelDef *)sDefs_PCA_warp_lr },
    { 0, 0 }
};
static const ModelParam sPlace_KPC_d_pacn = { { 1104.0f, 0.0f, 1910.0f }, 0.0f, 0.0f, 0.0f };
static const ModelParam sPlace_KPC_d_pacn_2 = { { 885.0f, 0.0f, 1910.0f }, 0.0f, 0.0f, 0.0f };
static const ModelParam sPlace_KPC_d_pacn_3 = { { 1000.0f, 0.0f, 2282.0f }, 0.0f, 3.1415927f, 0.0f };
static const ModelParam sPlace_KPC_d_pacn_2_2 = { { 994.0f, 0.0f, -3304.0f }, 0.0f, -1.3962634f, 0.0f };
static const ModelParam sPlace_KPC_d_pacn_2_3 = { { 672.0f, 0.0f, -3260.5f }, 0.0f, 1.6667894f, 0.0f };
static const char sKPC_chara_KPC_d_pacn_red_joint[] = "KPC_chara_KPC_d_pacn_red_joint";
static const char sKPC_chara_KPC_d_pacn_gr_joint[] = "KPC_chara_KPC_d_pacn_gr_joint";
static const ModelDef sDefs_KPC_d_pacn[4] = {
    { sKPC_chara_KPC_d_pacn_red_joint, 2, 30.0f, 60.0f, 0x9, (void *)&sPlace_KPC_d_pacn, -1 },
    { sKPC_chara_KPC_d_pacn_gr_joint, 2, 30.0f, 60.0f, 0x9, (void *)&sPlace_KPC_d_pacn_2, -1 },
    { sKPC_chara_KPC_d_pacn_gr_joint, 2, 30.0f, 60.0f, 0x9, (void *)&sPlace_KPC_d_pacn_3, -1 },
    { 0, -1 },
};
static const ModelDef sDefs_KPC_d_pacn_2[3] = {
    { sKPC_chara_KPC_d_pacn_red_joint, 2, 30.0f, 60.0f, 0x9, (void *)&sPlace_KPC_d_pacn_2_2, -1 },
    { sKPC_chara_KPC_d_pacn_gr_joint, 2, 30.0f, 60.0f, 0x9, (void *)&sPlace_KPC_d_pacn_2_3, -1 },
    { 0, -1 },
};
static const ModelParam sPlace_KPC_g_pacn = { { 720.0f, 85.0f, 2015.0f }, 0.0f, 1.5707964f, 0.0f };
static const ModelParam sPlace_KPC_g_pacn_2 = { { 720.0f, 99.0f, 2125.0f }, 0.0f, 1.5707964f, 0.0f };
static const ModelParam sPlace_KPC_g_pacn_3 = { { 720.0f, 86.0f, 2200.0f }, 0.0f, 1.5707964f, 0.0f };
static const ModelParam sPlace_KPC_g_pacn_2_2 = { { 675.0f, 77.0f, 2009.0f }, 0.0f, -1.5707964f, 0.0f };
static const ModelParam sPlace_KPC_g_pacn_2_3 = { { 675.0f, 96.0f, 2070.0f }, 0.0f, -1.5707964f, 0.0f };
static const ModelParam sPlace_KPC_g_pacn_2_4 = { { 675.0f, 82.0f, 2204.0f }, 0.0f, -1.5707964f, 0.0f };
static const ModelParam sPlace_KPC_g_pacn_3_2 = { { 769.0f, 79.0f, -3433.0f }, 0.0f, 0.0f, 0.0f };
static const ModelParam sPlace_KPC_g_pacn_3_3 = { { 867.0f, 88.0f, -3433.0f }, 0.0f, 0.0f, 0.0f };
static const ModelParam sPlace_KPC_g_pacn_3_4 = { { 910.0f, 78.0f, -3433.0f }, 0.0f, 0.0f, 0.0f };
static const ModelParam sPlace_KPC_g_pacn_4 = { { 910.0f, 78.0f, -3460.0f }, 0.0f, 3.1415927f, 0.0f };
static const ModelParam sPlace_KPC_g_pacn_4_2 = { { 853.0f, 94.0f, -3460.0f }, 0.0f, 3.1415927f, 0.0f };
static const ModelParam sPlace_KPC_g_pacn_4_3 = { { 780.0f, 81.0f, -3460.0f }, 0.0f, 3.1415927f, 0.0f };
static const char sKPC_chara_KPC_g_pacn_red_joint[] = "KPC_chara_KPC_g_pacn_red_joint";
static const char sKPC_chara_KPC_g_pacn_gr_joint[] = "KPC_chara_KPC_g_pacn_gr_joint";
static const ModelDef sDefs_KPC_g_pacn[4] = {
    { sKPC_chara_KPC_g_pacn_red_joint, 2, 40.0f, 60.0f, 0x1, (void *)&sPlace_KPC_g_pacn, -1 },
    { sKPC_chara_KPC_g_pacn_gr_joint, 2, 40.0f, 60.0f, 0x1, (void *)&sPlace_KPC_g_pacn_2, -1 },
    { sKPC_chara_KPC_g_pacn_red_joint, 2, 40.0f, 60.0f, 0x1, (void *)&sPlace_KPC_g_pacn_3, -1 },
    { 0, -1 },
};
static const ModelDef sDefs_KPC_g_pacn_2[4] = {
    { sKPC_chara_KPC_g_pacn_red_joint, 2, 40.0f, 60.0f, 0x1, (void *)&sPlace_KPC_g_pacn_2_2, -1 },
    { sKPC_chara_KPC_g_pacn_gr_joint, 2, 40.0f, 60.0f, 0x1, (void *)&sPlace_KPC_g_pacn_2_3, -1 },
    { sKPC_chara_KPC_g_pacn_red_joint, 2, 40.0f, 60.0f, 0x1, (void *)&sPlace_KPC_g_pacn_2_4, -1 },
    { 0, -1 },
};
static const ModelDef sDefs_KPC_g_pacn_3[7] = {
    { sKPC_chara_KPC_g_pacn_red_joint, 2, 40.0f, 60.0f, 0x1, (void *)&sPlace_KPC_g_pacn_2_2, -1 },
    { sKPC_chara_KPC_g_pacn_gr_joint, 2, 40.0f, 60.0f, 0x1, (void *)&sPlace_KPC_g_pacn_2_3, -1 },
    { sKPC_chara_KPC_g_pacn_red_joint, 2, 40.0f, 60.0f, 0x1, (void *)&sPlace_KPC_g_pacn_2_4, -1 },
    { sKPC_chara_KPC_g_pacn_red_joint, 2, 40.0f, 60.0f, 0x1, (void *)&sPlace_KPC_g_pacn_3_2, -1 },
    { sKPC_chara_KPC_g_pacn_gr_joint, 2, 40.0f, 60.0f, 0x1, (void *)&sPlace_KPC_g_pacn_3_3, -1 },
    { sKPC_chara_KPC_g_pacn_red_joint, 2, 40.0f, 60.0f, 0x1, (void *)&sPlace_KPC_g_pacn_3_4, -1 },
    { 0, -1 },
};
static const ModelDef sDefs_KPC_g_pacn_4[7] = {
    { sKPC_chara_KPC_g_pacn_red_joint, 2, 40.0f, 60.0f, 0x1, (void *)&sPlace_KPC_g_pacn_2_2, -1 },
    { sKPC_chara_KPC_g_pacn_gr_joint, 2, 40.0f, 60.0f, 0x1, (void *)&sPlace_KPC_g_pacn_2_3, -1 },
    { sKPC_chara_KPC_g_pacn_red_joint, 2, 40.0f, 60.0f, 0x1, (void *)&sPlace_KPC_g_pacn_2_4, -1 },
    { sKPC_chara_KPC_g_pacn_red_joint, 2, 40.0f, 60.0f, 0x1, (void *)&sPlace_KPC_g_pacn_4, -1 },
    { sKPC_chara_KPC_g_pacn_gr_joint, 2, 40.0f, 60.0f, 0x1, (void *)&sPlace_KPC_g_pacn_4_2, -1 },
    { sKPC_chara_KPC_g_pacn_red_joint, 2, 40.0f, 60.0f, 0x1, (void *)&sPlace_KPC_g_pacn_4_3, -1 },
    { 0, -1 },
};
static const ModelParam sPlace_KPC_dosn = { { 1970.0f, 0.0f, -1220.0f }, 0.0f, -1.5707964f, 0.0f };
static const ModelParam sPlace_KPC_dosn_2 = { { 1970.0f, 0.0f, -957.0f }, 0.0f, -1.5707964f, 0.0f };
static const ModelParam sPlace_KPC_dosn_3 = { { 1970.0f, 0.0f, -710.0f }, 0.0f, -1.5707964f, 0.0f };
static const ModelParam sPlace_KPC_dosn_4 = { { -567.0f, 5.5f, -1869.5f }, 0.0f, 2.268928f, 0.0f };
static const ModelParam sPlace_KPC_dosn_5 = { { -567.0f, 5.5f, -1649.0f }, 0.0f, 2.268928f, 0.0f };
static const ModelParam sPlace_KPC_dosn_6 = { { -567.0f, 5.5f, -1437.5f }, 0.0f, 2.268928f, 0.0f };
static const ModelParam sPlace_KPC_dosn_7 = { { -1131.5f, 101.0f, 2742.5f }, 0.0f, 2.7925267f, 0.0f };
static const ModelParam sPlace_KPC_dosn_8 = { { -1157.0f, 25.5f, 2553.0f }, 0.0f, 2.7925267f, 0.0f };
static const ModelParam sPlace_KPC_dosn_9 = { { -1079.0f, 11.2f, 2389.0f }, 0.0f, 2.7925267f, 0.0f };
static const char sKPC_chara_KPC_dosn_blue_joint[] = "KPC_chara_KPC_dosn_blue_joint";
static const char sKPC_chara_KPC_dosn_yellow_joint[] = "KPC_chara_KPC_dosn_yellow_joint";
static const char sKPC_chara_KPC_dosn_red_joint[] = "KPC_chara_KPC_dosn_red_joint";
static const ModelDef sDefs_KPC_dosn[10] = {
    { sKPC_chara_KPC_dosn_blue_joint, 2, 80.0f, 120.0f, 0x9, (void *)&sPlace_KPC_dosn, -1 },
    { sKPC_chara_KPC_dosn_yellow_joint, 2, 80.0f, 120.0f, 0x9, (void *)&sPlace_KPC_dosn_2, -1 },
    { sKPC_chara_KPC_dosn_red_joint, 2, 80.0f, 120.0f, 0x9, (void *)&sPlace_KPC_dosn_3, -1 },
    { sKPC_chara_KPC_dosn_blue_joint, 2, 80.0f, 120.0f, 0x9, (void *)&sPlace_KPC_dosn_4, -1 },
    { sKPC_chara_KPC_dosn_yellow_joint, 2, 80.0f, 120.0f, 0x9, (void *)&sPlace_KPC_dosn_5, -1 },
    { sKPC_chara_KPC_dosn_red_joint, 2, 80.0f, 120.0f, 0x9, (void *)&sPlace_KPC_dosn_6, -1 },
    { sKPC_chara_KPC_dosn_yellow_joint, 2, 80.0f, 120.0f, 0x9, (void *)&sPlace_KPC_dosn_7, -1 },
    { sKPC_chara_KPC_dosn_blue_joint, 2, 80.0f, 120.0f, 0x9, (void *)&sPlace_KPC_dosn_8, -1 },
    { sKPC_chara_KPC_dosn_red_joint, 2, 80.0f, 120.0f, 0x9, (void *)&sPlace_KPC_dosn_9, -1 },
    { 0, -1 },
};
static const ModelDef sDefs_KPC_dosn_2[7] = {
    { sKPC_chara_KPC_dosn_blue_joint, 2, 80.0f, 120.0f, 0x9, (void *)&sPlace_KPC_dosn_4, -1 },
    { sKPC_chara_KPC_dosn_yellow_joint, 2, 80.0f, 120.0f, 0x9, (void *)&sPlace_KPC_dosn_5, -1 },
    { sKPC_chara_KPC_dosn_red_joint, 2, 80.0f, 120.0f, 0x9, (void *)&sPlace_KPC_dosn_6, -1 },
    { sKPC_chara_KPC_dosn_yellow_joint, 2, 80.0f, 120.0f, 0x9, (void *)&sPlace_KPC_dosn_7, -1 },
    { sKPC_chara_KPC_dosn_blue_joint, 2, 80.0f, 120.0f, 0x9, (void *)&sPlace_KPC_dosn_8, -1 },
    { sKPC_chara_KPC_dosn_red_joint, 2, 80.0f, 120.0f, 0x9, (void *)&sPlace_KPC_dosn_9, -1 },
    { 0, -1 },
};
static const ModelParam sPlace_koopa_jr = { { -680.0f, 166.5f, -15.5f }, 0.0f, 1.5707964f, 0.0f };
static const ModelDef sDefs_koopa_jr[2] = {
    { 0, 2, 60.0f, 110.0f, 0xD, (void *)&sPlace_koopa_jr, -1 },
    { 0, -1 },
};
static const char sKPC_d_pacn_dat[] = "KPC_d_pacn.dat";
static const char sKPC_g_pacn_dat[] = "KPC_g_pacn.dat";
static const char sKPC_dosn_dat[] = "KPC_dosn.dat";
static const char skoopa_jr_dat[] = "koopa_jr.dat";
static const ModelEntry sCup5Short[5] = {
    { sKPC_d_pacn_dat, (ModelDef *)sDefs_KPC_d_pacn },
    { sKPC_g_pacn_dat, (ModelDef *)sDefs_KPC_g_pacn },
    { sKPC_dosn_dat, (ModelDef *)sDefs_KPC_dosn },
    { skoopa_jr_dat, (ModelDef *)sDefs_koopa_jr },
    { 0, 0 }
};
static const ModelEntry sCup5ShortReverse[5] = {
    { sKPC_d_pacn_dat, (ModelDef *)sDefs_KPC_d_pacn_2 },
    { sKPC_g_pacn_dat, (ModelDef *)sDefs_KPC_g_pacn_2 },
    { sKPC_dosn_dat, (ModelDef *)sDefs_KPC_dosn },
    { skoopa_jr_dat, (ModelDef *)sDefs_koopa_jr },
    { 0, 0 }
};
static const ModelEntry sCup5Long[4] = {
    { sKPC_d_pacn_dat, (ModelDef *)sDefs_KPC_d_pacn_2 },
    { sKPC_dosn_dat, (ModelDef *)sDefs_KPC_dosn_2 },
    { sKPC_g_pacn_dat, (ModelDef *)sDefs_KPC_g_pacn_3 },
    { 0, 0 }
};
static const ModelEntry sCup5LongReverse[4] = {
    { sKPC_d_pacn_dat, (ModelDef *)sDefs_KPC_d_pacn_2 },
    { sKPC_dosn_dat, (ModelDef *)sDefs_KPC_dosn_2 },
    { sKPC_g_pacn_dat, (ModelDef *)sDefs_KPC_g_pacn_4 },
    { 0, 0 }
};
static const char sRB_gate_s_in_shr_joint[] = "RB_gate_s_in_shr_joint";
static const char sRB_gate_s_out_shr_joint[] = "RB_gate_s_out_shr_joint";
static const char sRB_gate_s_in_org_joint[] = "RB_gate_s_in_org_joint";
static const char sRB_gate_s_out_org_joint[] = "RB_gate_s_out_org_joint";
static const ModelDef sDefs_RBA_s_warp[5] = {
    { sRB_gate_s_in_shr_joint, 0, 800.0f, 600.0f, 0x1, 0, 0x1 },
    { sRB_gate_s_out_shr_joint, 0, 800.0f, 600.0f, 0x1, 0, 0x1 },
    { sRB_gate_s_in_org_joint, 0, 800.0f, 600.0f, 0x1, 0, 0xE },
    { sRB_gate_s_out_org_joint, 0, 800.0f, 600.0f, 0x1, 0, 0xE },
    { 0, -1 },
};
static const char sRB_gate_sr_in_shr_joint[] = "RB_gate_sr_in_shr_joint";
static const char sRB_gate_sr_out_shr_joint[] = "RB_gate_sr_out_shr_joint";
static const char sRB_gate_sr_in_org_joint[] = "RB_gate_sr_in_org_joint";
static const char sRB_gate_sr_out_org_joint[] = "RB_gate_sr_out_org_joint";
static const ModelDef sDefs_RBA_sr_warp[5] = {
    { sRB_gate_sr_in_shr_joint, 0, 800.0f, 600.0f, 0x1, 0, 0x1 },
    { sRB_gate_sr_out_shr_joint, 0, 800.0f, 600.0f, 0x1, 0, 0x1 },
    { sRB_gate_sr_in_org_joint, 0, 800.0f, 600.0f, 0x1, 0, 0xE },
    { sRB_gate_sr_out_org_joint, 0, 800.0f, 600.0f, 0x1, 0, 0xE },
    { 0, -1 },
};
static const char sRB_gate_l_in_shr_joint[] = "RB_gate_l_in_shr_joint";
static const char sRB_gate_l_out_shr_joint[] = "RB_gate_l_out_shr_joint";
static const char sRB_gate_l_in_org_joint[] = "RB_gate_l_in_org_joint";
static const char sRB_gate_l_out_org_joint[] = "RB_gate_l_out_org_joint";
static const ModelDef sDefs_RBA_l_warp[5] = {
    { sRB_gate_l_in_shr_joint, 0, 800.0f, 600.0f, 0x1, 0, 0x1 },
    { sRB_gate_l_out_shr_joint, 0, 800.0f, 600.0f, 0x1, 0, 0x1 },
    { sRB_gate_l_in_org_joint, 0, 800.0f, 600.0f, 0x1, 0, 0x3FE },
    { sRB_gate_l_out_org_joint, 0, 800.0f, 600.0f, 0x1, 0, 0x3FE },
    { 0, -1 },
};
static const char sRB_gate_lr_in_shr_joint[] = "RB_gate_lr_in_shr_joint";
static const char sRB_gate_lr_out_shr_joint[] = "RB_gate_lr_out_shr_joint";
static const char sRB_gate_lr_in_org_joint[] = "RB_gate_lr_in_org_joint";
static const char sRB_gate_lr_out_org_joint[] = "RB_gate_lr_out_org_joint";
static const ModelDef sDefs_RBA_lr_warp[5] = {
    { sRB_gate_lr_in_shr_joint, 0, 800.0f, 600.0f, 0x1, 0, 0x1 },
    { sRB_gate_lr_out_shr_joint, 0, 800.0f, 600.0f, 0x1, 0, 0x1 },
    { sRB_gate_lr_in_org_joint, 0, 800.0f, 600.0f, 0x1, 0, 0x3FE },
    { sRB_gate_lr_out_org_joint, 0, 800.0f, 600.0f, 0x1, 0, 0x3FE },
    { 0, -1 },
};
static const ModelDef sDefs_RBA_anim_aurora[1] = {
    { 0, -1 },
};
static const ModelDef sDefs_RBA_anim_auroralong[1] = {
    { 0, -1 },
};
static const ModelDef sDefs_RBA_anim_auroralong_r[1] = {
    { 0, -1 },
};
static const char sRBA_anim_as_kino_a_joint[] = "RBA_anim_as_kino_a_joint";
static const char sRBA_anim_as_kino_b_joint[] = "RBA_anim_as_kino_b_joint";
static const char sRBA_anim_as_kino_c_joint[] = "RBA_anim_as_kino_c_joint";
static const char sRBA_anim_as_kino_d_joint[] = "RBA_anim_as_kino_d_joint";
static const char sRBA_anim_as_syabon_a_joint[] = "RBA_anim_as_syabon_a_joint";
static const char sRBA_anim_as_syabon_b_joint[] = "RBA_anim_as_syabon_b_joint";
static const char sRBA_anim_as_waterfall_a_joint[] = "RBA_anim_as_waterfall_a_joint";
static const char sRBA_anim_as_waterfall_b_joint[] = "RBA_anim_as_waterfall_b_joint";
static const char sRBA_anim_as_waterfall_c_joint[] = "RBA_anim_as_waterfall_c_joint";
static const char sRBA_anim_as_waterfall_d_joint[] = "RBA_anim_as_waterfall_d_joint";
static const char sRBA_anim_as_waterfall_e_joint[] = "RBA_anim_as_waterfall_e_joint";
static const ModelDef sDefs_RBA_anim_as[12] = {
    { sRBA_anim_as_kino_a_joint, 0, 300.0f, 360.0f, 0x1, 0, 0xE },
    { sRBA_anim_as_kino_b_joint, 0, 50.0f, 360.0f, 0x11, 0, 0xE },
    { sRBA_anim_as_kino_c_joint, 0, 350.0f, 360.0f, 0x1, 0, 0xE },
    { sRBA_anim_as_kino_d_joint, 0, 520.0f, 360.0f, 0x1, 0, 0xE },
    { sRBA_anim_as_syabon_a_joint, 0, 2200.0f, 360.0f, 0x1, 0, 0xE },
    { sRBA_anim_as_syabon_b_joint, 0, 2100.0f, 360.0f, 0x1, 0, 0xE },
    { sRBA_anim_as_waterfall_a_joint, 0, 750.0f, 360.0f, 0x1, 0, 0xE },
    { sRBA_anim_as_waterfall_b_joint, 0, 1100.0f, 360.0f, 0x1, 0, 0xE },
    { sRBA_anim_as_waterfall_c_joint, 0, 500.0f, 360.0f, 0x1, 0, 0xE },
    { sRBA_anim_as_waterfall_d_joint, 0, 650.0f, 360.0f, 0x1, 0, 0xE },
    { sRBA_anim_as_waterfall_e_joint, 0, 750.0f, 360.0f, 0x1, 0, 0xE },
    { 0, -1 },
};
static const char sRBA_anim_la_kino_a_joint[] = "RBA_anim_la_kino_a_joint";
static const char sRBA_anim_la_kino_b_joint[] = "RBA_anim_la_kino_b_joint";
static const char sRBA_anim_la_kino_c_joint[] = "RBA_anim_la_kino_c_joint";
static const char sRBA_anim_la_kino_d_joint[] = "RBA_anim_la_kino_d_joint";
static const char sRBA_anim_la_kino_e_joint[] = "RBA_anim_la_kino_e_joint";
static const char sRBA_anim_la_syabon_a_joint[] = "RBA_anim_la_syabon_a_joint";
static const char sRBA_anim_la_waterfall_a_joint[] = "RBA_anim_la_waterfall_a_joint";
static const char sRBA_anim_la_waterfall_b_joint[] = "RBA_anim_la_waterfall_b_joint";
static const char sRBA_anim_la_waterfall_c_joint[] = "RBA_anim_la_waterfall_c_joint";
static const char sRBA_anim_la_waterfall_d_joint[] = "RBA_anim_la_waterfall_d_joint";
static const char sRBA_anim_la_waterfall_e_joint[] = "RBA_anim_la_waterfall_e_joint";
static const ModelDef sDefs_RBA_anim_al[12] = {
    { sRBA_anim_la_kino_a_joint, 0, 250.0f, 360.0f, 0x11, 0, 0x3FE },
    { sRBA_anim_la_kino_b_joint, 0, 150.0f, 360.0f, 0x11, 0, 0x3FE },
    { sRBA_anim_la_kino_c_joint, 0, 530.0f, 360.0f, 0x1, 0, 0x3FE },
    { sRBA_anim_la_kino_d_joint, 0, 95.0f, 360.0f, 0x1, 0, 0x3FE },
    { sRBA_anim_la_kino_e_joint, 0, 50.0f, 360.0f, 0x11, 0, 0x3FE },
    { sRBA_anim_la_syabon_a_joint, 0, 2200.0f, 360.0f, 0x1, 0, 0x3FE },
    { sRBA_anim_la_waterfall_a_joint, 0, 550.0f, 360.0f, 0x1, 0, 0x3FE },
    { sRBA_anim_la_waterfall_b_joint, 0, 550.0f, 360.0f, 0x1, 0, 0x3FE },
    { sRBA_anim_la_waterfall_c_joint, 0, 550.0f, 360.0f, 0x1, 0, 0x3FE },
    { sRBA_anim_la_waterfall_d_joint, 0, 550.0f, 360.0f, 0x1, 0, 0x3FE },
    { sRBA_anim_la_waterfall_e_joint, 0, 550.0f, 360.0f, 0x1, 0, 0x3FE },
    { 0, -1 },
};
static const char sRBA_anim_la_r_kino_a_joint[] = "RBA_anim_la_r_kino_a_joint";
static const char sRBA_anim_la_r_kino_b_joint[] = "RBA_anim_la_r_kino_b_joint";
static const char sRBA_anim_la_r_kino_c_joint[] = "RBA_anim_la_r_kino_c_joint";
static const char sRBA_anim_la_r_kino_d_joint[] = "RBA_anim_la_r_kino_d_joint";
static const char sRBA_anim_la_r_kino_e_joint[] = "RBA_anim_la_r_kino_e_joint";
static const char sRBA_anim_la_r_syabon_a_joint[] = "RBA_anim_la_r_syabon_a_joint";
static const char sRBA_anim_la_r_waterfall_a_joint[] = "RBA_anim_la_r_waterfall_a_joint";
static const char sRBA_anim_la_r_waterfall_b_joint[] = "RBA_anim_la_r_waterfall_b_joint";
static const char sRBA_anim_la_r_waterfall_c_joint[] = "RBA_anim_la_r_waterfall_c_joint";
static const char sRBA_anim_la_r_waterfall_d_joint[] = "RBA_anim_la_r_waterfall_d_joint";
static const char sRBA_anim_la_r_waterfall_e_joint[] = "RBA_anim_la_r_waterfall_e_joint";
static const ModelDef sDefs_RBA_anim_al_r[12] = {
    { sRBA_anim_la_r_kino_a_joint, 0, 180.0f, 360.0f, 0x11, 0, 0x3FE },
    { sRBA_anim_la_r_kino_b_joint, 0, 210.0f, 360.0f, 0x11, 0, 0x3FE },
    { sRBA_anim_la_r_kino_c_joint, 0, 210.0f, 360.0f, 0x11, 0, 0x3FE },
    { sRBA_anim_la_r_kino_d_joint, 0, 400.0f, 360.0f, 0x11, 0, 0x3FE },
    { sRBA_anim_la_r_kino_e_joint, 0, 160.0f, 360.0f, 0x1, 0, 0x3FE },
    { sRBA_anim_la_r_syabon_a_joint, 0, 1900.0f, 360.0f, 0x1, 0, 0x3FE },
    { sRBA_anim_la_r_waterfall_a_joint, 0, 500.0f, 360.0f, 0x1, 0, 0x3FE },
    { sRBA_anim_la_r_waterfall_b_joint, 0, 500.0f, 360.0f, 0x1, 0, 0x3FE },
    { sRBA_anim_la_r_waterfall_c_joint, 0, 500.0f, 360.0f, 0x1, 0, 0x3FE },
    { sRBA_anim_la_r_waterfall_d_joint, 0, 500.0f, 360.0f, 0x1, 0, 0x3FE },
    { sRBA_anim_la_r_waterfall_e_joint, 0, 500.0f, 360.0f, 0x1, 0, 0x3FE },
    { 0, -1 },
};
static const ModelParam sPlace_obj_geso = { { -5148.41f, -1994.93f, 1852.05f }, 0.0f, 3.1415927f, 0.0f };
static const ModelParam sPlace_obj_geso_2 = { { -1690.64f, -2460.75f, 2915.615f }, 0.0f, 2.0943952f, 0.0f };
static const ModelParam sPlace_obj_geso_3 = { { -7203.06f, -2678.26f, 5456.027f }, 0.0f, 0.0f, 0.0f };
static const ModelParam sPlace_obj_geso_2_2 = { { -3830.04f, -1173.05f, 1667.792f }, 0.0f, -1.0471976f, 0.0f };
static const ModelParam sPlace_obj_geso_2_3 = { { -5415.99f, -1463.51f, 729.767f }, 0.0f, 0.6981317f, 0.0f };
static const ModelParam sPlace_obj_geso_2_4 = { { -3190.2f, -3112.55f, 4308.61f }, 0.0f, 0.0f, 0.0f };
static const ModelParam sPlace_obj_geso_3_2 = { { -4238.25f, 41.0404f, 1308.0f }, 0.0f, 2.6179938f, 0.0f };
static const ModelParam sPlace_obj_geso_3_3 = { { -3398.65f, 101.5633f, 2738.811f }, 0.0f, 4.1887903f, 0.0f };
static const ModelParam sPlace_obj_geso_3_4 = { { -4236.25f, 103.2298f, 3668.012f }, 0.0f, 2.443461f, 0.0f };
static const ModelParam sPlace_Unused_8037515C = { { -4261.62f, -433.46f, 610.8665f }, 0.0f, 2.268928f, 0.0f };
static const ModelParam sPlace_Unused_8037515C_2 = { { -2995.97f, -1283.85f, 1211.873f }, 0.0f, 3.4906585f, 0.0f };
static const ModelParam sPlace_Unused_8037515C_3 = { { -7055.93f, -2077.01f, 1679.653f }, 0.0f, 1.7453293f, 0.0f };
static const ModelParam sPlace_Unused_8037515C_4 = { { -5146.07f, -450.817f, 572.424f }, 0.0f, 0.87266463f, 0.0f };
static const ModelParam sPlace_obj_geso_4 = { { -3514.5f, -609.82f, 2986.171f }, 0.0f, -0.87266463f, 0.0f };
static const ModelParam sPlace_obj_geso_4_2 = { { -3787.39f, -1831.55f, 1893.304f }, 0.0f, 3.8397243f, 0.0f };
static const ModelParam sPlace_obj_geso_4_3 = { { -4055.43f, -2366.17f, 806.6243f }, 0.0f, 2.268928f, 0.0f };
static const char sobj_geso_joint[] = "obj_geso_joint";
static const ModelDef sDefs_obj_geso[4] = {
    { sobj_geso_joint, 2, 120.0f, 100.0f, 0x11, (void *)&sPlace_obj_geso, 0x3FE },
    { sobj_geso_joint, 2, 120.0f, 100.0f, 0x11, (void *)&sPlace_obj_geso_2, 0x3FE },
    { sobj_geso_joint, 2, 120.0f, 100.0f, 0x11, (void *)&sPlace_obj_geso_3, 0x3FE },
    { 0, -1 },
};
static const ModelDef sDefs_obj_geso_2[4] = {
    { sobj_geso_joint, 2, 120.0f, 100.0f, 0x11, (void *)&sPlace_obj_geso_2_2, 0x3FE },
    { sobj_geso_joint, 2, 120.0f, 100.0f, 0x11, (void *)&sPlace_obj_geso_2_3, 0x3FE },
    { sobj_geso_joint, 2, 120.0f, 100.0f, 0x11, (void *)&sPlace_obj_geso_2_4, 0x3FE },
    { 0, -1 },
};
static const ModelDef sDefs_obj_geso_3[4] = {
    { sobj_geso_joint, 2, 120.0f, 100.0f, 0x11, (void *)&sPlace_obj_geso_3_2, 0xE },
    { sobj_geso_joint, 2, 120.0f, 100.0f, 0x11, (void *)&sPlace_obj_geso_3_3, 0xE },
    { sobj_geso_joint, 2, 120.0f, 100.0f, 0x11, (void *)&sPlace_obj_geso_3_4, 0xE },
    { 0, -1 },
};
static const ModelDef sUnusedDefs_8037515C[5] = {
    { sobj_geso_joint, 2, 120.0f, 100.0f, 0x11, (void *)&sPlace_Unused_8037515C, 0x3FE },
    { sobj_geso_joint, 2, 120.0f, 100.0f, 0x11, (void *)&sPlace_Unused_8037515C_2, 0x3FE },
    { sobj_geso_joint, 2, 120.0f, 100.0f, 0x11, (void *)&sPlace_Unused_8037515C_3, 0x3FE },
    { sobj_geso_joint, 2, 120.0f, 100.0f, 0x11, (void *)&sPlace_Unused_8037515C_4, 0x3FE },
    { 0, -1 },
};
static const ModelDef sDefs_obj_geso_4[4] = {
    { sobj_geso_joint, 2, 120.0f, 100.0f, 0x11, (void *)&sPlace_obj_geso_4, 0x3FE },
    { sobj_geso_joint, 2, 120.0f, 100.0f, 0x11, (void *)&sPlace_obj_geso_4_2, 0x3FE },
    { sobj_geso_joint, 2, 120.0f, 100.0f, 0x11, (void *)&sPlace_obj_geso_4_3, 0x3FE },
    { 0, -1 },
};
static const ModelParam sPlace_obj_utubo = { { -3774.02f, 444.9935f, 5895.402f }, 0.011835078f, -3.160704f, -0.19925725f };
static const ModelParam sPlace_obj_utubo_2 = { { -4598.34f, 103.9875f, 178.5016f }, -0.21816616f, -2.6006978f, 0.26074347f };
static const ModelParam sPlace_Unused_8037534C = { { -3447.12f, -2573.62f, 3433.146f }, -0.39673254f, -2.0587728f, 0.42558283f };
static const ModelParam sPlace_Unused_8037534C_2 = { { -5086.0f, -2564.47f, 3663.878f }, -3.1559217f, -3.9062562f, 3.1378732f };
static const ModelParam sPlace_obj_utubo_2_2 = { { -3532.29f, -3123.44f, -1516.24f }, 0.019062487f, 0.80928123f, 0.12202469f };
static const ModelParam sPlace_obj_utubo_2_3 = { { -2793.44f, -3053.88f, 15.4991f }, -3.1559217f, -1.1262627f, 3.1415927f };
static const char sobj_utubo_joint[] = "obj_utubo_joint";
static const ModelDef sDefs_obj_utubo[3] = {
    { sobj_utubo_joint, 2, 800.0f, 120.0f, 0x1, (void *)&sPlace_obj_utubo, 0xE },
    { sobj_utubo_joint, 2, 800.0f, 120.0f, 0x1, (void *)&sPlace_obj_utubo_2, 0xE },
    { 0, -1 },
};
static const ModelDef sUnusedDefs_8037534C[3] = {
    { sobj_utubo_joint, 2, 800.0f, 120.0f, 0x1, (void *)&sPlace_Unused_8037534C, 0x3FE },
    { sobj_utubo_joint, 2, 800.0f, 120.0f, 0x1, (void *)&sPlace_Unused_8037534C_2, 0x3FE },
    { 0, -1 },
};
static const ModelDef sDefs_obj_utubo_2[3] = {
    { sobj_utubo_joint, 2, 800.0f, 120.0f, 0x1, (void *)&sPlace_obj_utubo_2_2, 0x3FE },
    { sobj_utubo_joint, 2, 800.0f, 120.0f, 0x1, (void *)&sPlace_obj_utubo_2_3, 0x3FE },
    { 0, -1 },
};
static const Vec3f sPathPoints_obj_dolfin[8] = {
    { -5073.33f, -70.1741f, 1103.726f },
    { -3772.35f, 198.6519f, 1177.327f },
    { -3643.01f, 187.5432f, 1677.027f },
    { -4222.09f, 198.6202f, 1969.318f },
    { -4237.95f, 209.5047f, 2394.428f },
    { -3690.01f, 194.9168f, 2642.599f },
    { -3751.98f, 159.6336f, 3178.872f },
    { -5081.13f, 184.1657f, 3160.608f },
};
static const Vec3f sPathPoints_obj_dolfin_2[8] = {
    { -2790.17f, 73.0242f, 1456.673f },
    { -3985.28f, 278.3566f, 1530.273f },
    { -4114.62f, 237.9431f, 2029.973f },
    { -3735.18f, 226.9817f, 2322.264f },
    { -3719.32f, 230.2515f, 2747.374f },
    { -4009.88f, 233.2913f, 2995.545f },
    { -3947.91f, 188.7574f, 3531.817f },
    { -2199.61f, -73.4874f, 3504.422f },
};
static const ModelPath sPath_obj_dolfin = { (Vec3f *)sPathPoints_obj_dolfin, 8, 0.008333334f };
static const ModelPath sPath_obj_dolfin_2 = { (Vec3f *)sPathPoints_obj_dolfin_2, 8, 0.008333334f };
static const char sobj_dolfin_joint[] = "obj_dolfin_joint";
static const ModelDef sDefs_obj_dolfin[3] = {
    { sobj_dolfin_joint, 3, 200.0f, 60.0f, 0x1, (void *)&sPath_obj_dolfin, 0xE },
    { sobj_dolfin_joint, 3, 200.0f, 60.0f, 0x1, (void *)&sPath_obj_dolfin_2, 0xE },
    { 0, -1 },
};
static const Vec3f sPathPoints_obj_shark[4] = {
    { -3375.23f, 179.5134f, -116.808f },
    { -4204.98f, -257.807f, -44.9933f },
    { -4139.99f, -234.021f, 549.4822f },
    { -3289.07f, 174.2655f, 421.7146f },
};
static const Vec3f sPathPoints_obj_shark_2[4] = {
    { -3351.26f, -2008.12f, 2812.606f },
    { -4177.81f, -2204.35f, 2746.68f },
    { -4293.73f, -2223.96f, 3333.509f },
    { -3433.65f, -2056.23f, 3435.128f },
};
static const Vec3f sPathPoints_obj_shark_3[4] = {
    { -6441.89f, -2439.71f, 5529.119f },
    { -6724.32f, -2451.77f, 4956.356f },
    { -7210.0f, -2474.95f, 5223.252f },
    { -6934.71f, -2482.34f, 5792.759f },
};
static const Vec3f sPathPoints_obj_shark_2_2[4] = {
    { -4756.97f, -536.825f, 2532.659f },
    { -4220.15f, -605.858f, 2414.024f },
    { -4272.22f, -598.469f, 2743.589f },
    { -4794.14f, -548.884f, 2702.467f },
};
static const Vec3f sPathPoints_obj_shark_2_3[4] = {
    { -3263.08f, -881.918f, 1213.169f },
    { -4524.87f, -900.689f, 1092.43f },
    { -4603.78f, -920.297f, 1567.169f },
    { -3710.69f, -903.545f, 1715.103f },
};
static const Vec3f sPathPoints_obj_shark_2_4[4] = {
    { -2791.19f, -2889.7f, -4186.13f },
    { -2872.09f, -2936.63f, -3807.6f },
    { -3537.13f, -2938.47f, -3806.89f },
    { -6934.71f, -2894.52f, -4189.61f },
};
static const Vec3f sPathPoints_Unused_803759A8[4] = {
    { -2151.58f, 295.8005f, -1862.38f },
    { -2361.06f, 283.741f, -2436.7f },
    { -2846.74f, 260.5587f, -2211.5f },
    { -2649.72f, 253.1692f, -1698.06f },
};
static const Vec3f sPathPoints_Unused_803759A8_2[4] = {
    { -4329.53f, 386.092f, 2637.034f },
    { -5082.75f, 380.3309f, 2571.108f },
    { -5184.02f, 396.67f, 3297.25f },
    { -4397.26f, 373.9259f, 3398.868f },
};
static const Vec3f sPathPoints_Unused_803759A8_3[4] = {
    { -2689.4f, 443.419f, 4038.055f },
    { -3257.71f, 432.616f, 4069.248f },
    { -3270.57f, 457.6185f, 4694.567f },
    { -2696.29f, 438.1711f, 4691.373f },
};
static const Vec3f sPathPoints_Unused_80375A18[4] = {
    { -3572.55f, 95.0f, 50.0f },
    { -4204.98f, -90.0f, 23.6817f },
    { -4231.06f, -66.2141f, 550.0f },
    { -3577.47f, 88.5355f, 520.0f },
};
static const Vec3f sPathPoints_Unused_80375A18_2[4] = {
    { -1908.07f, -868.433f, 553.109f },
    { -2661.3f, -1064.66f, 487.1829f },
    { -2762.56f, -1084.27f, 1213.324f },
    { -1975.8f, -916.547f, 1314.943f },
};
static const Vec3f sPathPoints_Unused_80375A18_3[4] = {
    { -5889.93f, -1622.31f, 1465.602f },
    { -6172.36f, -1634.37f, 892.8392f },
    { -6658.04f, -1657.55f, 1159.735f },
    { -6382.75f, -1664.94f, 1729.242f },
};
static const Vec3f sPathPoints_obj_shark_3_2[4] = {
    { -5849.82f, -691.363f, 2681.404f },
    { -6132.26f, -703.423f, 2108.641f },
    { -6617.93f, -726.605f, 2375.537f },
    { -6342.65f, -733.994f, 2945.044f },
};
static const Vec3f sPathPoints_obj_shark_3_3[4] = {
    { -5996.17f, -2313.57f, -42.6456f },
    { -6564.48f, -2324.37f, -11.4528f },
    { -6577.34f, -2299.37f, 613.8666f },
    { -6003.07f, -2318.82f, 610.6722f },
};
static const Vec3f sPathPoints_obj_shark_3_4[4] = {
    { -1967.26f, -1414.66f, 454.4614f },
    { -2720.49f, -1438.4f, 388.5353f },
    { -2821.75f, -1458.0f, 1114.677f },
    { -2034.99f, -1462.77f, 1216.295f },
};
static const ModelPath sPath_obj_shark = { (Vec3f *)sPathPoints_obj_shark, 4, 0.008333334f };
static const ModelPath sPath_obj_shark_2 = { (Vec3f *)sPathPoints_obj_shark_2, 4, 0.008333334f };
static const ModelPath sPath_obj_shark_3 = { (Vec3f *)sPathPoints_obj_shark_3, 4, 0.008333334f };
static const ModelPath sPath_obj_shark_2_2 = { (Vec3f *)sPathPoints_obj_shark_2_2, 4, 0.008333334f };
static const ModelPath sPath_obj_shark_2_3 = { (Vec3f *)sPathPoints_obj_shark_2_3, 4, 0.008333334f };
static const ModelPath sPath_obj_shark_2_4 = { (Vec3f *)sPathPoints_obj_shark_2_4, 4, 0.008333334f };
static const ModelPath sPath_Unused_803759A8 = { (Vec3f *)sPathPoints_Unused_803759A8, 4, 0.008333334f };
static const ModelPath sPath_Unused_803759A8_2 = { (Vec3f *)sPathPoints_Unused_803759A8_2, 4, 0.008333334f };
static const ModelPath sPath_Unused_803759A8_3 = { (Vec3f *)sPathPoints_Unused_803759A8_3, 4, 0.008333334f };
static const ModelPath sPath_Unused_80375A18 = { (Vec3f *)sPathPoints_Unused_80375A18, 4, 0.008333334f };
static const ModelPath sPath_Unused_80375A18_2 = { (Vec3f *)sPathPoints_Unused_80375A18_2, 4, 0.008333334f };
static const ModelPath sPath_Unused_80375A18_3 = { (Vec3f *)sPathPoints_Unused_80375A18_3, 4, 0.008333334f };
static const ModelPath sPath_obj_shark_3_2 = { (Vec3f *)sPathPoints_obj_shark_3_2, 4, 0.008333334f };
static const ModelPath sPath_obj_shark_3_3 = { (Vec3f *)sPathPoints_obj_shark_3_3, 4, 0.008333334f };
static const ModelPath sPath_obj_shark_3_4 = { (Vec3f *)sPathPoints_obj_shark_3_4, 4, 0.008333334f };
static const char sobj_shark_joint[] = "obj_shark_joint";
static const ModelDef sDefs_obj_shark[4] = {
    { sobj_shark_joint, 3, 260.0f, 60.0f, 0x1, (void *)&sPath_obj_shark, 0x3FE },
    { sobj_shark_joint, 3, 260.0f, 60.0f, 0x1, (void *)&sPath_obj_shark_2, 0x3FE },
    { sobj_shark_joint, 3, 260.0f, 60.0f, 0x1, (void *)&sPath_obj_shark_3, 0x3FE },
    { 0, -1 },
};
static const ModelDef sDefs_obj_shark_2[4] = {
    { sobj_shark_joint, 3, 260.0f, 60.0f, 0x1, (void *)&sPath_obj_shark_2_2, 0x3FE },
    { sobj_shark_joint, 3, 260.0f, 60.0f, 0x1, (void *)&sPath_obj_shark_2_3, 0x3FE },
    { sobj_shark_joint, 3, 260.0f, 60.0f, 0x1, (void *)&sPath_obj_shark_2_4, 0x3FE },
    { 0, -1 },
};
static const ModelDef sUnusedDefs_803759A8[4] = {
    { sobj_shark_joint, 3, 260.0f, 60.0f, 0x1, (void *)&sPath_Unused_803759A8, 0xE },
    { sobj_shark_joint, 3, 260.0f, 60.0f, 0x1, (void *)&sPath_Unused_803759A8_2, 0xE },
    { sobj_shark_joint, 3, 260.0f, 60.0f, 0x1, (void *)&sPath_Unused_803759A8_3, 0xE },
    { 0, -1 },
};
static const ModelDef sUnusedDefs_80375A18[4] = {
    { sobj_shark_joint, 3, 260.0f, 60.0f, 0x1, (void *)&sPath_Unused_80375A18, 0x3FE },
    { sobj_shark_joint, 3, 260.0f, 60.0f, 0x1, (void *)&sPath_Unused_80375A18_2, 0x3FE },
    { sobj_shark_joint, 3, 260.0f, 60.0f, 0x1, (void *)&sPath_Unused_80375A18_3, 0x3FE },
    { 0, -1 },
};
static const ModelDef sDefs_obj_shark_3[4] = {
    { sobj_shark_joint, 3, 260.0f, 60.0f, 0x1, (void *)&sPath_obj_shark_3_2, 0x3FE },
    { sobj_shark_joint, 3, 260.0f, 60.0f, 0x1, (void *)&sPath_obj_shark_3_3, 0x3FE },
    { sobj_shark_joint, 3, 260.0f, 60.0f, 0x1, (void *)&sPath_obj_shark_3_4, 0x3FE },
    { 0, -1 },
};
static const Vec3f sPathPoints_obj_gyogun[4] = {
    { -4913.69f, 234.9393f, -762.985f },
    { -4626.14f, 339.1031f, -752.317f },
    { -4652.5f, 356.4944f, -396.221f },
    { -4934.59f, 250.6968f, -424.987f },
};
static const Vec3f sPathPoints_obj_gyogun_2[4] = {
    { -4755.42f, 165.4251f, 5717.582f },
    { -4768.58f, 170.0044f, 5157.211f },
    { -4395.54f, 158.7741f, 5147.209f },
    { -4388.95f, 173.4487f, 5717.13f },
};
static const Vec3f sPathPoints_obj_gyogun_3[4] = {
    { -5524.11f, 176.2227f, 5095.933f },
    { -5520.28f, 235.4036f, 5488.893f },
    { -5939.58f, 337.3842f, 5494.14f },
    { -5923.17f, 273.8996f, 5094.995f },
};
static const Vec3f sPathPoints_obj_gyogun_2_2[4] = {
    { -2874.0f, 365.2595f, -538.047f },
    { -2654.06f, 319.5751f, -186.432f },
    { -3579.49f, 387.9289f, 309.4052f },
    { -3779.2f, 452.8672f, -48.3939f },
};
static const Vec3f sPathPoints_obj_gyogun_2_3[4] = {
    { -4887.85f, -206.102f, -279.955f },
    { -4476.43f, -280.122f, 373.3613f },
    { -4751.13f, -346.047f, 530.1506f },
    { -5142.32f, -276.332f, -129.351f },
};
static const Vec3f sPathPoints_obj_gyogun_2_4[4] = {
    { -6564.31f, -2461.12f, 4612.832f },
    { -6033.03f, -2421.53f, 5432.897f },
    { -6307.73f, -2341.39f, 5589.687f },
    { -6818.78f, -2385.28f, 4763.437f },
};
static const Vec3f sPathPoints_obj_gyogun_3_2[4] = {
    { -5899.54f, -1423.45f, -170.497f },
    { -5533.02f, -1469.14f, 404.4631f },
    { -6263.03f, -1503.45f, 928.2195f },
    { -6714.01f, -1438.51f, -368.0132f },
};
static const Vec3f sPathPoints_obj_gyogun_3_3[4] = {
    { -3337.73f, -515.76f, 1400.46f },
    { -3075.06f, -573.927f, 1947.791f },
    { -3907.01f, -659.006f, 2289.403f },
    { -4129.86f, -591.351f, 1702.411f },
};
static const Vec3f sPathPoints_obj_gyogun_3_4[4] = {
    { -3580.35f, -2847.55f, -4422.53f },
    { -2808.96f, -2809.97f, -4399.65f },
    { -2713.88f, -2727.83f, -4207.46f },
    { -3594.7f, -2771.72f, -4217.31f },
};
static const ModelPath sPath_obj_gyogun = { (Vec3f *)sPathPoints_obj_gyogun, 4, 0.008333334f };
static const ModelPath sPath_obj_gyogun_2 = { (Vec3f *)sPathPoints_obj_gyogun_2, 4, 0.008333334f };
static const ModelPath sPath_obj_gyogun_3 = { (Vec3f *)sPathPoints_obj_gyogun_3, 4, 0.008333334f };
static const ModelPath sPath_obj_gyogun_2_2 = { (Vec3f *)sPathPoints_obj_gyogun_2_2, 4, 0.008333334f };
static const ModelPath sPath_obj_gyogun_2_3 = { (Vec3f *)sPathPoints_obj_gyogun_2_3, 4, 0.008333334f };
static const ModelPath sPath_obj_gyogun_2_4 = { (Vec3f *)sPathPoints_obj_gyogun_2_4, 4, 0.008333334f };
static const ModelPath sPath_obj_gyogun_3_2 = { (Vec3f *)sPathPoints_obj_gyogun_3_2, 4, 0.008333334f };
static const ModelPath sPath_obj_gyogun_3_3 = { (Vec3f *)sPathPoints_obj_gyogun_3_3, 4, 0.008333334f };
static const ModelPath sPath_obj_gyogun_3_4 = { (Vec3f *)sPathPoints_obj_gyogun_3_4, 4, 0.008333334f };
static const ModelDef sDefs_obj_gyogun[4] = {
    { 0, 3, 150.0f, 60.0f, 0x15, (void *)&sPath_obj_gyogun, 0xE },
    { 0, 3, 150.0f, 60.0f, 0x15, (void *)&sPath_obj_gyogun_2, 0xE },
    { 0, 3, 150.0f, 60.0f, 0x15, (void *)&sPath_obj_gyogun_3, 0xE },
    { 0, -1 },
};
static const ModelDef sDefs_obj_gyogun_2[4] = {
    { 0, 3, 150.0f, 60.0f, 0x15, (void *)&sPath_obj_gyogun_2_2, 0x3FE },
    { 0, 3, 150.0f, 60.0f, 0x15, (void *)&sPath_obj_gyogun_2_3, 0x3FE },
    { 0, 3, 150.0f, 60.0f, 0x15, (void *)&sPath_obj_gyogun_2_4, 0x3FE },
    { 0, -1 },
};
static const ModelDef sDefs_obj_gyogun_3[4] = {
    { 0, 3, 150.0f, 60.0f, 0x15, (void *)&sPath_obj_gyogun_3_2, 0x3FE },
    { 0, 3, 150.0f, 60.0f, 0x15, (void *)&sPath_obj_gyogun_3_3, 0x3FE },
    { 0, 3, 150.0f, 60.0f, 0x15, (void *)&sPath_obj_gyogun_3_4, 0x3FE },
    { 0, -1 },
};
static const char sRBA_s_warp_dat[] = "RBA_s_warp.dat";
static const char sRBA_anim_as_dat[] = "RBA_anim_as.dat";
static const ModelEntry sCup6Course0Short[3] = {
    { sRBA_s_warp_dat, (ModelDef *)sDefs_RBA_s_warp },
    { sRBA_anim_as_dat, (ModelDef *)sDefs_RBA_anim_as },
    { 0, 0 }
};
static const char sRBA_sr_warp_dat[] = "RBA_sr_warp.dat";
static const ModelEntry sCup6Course0ShortReverse[3] = {
    { sRBA_sr_warp_dat, (ModelDef *)sDefs_RBA_sr_warp },
    { sRBA_anim_as_dat, (ModelDef *)sDefs_RBA_anim_as },
    { 0, 0 }
};
static const char sRBA_l_warp_dat[] = "RBA_l_warp.dat";
static const char sRBA_anim_al_dat[] = "RBA_anim_al.dat";
static const ModelEntry sCup6Course0Long[3] = {
    { sRBA_l_warp_dat, (ModelDef *)sDefs_RBA_l_warp },
    { sRBA_anim_al_dat, (ModelDef *)sDefs_RBA_anim_al },
    { 0, 0 }
};
static const char sRBA_lr_warp_dat[] = "RBA_lr_warp.dat";
static const char sRBA_anim_al_r_dat[] = "RBA_anim_al_r.dat";
static const ModelEntry sCup6Course0LongReverse[3] = {
    { sRBA_lr_warp_dat, (ModelDef *)sDefs_RBA_lr_warp },
    { sRBA_anim_al_r_dat, (ModelDef *)sDefs_RBA_anim_al_r },
    { 0, 0 }
};
static const char sRBA_anim_aurora_dat[] = "RBA_anim_aurora.dat";
static const ModelEntry sCup6Course1Short[3] = {
    { sRBA_s_warp_dat, (ModelDef *)sDefs_RBA_s_warp },
    { sRBA_anim_aurora_dat, (ModelDef *)sDefs_RBA_anim_aurora },
    { 0, 0 }
};
static const ModelEntry sCup6Course1ShortReverse[3] = {
    { sRBA_sr_warp_dat, (ModelDef *)sDefs_RBA_sr_warp },
    { sRBA_anim_aurora_dat, (ModelDef *)sDefs_RBA_anim_aurora },
    { 0, 0 }
};
static const char sRBA_anim_auroralong_dat[] = "RBA_anim_auroralong.dat";
static const ModelEntry sCup6Course1Long[3] = {
    { sRBA_l_warp_dat, (ModelDef *)sDefs_RBA_l_warp },
    { sRBA_anim_auroralong_dat, (ModelDef *)sDefs_RBA_anim_auroralong },
    { 0, 0 }
};
static const char sRBA_anim_auroralong_r_dat[] = "RBA_anim_auroralong_r.dat";
static const ModelEntry sCup6Course1LongReverse[3] = {
    { sRBA_lr_warp_dat, (ModelDef *)sDefs_RBA_lr_warp },
    { sRBA_anim_auroralong_r_dat, (ModelDef *)sDefs_RBA_anim_auroralong_r },
    { 0, 0 }
};
static const char sobj_dolfin_dat[] = "obj_dolfin.dat";
static const char sobj_gyogun_dat[] = "obj_gyogun.dat";
static const ModelEntry sCup6Course2Short[4] = {
    { sRBA_s_warp_dat, (ModelDef *)sDefs_RBA_s_warp },
    { sobj_dolfin_dat, (ModelDef *)sDefs_obj_dolfin },
    { sobj_gyogun_dat, (ModelDef *)sDefs_obj_gyogun },
    { 0, 0 }
};
static const ModelEntry sCup6Course2ShortReverse[4] = {
    { sRBA_sr_warp_dat, (ModelDef *)sDefs_RBA_sr_warp },
    { sobj_dolfin_dat, (ModelDef *)sDefs_obj_dolfin },
    { sobj_gyogun_dat, (ModelDef *)sDefs_obj_gyogun },
    { 0, 0 }
};
static const char sobj_geso_dat[] = "obj_geso.dat";
static const char sobj_shark_dat[] = "obj_shark.dat";
static const ModelEntry sCup6Course2Long[5] = {
    { sRBA_l_warp_dat, (ModelDef *)sDefs_RBA_l_warp },
    { sobj_geso_dat, (ModelDef *)sDefs_obj_geso },
    { sobj_shark_dat, (ModelDef *)sDefs_obj_shark },
    { sobj_gyogun_dat, (ModelDef *)sDefs_obj_gyogun_2 },
    { 0, 0 }
};
static const ModelEntry sCup6Course2LongReverse[5] = {
    { sRBA_lr_warp_dat, (ModelDef *)sDefs_RBA_lr_warp },
    { sobj_geso_dat, (ModelDef *)sDefs_obj_geso_2 },
    { sobj_shark_dat, (ModelDef *)sDefs_obj_shark_2 },
    { sobj_gyogun_dat, (ModelDef *)sDefs_obj_gyogun_3 },
    { 0, 0 }
};
static const char sobj_utubo_dat[] = "obj_utubo.dat";
static const ModelEntry sCup6Course3Short[4] = {
    { sRBA_s_warp_dat, (ModelDef *)sDefs_RBA_s_warp },
    { sobj_geso_dat, (ModelDef *)sDefs_obj_geso_3 },
    { sobj_utubo_dat, (ModelDef *)sDefs_obj_utubo },
    { 0, 0 }
};
static const ModelEntry sCup6Course3ShortReverse[4] = {
    { sRBA_sr_warp_dat, (ModelDef *)sDefs_RBA_sr_warp },
    { sobj_geso_dat, (ModelDef *)sDefs_obj_geso_3 },
    { sobj_utubo_dat, (ModelDef *)sDefs_obj_utubo },
    { 0, 0 }
};
static const ModelEntry sCup6Course3Long[2] = {
    { sRBA_l_warp_dat, (ModelDef *)sDefs_RBA_l_warp },
    { 0, 0 }
};
static const ModelEntry sCup6Course3LongReverse[5] = {
    { sRBA_lr_warp_dat, (ModelDef *)sDefs_RBA_lr_warp },
    { sobj_geso_dat, (ModelDef *)sDefs_obj_geso_4 },
    { sobj_utubo_dat, (ModelDef *)sDefs_obj_utubo_2 },
    { sobj_shark_dat, (ModelDef *)sDefs_obj_shark_3 },
    { 0, 0 }
};

extern "C" {
}

clModelMgr::clModelMgr(void *arg) {
    const ModelEntry *e;
    float scale;
    zones = 0;
    groups = 0;
    if (arg == 0) {
        return;
    }
    e = 0;
    scale = -50.0f;
    switch (g_cupId) {
    case 1:
        switch (g_courseVariantIdx) {
        case 0:
            if (g_longRoundFlag == 0) {
                e = sCup1Course0Short;
            } else {
                e = sCup1Course0Long;
            }
            break;
        case 1:
            if (g_longRoundFlag == 0) {
                e = sCup1Course1Short;
            } else {
                e = sCup1Course1Long;
            }
            break;
        case 2:
            if (g_longRoundFlag == 0) {
                e = sCup1Course2Short;
            } else {
                e = sCup1Course2Long;
            }
            break;
        }
        break;
    case 2:
        if (g_longRoundFlag == 0) {
            e = sCup2Short;
        } else {
            e = sCup2Long;
        }
        break;
    case 3:
        switch (g_courseVariantIdx) {
        case 0:
            if (g_longRoundFlag == 0) {
                e = sCup3Course0Short;
            } else {
                e = sCup3Course0Long;
            }
            break;
        case 1:
            if (g_longRoundFlag == 0) {
                e = sCup3Course1Short;
            } else {
                e = sCup3Course1Long;
            }
            break;
        case 2:
            if (g_longRoundFlag == 0) {
                e = sCup3Course2Short;
            } else {
                e = sCup3Course2Long;
            }
            break;
        }
        break;
    case 4:
        if (g_gameMode != 0) {
            if (g_longRoundFlag == 0) {
                e = sCup4ModeShort;
            } else if (g_reverseRoundFlag == 0) {
                e = sCup4ModeLong;
            } else {
                e = sCup4ModeLongReverse;
            }
        } else {
            switch (g_courseVariantIdx) {
            case 0:
                if (g_longRoundFlag == 0) {
                    e = sCup4Course0Short;
                } else if (g_reverseRoundFlag == 0) {
                    e = sCup4Course0Long;
                } else {
                    e = sCup4Course0LongReverse;
                }
                break;
            case 1:
                if (g_longRoundFlag == 0) {
                    e = sCup4Course1Short;
                } else if (g_reverseRoundFlag == 0) {
                    e = sCup4Course1Long;
                } else {
                    e = sCup4Course1LongReverse;
                }
                break;
            case 2:
                if (g_longRoundFlag == 0) {
                    e = sCup4Course2Short;
                } else if (g_reverseRoundFlag == 0) {
                    e = sCup4Course2Long;
                } else {
                    e = sCup4Course2LongReverse;
                }
                break;
            case 3:
                if (g_longRoundFlag == 0) {
                    e = sCup4Course3Short;
                } else if (g_reverseRoundFlag == 0) {
                    e = sCup4Course3Long;
                } else {
                    e = sCup4Course3LongReverse;
                }
                break;
            }
        }
        break;
    case 5:
        if (g_longRoundFlag == 0) {
            if (g_reverseRoundFlag == 0) {
                e = sCup5Short;
            } else {
                e = sCup5ShortReverse;
            }
        } else {
            if (g_reverseRoundFlag == 0) {
                e = sCup5Long;
            } else {
                e = sCup5LongReverse;
            }
        }
        break;
    case 6:
        switch (g_courseVariantIdx) {
        case 0:
            if (g_longRoundFlag == 0) {
                if (g_reverseRoundFlag == 0) {
                    e = sCup6Course0Short;
                } else {
                    e = sCup6Course0ShortReverse;
                }
            } else {
                if (g_reverseRoundFlag == 0) {
                    e = sCup6Course0Long;
                } else {
                    e = sCup6Course0LongReverse;
                }
            }
            break;
        case 1:
            if (g_longRoundFlag == 0) {
                if (g_reverseRoundFlag == 0) {
                    e = sCup6Course1Short;
                } else {
                    e = sCup6Course1ShortReverse;
                }
            } else {
                if (g_reverseRoundFlag == 0) {
                    e = sCup6Course1Long;
                } else {
                    e = sCup6Course1LongReverse;
                }
            }
            break;
        case 2:
            if (g_longRoundFlag == 0) {
                if (g_reverseRoundFlag == 0) {
                    e = sCup6Course2Short;
                } else {
                    e = sCup6Course2ShortReverse;
                }
            } else {
                if (g_reverseRoundFlag == 0) {
                    e = sCup6Course2Long;
                } else {
                    e = sCup6Course2LongReverse;
                }
            }
            break;
        case 3:
            if (g_longRoundFlag == 0) {
                if (g_reverseRoundFlag == 0) {
                    e = sCup6Course3Short;
                } else {
                    e = sCup6Course3ShortReverse;
                }
            } else {
                if (g_reverseRoundFlag == 0) {
                    e = sCup6Course3Long;
                } else {
                    e = sCup6Course3LongReverse;
                }
            }
            break;
        }
        scale = -20.0f;
        break;
    case 14:
        e = sCup6Course2Short;
        break;
    }
    if (e == 0) {
        return;
    }
    const ModelEntry *p = e;
    while (1) {
        if (p->desc == 0 && p->defs == 0) {
            break;
        }
        clModelGroup *g = new clModelGroup(p);
        if (groups != 0) {
            groups->Append(g);
        } else {
            groups = g;
        }
        p++;
    }
    g_modelCullScale = scale;
}

void clModelGroup::Append(clModelGroup *node) {
    if (next) {
        next->Append(node);
    } else {
        next = node;
    }
}

#pragma push
#pragma use_lmw_stmw on

extern "C" void clModel_ListAppend(clModel *, clModel *);

clModelGroup::clModelGroup(const ModelEntry *entry) {
    next = 0;
    models = 0;
    obj = 0;
    obj = new clNormal3D(entry->desc, 0);
    clNormal3D_SetScale(obj, 0.0f, 0, 1.0f, 0.0f, 0.0f);
    for (int i = 0; ; i++) {
        ModelDef *d = &entry->defs[i];
        if (d->type == -1) break;
        clModel *m;
        switch (d->type) {
        case 1: m = new clModelP(obj, d); break;
        case 2: m = new clModelPR(obj, d); break;
        case 3: m = new clModelM(obj, d); break;
        default: m = new clModel(obj, d); break;
        }
        if (models) clModel_ListAppend(models, m);
        else models = m;
    }
}
#pragma pop

extern "C" void clModel_ListAppend(clModel *list, clModel *n) {
    if (list->next != 0) {
        clModel_ListAppend(list->next, n);
    } else {
        list->next = n;
    }
}

clModelM::clModelM(clNormal3D *obj, ModelDef *d) : clModel(obj, d) {
    path = (ModelPath *)d->param;
    index = 0;
    t = 0.0f;
    LoadSegment();
    pos = p0;
    prevPos = pos;
    heading = 0.0f;
}
