/* clNormal3D_Exec (0x80032AAC): per-frame update of a clNormal3D model.
 * Advances and loops the animation frame, then requests and runs the
 * joint/material/shape animation under the profiler timers. When the
 * rotations were converted to quaternions (see Object_DriveAnimAndSkin),
 * the saved rotations are restored first and converted again afterwards. */
#include "game/types/size_t.h"
#include "game/ObjectDrivePrivate.h"

static inline void RequestAnimationFrame(clNormal3D *self, HSD_JObj **&cursor, int &index, int &count) {
    cursor = self->table;
    float frame = self->frame;
    count = self->count;
    if (cursor) {
        for (index = 0; index < count; ++cursor, ++index)
            HSD_JObjReqAnimByFlags(*cursor, 0x7FF, frame);
    }
}

static inline void RequestCurrentFrame(clNormal3D *self, HSD_JObj **&cursor) {
    int index;
    int count;
    RequestAnimationFrame(self, cursor, index, count);
}

static inline void RequestRestoredFrame(clNormal3D *self, HSD_JObj **&cursor) {
    int count;
    int index;
    RequestAnimationFrame(self, cursor, index, count);
}
static inline void ConvertRotationLoop(clNormal3D *self, size_t &offset) {
    int index = 0;
    offset = index;
    for (; index < self->count; offset += sizeof(*self->table), ++index) {
        HSD_JObj *joint = *reinterpret_cast<HSD_JObj *const *>(
            reinterpret_cast<const unsigned char *>(self->table) + offset);
        if (joint) {
            Vec3 angles;
            Quat rotation;
            GetRotation(joint, &rotation);
            angles.x = rotation.x;
            angles.y = rotation.y;
            angles.z = rotation.z;
            EulerToQuat(&angles, &rotation);
            SetRotation(joint, &rotation);
            HSD_JObjSetFlags(joint, 0x20000);
        }
    }
}

static inline void ConvertRotations(clNormal3D *self, size_t &offset) {
    ConvertRotationLoop(self, offset);
    self->flag_01 = 1;
}

static inline int HasDObjExec(HSD_JObj *joint) {
    if (joint->flags & 0x4020) return 0;
    return 1;
}

/* fakematch: separate passes keep the original lifetime of each cursor. MWCC
 * scalarizes these fields in first-use order, including the offset used to
 * revisit the joint table after running animation callbacks. */
struct JointAnimationPass {
    HSD_JObj **table;
    int count;
    HSD_JObj **requestCursor;
    HSD_JObj **cursor;
    HSD_JObj *joint;
    int index;
    size_t rotationOffset;
};

static inline void RunAnimation(clNormal3D *self, JointAnimationPass &pass) {
    pass.table = self->table;
    pass.count = self->count;
    if (pass.table) {
        HSD_AObjInitEndCallBack();
        if (pass.table) {
            pass.cursor = pass.table;
            for (pass.index = 0; pass.index < pass.count; ++pass.cursor, ++pass.index) {
                pass.joint = *pass.cursor;
                if (pass.joint) {
                    HSD_AObjInterpretAnim(pass.joint->aobj, pass.joint, pass.joint->class_info->animate);
                    if (HasDObjExec(pass.joint)) HSD_DObjAnimAll(pass.joint->dobj);
                }
            }
            HSD_JObjCheckDepend(*pass.table);
        }
        HSD_AObjInvokeCallBacks();
    }
}
static inline void ClearFlagsAndRestoreRotations(clNormal3D *self, int &index,
        HSD_JObj *&joint, size_t &rotationOffset) {
    size_t clearOffset;
    Quat *rotation;
    index = 0;
    clearOffset = index;
    for (; index < self->count; clearOffset += sizeof(*self->table), ++index) {
        HSD_JObj *current = *reinterpret_cast<HSD_JObj *const *>(
            reinterpret_cast<const unsigned char *>(self->table) + clearOffset);
        if (current) HSD_JObjClearFlags(current, 0x20000);
    }

    index = 0;
    self->flag_01 = index;
    rotationOffset = index;
    rotation = self->savedRotation;
    for (; index < self->count; ++rotation, rotationOffset += sizeof(*self->table), ++index) {
        joint = *reinterpret_cast<HSD_JObj *const *>(
            reinterpret_cast<const unsigned char *>(self->table) + rotationOffset);
        SetRotation(joint, rotation);
    }
}

static inline void RestoreJointTable(clNormal3D *self, int &index, HSD_JObj *&joint) {
    size_t offset;
    ClearFlagsAndRestoreRotations(self, index, joint, offset);
}

static inline void RestoreAnimationState(clNormal3D *self) {
    int index;
    HSD_JObj *joint;
    RestoreJointTable(self, index, joint);
}

/* The clear and restore loops reuse the same index. */
#pragma opt_lifetimes off
extern "C" int clNormal3D_Exec(clNormal3D *self)
{
    if (!self->root) return 0;
    if (self->frame < lbl_806D2340) return 0;
    if (self->changed) {
        self->changed=0;
    } else {
        self->frame=self->frame+self->x;
        if (lbl_806D2340 < self->z && self->z < self->frame) self->frame=self->y;
    }
    AnimRow *row=self->row;
    if (!First(row->joint) && !First(row->material) && !First(row->shape)) return 1;
    if (!self->flag_01) {
        JointAnimationPass pass;
        pass.cursor = 0;
        pass.joint = 0;
        pass.index = 0;
        { ScopedTimer timer(11); RequestCurrentFrame(self, pass.requestCursor); }
        { ScopedTimer timer(7); RunAnimation(self, pass); }
    } else if (self->savedRotation) {
        JointAnimationPass pass;
        pass.joint = 0;
        pass.index = 0;
        pass.count = 0;
        RestoreAnimationState(self);
        { ScopedTimer timer(8); Attach(self, self->row); }
        { ScopedTimer timer(11); RequestRestoredFrame(self, pass.requestCursor); }
        { ScopedTimer timer(7); RunAnimation(self, pass); }
        ConvertRotations(self, pass.rotationOffset);
    }
    return 1;
}
