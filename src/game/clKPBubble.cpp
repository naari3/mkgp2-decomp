/* clKPBubble (0x8016CC04..0x8016D79C): the fireballs of the Bowser castle
 * course. Each child of the course's KP_castle_KP_fb_null_joint gives one
 * fireball its three points; it leaps out of the lava and back (a lava
 * splash at both ends), drawn as red_sphere.dat inside an animated
 * bubble_fire.dat, with a trail of bubble_fire_drop.dat billboards. Deferred compilation emits the definitions in reverse source
 * order. */
#include "game/miyazakishare/DListUtil.h"
#include "game/types/size_t.h"
#include "game/types/HSD_JObj.h"
#include "game/types/HSD_DObj.h"
#include "game/types/clNormal3D.h"
#include "game/types/clKPBubble.h"
#include "game/types/clLavaSplash.h"
extern "C" {
#include "game/Debug.h"
#include "game/types/operator_new.h"
#include "game/clNormal3D.h"
#include "sysdolphin/baselib/jobj.h"
/* baselib/dobj.h would redefine types/HSD_DObj.h: the DObj flag calls and
 * the SDK vector and matrix calls below take this file's own types. */
void HSD_DObjSetFlags(HSD_DObj *,int);
void __assert(char *,int,char *);
}
#include "game/types/operator_new.h"

#include "game/types/MtxTypes.h"
#include "game/types/GXChannel.h"
extern "C" {
/* on Vec and the local Mtx typedef; see above */
#include "game/types/mtx_fns.h"
double atan2(double, double);

/* as above */
void HSD_DObjClearFlags(HSD_DObj *, int);

#include "game/Cull_SphereInFrustum.h"

}

/* Loads the three models (the bubble's display objects start hidden) and
 * gives each child of root a fireball whose points are the translations of
 * its children; the fireballs start 0, 60 or 120 frames late in turn. The
 * limits are off by one (k > 3 lets a fourth child write over pos),
 * harmless while each fireball joint has three children. */
clKPBubble::clKPBubble(HSD_JObj *root) {
    HSD_JObj *j;
    int i;
    HSD_JObj *p;
    int k;
    HSD_DObj *d;
    DebugPrintf(" CreateMapEffect : clKPBubble\n");
    splash = 0;
    sphere = 0;
    fireBubble = 0;
    drop = 0;
    nodes = 0;
    selected = 0;
    slots = 0;
    count = 0;
    sphere = new clNormal3D("red_sphere.dat", 0);
    fireBubble = new clNormal3D("bubble_fire.dat", 0);
    drop = new clNormal3D("bubble_fire_drop.dat", 0);
    if (!sphere || !fireBubble || !drop) {
        return;
    }
    sphere->SetJObjScaleXYZ(3.0f, 3.0f, 3.0f);
    fireBubble->SetJObjScaleXYZ(3.0f, 3.0f, 3.0f);
    HSD_JObjSetFlags(drop->GetRootJObj(), JOBJ_BILLBOARD);
    nodes = HSD_JObjGetDObj(fireBubble->GetRootJObj());
    for (d = nodes; d; d = d->next) {
        HSD_DObjSetFlags(d, 1);
    }
    for (HSD_JObj *j = (root == 0 ? 0 : root->child); j; j = j->next) {
        ++count;
    }
    if (count == 0) {
        return;
    }
    slots = new FireballSlot[count];
    if (!slots) {
        count = 0;
        return;
    }
    i = 0;
    j = (root == 0 ? 0 : root->child);
    for (; j; j = j->next, ++i) {
        if (i > count) {
            break;
        }
        p = j->child;
        k = 0;
        for (; p; p = p->next, ++k) {
            if (k > 3) {
                break;
            }
            if (!p) {
                __assert("jobj.h", 0x3f1, "jobj");
            }
            slots[i].points[k].x = p->translate.x;
            if (!p) {
                __assert("jobj.h", 0x3fd, "jobj");
            }
            slots[i].points[k].y = p->translate.y;
            if (!p) {
                __assert("jobj.h", 0x409, "jobj");
            }
            slots[i].points[k].z = p->translate.z;
        }
        slots[i].pos.x = 0.0f;
        slots[i].pos.y = 0.0f;
        slots[i].pos.z = 0.0f;
        slots[i].rx = 0.0f;
        slots[i].ry = 0.0f;
        slots[i].rz = 0.0f;
        slots[i].t = 0.0f;
        slots[i].delay = (i % 3) * 60;
        slots[i].cooldown = 0;
        slots[i].randIdx = 0;
        for (k = 0; k < 10; ++k) {
            slots[i].drops[k].pos.x = 0.0f;
            slots[i].drops[k].pos.y = 0.0f;
            slots[i].drops[k].pos.z = 0.0f;
            slots[i].drops[k].scale = 0.0f;
        }
    }
}

clKPBubble::~clKPBubble() {
    if (sphere) {
        delete sphere;
    }
    if (fireBubble) {
        delete fireBubble;
    }
    if (drop) {
        delete drop;
    }
    if (slots) {
        delete[] slots;
    }
    DebugPrintf(" DeleteMapEffect : clKPBubble\n");
}

/* Moves each fireball from points[1] to points[2] in 120 frames, rising
 * on a sine arc to the height of points[0] and pitching over as it goes,
 * with a lava splash at both ends; then it rests 60 frames (the start is
 * staggered by 0, 60 or 120 frames by index). While flying it drops a trail
 * billboard every third frame at a random offset of up to 10 units; the
 * drops shrink by 0.1 a frame. Last, the bubble animation steps to its
 * next frame of 15. */
void clKPBubble::Update() {
    FireballSlot *it;
    int i;
    int spawned;
    Vec d;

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
            PSVECSubtract(&it->points[2], &it->points[1], &d);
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
            if (it->drops[i].scale > 0.0f) {
                it->drops[i].scale = it->drops[i].scale - 0.1f;
                if (it->drops[i].scale < 0.0f) {
                    it->drops[i].scale = 0.0f;
                }
            } else if (it->delay == 0 && spawned < 1 && it->cooldown == 0) {
                it->drops[i].scale = 0.5f * g_randTable48[it->randIdx] + 1.0f;
                if (++it->randIdx >= 48) {
                    it->randIdx = 0;
                }
                it->drops[i].pos.x = 20.0f * g_randTable48[it->randIdx] + it->pos.x - 10.0f;
                if (++it->randIdx >= 48) {
                    it->randIdx = 0;
                }
                it->drops[i].pos.y = 20.0f * g_randTable48[it->randIdx] + it->pos.y - 10.0f;
                if (++it->randIdx >= 48) {
                    it->randIdx = 0;
                }
                it->drops[i].pos.z = 20.0f * g_randTable48[it->randIdx] + it->pos.z - 10.0f;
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
    FireballSlot *it;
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
            sphere->SetJObjPositionVec(&it->pos);
            sphere->SetJObjRotationX(it->rx);
            sphere->SetJObjRotationY(it->ry);
            sphere->SetJObjRotationZ(it->rz);
            sphere->RenderJObjTree(7);
        }
    }

    for (it = slots; it <= &slots[count - 1]; it++) {
        if (it->visible) {
            fireBubble->SetJObjPositionVec(&it->pos);
            fireBubble->SetJObjRotationX(it->rx);
            fireBubble->SetJObjRotationY(it->ry);
            fireBubble->SetJObjRotationZ(it->rz);
            fireBubble->RenderJObjTree(7);
        }
    }

    GXChannel ch(drop->GetRootJObj(), HSD_JObjGetDObj(drop->GetRootJObj()), 0x40000000, 1);

    for (it = slots; it <= &slots[count - 1]; it++) {
        for (i = 0; i < 10; i++) {
            if (it->drops[i].scale > 0.0f && Cull_SphereVisible(&it->drops[i].pos, 10.0f)) {
                Mtx m;
                PSMTXScale(m, it->drops[i].scale, it->drops[i].scale, it->drops[i].scale);
                m[0][3] = it->drops[i].pos.x;
                m[1][3] = it->drops[i].pos.y;
                m[2][3] = it->drops[i].pos.z;
                ch.PushTransform(m);
            }
        }
    }
}
