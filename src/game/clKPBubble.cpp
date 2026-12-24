/* clKPBubble: placed bubbles and their shadow particles.
 * Deferred compilation emits the definitions in reverse source order.
 */
#include "game/miyazakishare/DListUtil.h"
#include "game/types/size_t.h"
#include "game/types/HSD_JObj.h"
#include "game/types/HSD_DObj.h"
#include "game/types/clNormal3D.h"
#include "game/types/clKPBubble.h"
#include "game/types/clLavaSplash.h"
extern "C" {
void DebugPrintf(const char *, ...);
void *AllocArray(int);
void Object_SetJObjScaleXYZ(struct clNormal3D *,float,float,float);
HSD_JObj *Archive_GetRootJObj(struct clNormal3D *);
void HSD_JObjSetFlags(HSD_JObj *,unsigned int);
HSD_DObj *HSD_JObjGetDObj(HSD_JObj *);
void HSD_DObjSetFlags(HSD_DObj *,int);
void __assert(char *,int,char *);
}
void *operator new(size_t);
void operator delete(void *);

typedef float Mtx[3][4];
#include "game/types/GXChannel.h"
extern "C" {
extern const float g_randTable48[];
void Vec3_Subtract(Vec3f *, Vec3f *, Vec3f *);
void PSVECScale(Vec3f *, Vec3f *, float);
void PSVECAdd(Vec3f *, Vec3f *, Vec3f *);
double atan2(double, double);
void Object_DtorWithGXSync(void *, int);
void MemoryManager_Free(void *);
void MemoryManager_TimedFree(void *);
void DebugPrintf(const char *, ...);

void HSD_DObjClearFlags(HSD_DObj *, int);

unsigned char Cull_SphereVisible(Vec3f *, float);
void Object_SetJObjPositionVec(struct clNormal3D *, Vec3f *);
void Object_SetJObjRotationX(struct clNormal3D *, float);
void Object_SetJObjRotationY(struct clNormal3D *, float);
void Object_SetJObjRotationZ(struct clNormal3D *, float);
void Object_RenderJObjTree(struct clNormal3D *, int);

void PSMTXScale(Mtx, float, float, float);

}

clKPBubble::clKPBubble(HSD_JObj *root) {
    HSD_JObj *j;
    int i;
    HSD_JObj *p;
    int k;
    HSD_DObj *d;
    DebugPrintf(" CreateMapEffect : clKPBubble\n");
    splash = 0; modelA = 0; modelB = 0; archive = 0;
    nodes = 0; selected = 0; slots = 0; count = 0;
    modelA = new clNormal3D("red_sphere.dat", 0);
    modelB = new clNormal3D("bubble_fire.dat", 0);
    archive = new clNormal3D("bubble_fire_drop.dat", 0);
    if (!modelA || !modelB || !archive) return;
    Object_SetJObjScaleXYZ(modelA,3.0f,3.0f,3.0f);
    Object_SetJObjScaleXYZ(modelB,3.0f,3.0f,3.0f);
    HSD_JObjSetFlags(Archive_GetRootJObj(archive), JOBJ_BILLBOARD);
    nodes = HSD_JObjGetDObj(Archive_GetRootJObj(modelB));
    for (d = nodes; d; d = d->next) HSD_DObjSetFlags(d,1);
    for (HSD_JObj *j = (root == 0 ? 0 : root->child); j; j = j->next) ++count;
    if (count == 0) return;
    slots = (BoxSlot *)AllocArray(count * sizeof(BoxSlot));
    if (!slots) { count = 0; return; }
    i = 0;
    j = (root == 0 ? 0 : root->child);
    for (; j; j = j->next, ++i) {
        if (i > count) break;
        p = j->child;
        k = 0;
        for (; p; p = p->next, ++k) {
            if (k > 3) break;
            if (!p) __assert("jobj.h",0x3f1,"jobj");
            slots[i].points[k].x = p->translate.x;
            if (!p) __assert("jobj.h",0x3fd,"jobj");
            slots[i].points[k].y = p->translate.y;
            if (!p) __assert("jobj.h",0x409,"jobj");
            slots[i].points[k].z = p->translate.z;
        }
        slots[i].pos.x = 0.0f;
        slots[i].pos.y = 0.0f;
        slots[i].pos.z = 0.0f;
        slots[i].rx = 0.0f;
        slots[i].ry = 0.0f;
        slots[i].unknown = 0.0f;
        slots[i].t = 0.0f;
        slots[i].delay = (i % 3) * 60;
        slots[i].cooldown = 0;
        slots[i].randIdx = 0;
        for (k = 0; k < 10; ++k) {
            slots[i].shadows[k].pos.x = 0.0f;
            slots[i].shadows[k].pos.y = 0.0f;
            slots[i].shadows[k].pos.z = 0.0f;
            slots[i].shadows[k].scale = 0.0f;
        }
    }
}

clKPBubble::~clKPBubble() {
    if (modelA) delete modelA;
    if (modelB) delete modelB;
    if (archive) delete archive;
    if (slots) MemoryManager_Free(slots);
    DebugPrintf(" DeleteMapEffect : clKPBubble\n");
}

void clKPBubble::Update() {
    BoxSlot *it;
    int i;
    int spawned;
    Vec3f d;

    if (count == 0) {
        return;
    }

    for (it = slots; it <= &slots[count - 1]; it++) {
        if (it->delay > 0) {
            it->delay--;
            if (it->delay == 0) {
                it->t = 0.0f;
            }
        } else {
            if (0.0f == it->t && splash) {
                splash->Spawn(it->points[1].x, it->points[1].y, it->points[1].z, 5.0f);
            }
            if (it->t >= 1.0f) {
                if (splash) {
                    splash->Spawn(it->points[2].x, it->points[2].y, it->points[2].z, 5.0f);
                }
                it->delay = 60;
            }
            Vec3_Subtract(&it->points[2], &it->points[1], &d);
            PSVECScale(&d, &it->pos, it->t);
            PSVECAdd(&it->points[1], &it->pos, &it->pos);
            it->pos.y += (it->points[0].y - it->pos.y) * LookupSin(3.1415927f * it->t);
            it->ry = 1.5707964f - (float)atan2(d.z, d.x);
            it->rx = 3.1415927f * LookupSin(1.5707964f * it->t) + 1.5707964f;
            it->t += 0.008333334f;
        }

        if (it->cooldown > 0) {
            it->cooldown--;
        }

        spawned = 0;
        for (i = 0; i < 10; i++) {
            if (it->shadows[i].scale > 0.0f) {
                it->shadows[i].scale = it->shadows[i].scale - 0.1f;
                if (it->shadows[i].scale < 0.0f) {
                    it->shadows[i].scale = 0.0f;
                }
            } else if (it->delay == 0 && spawned < 1 && it->cooldown == 0) {
                it->shadows[i].scale = 0.5f * g_randTable48[it->randIdx] + 1.0f;
                if (++it->randIdx >= 48) {
                    it->randIdx = 0;
                }
                it->shadows[i].pos.x = 20.0f * g_randTable48[it->randIdx] + it->pos.x - 10.0f;
                if (++it->randIdx >= 48) {
                    it->randIdx = 0;
                }
                it->shadows[i].pos.y = 20.0f * g_randTable48[it->randIdx] + it->pos.y - 10.0f;
                if (++it->randIdx >= 48) {
                    it->randIdx = 0;
                }
                it->shadows[i].pos.z = 20.0f * g_randTable48[it->randIdx] + it->pos.z - 10.0f;
                if (++it->randIdx >= 48) {
                    it->randIdx = 0;
                }
                spawned++;
                it->cooldown = 3;
            }
        }
    }

    selected++;
    if (selected >= 15) {
        selected = 0;
    }
}

void clKPBubble::Draw() {
    int n;
    BoxSlot *it;
    HSD_DObj *node;
    int i;

    if (count == 0) {
        return;
    }

    for (node = nodes, n = 0; node != 0; node = node->next, n++) {
        if (n == selected) {
            HSD_DObjClearFlags(node, 1);
        } else {
            HSD_DObjSetFlags(node, 1);
        }
    }

    for (it = slots; it <= &slots[count - 1]; it++) {
        it->visible = 0;
        if (it->delay == 0) {
            it->visible = Cull_SphereVisible(&it->pos, 20.0f);
        }
    }

    for (it = slots; it <= &slots[count - 1]; it++) {
        if (it->visible) {
            Object_SetJObjPositionVec(modelA, &it->pos);
            Object_SetJObjRotationX(modelA, it->rx);
            Object_SetJObjRotationY(modelA, it->ry);
            Object_SetJObjRotationZ(modelA, it->unknown);
            Object_RenderJObjTree(modelA, 7);
        }
    }

    for (it = slots; it <= &slots[count - 1]; it++) {
        if (it->visible) {
            Object_SetJObjPositionVec(modelB, &it->pos);
            Object_SetJObjRotationX(modelB, it->rx);
            Object_SetJObjRotationY(modelB, it->ry);
            Object_SetJObjRotationZ(modelB, it->unknown);
            Object_RenderJObjTree(modelB, 7);
        }
    }

    GXChannel ch(Archive_GetRootJObj(archive), HSD_JObjGetDObj(Archive_GetRootJObj(archive)), 0x40000000, 1);

    for (it = slots; it <= &slots[count - 1]; it++) {
        for (i = 0; i < 10; i++) {
            if (it->shadows[i].scale > 0.0f && Cull_SphereVisible(&it->shadows[i].pos, 10.0f)) {
                Mtx m;
                PSMTXScale(m, it->shadows[i].scale, it->shadows[i].scale, it->shadows[i].scale);
                m[0][3] = it->shadows[i].pos.x;
                m[1][3] = it->shadows[i].pos.y;
                m[2][3] = it->shadows[i].pos.z;
                ch.PushTransform(m);
            }
        }
    }
}
