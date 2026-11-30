#include "game/ObjectDrivePrivate.h"
#include "game/types/size_t.h"

static inline void SaveRotations(Normal3D *self, JObj *&joint, int &index) {
    Quat *rotation = self->savedRotation;
    if (rotation) {
        size_t offset;
        index = 0;
        offset = index;
        for (; index < self->count; offset += sizeof(*self->table), ++index) {
            joint = *reinterpret_cast<JObj *const *>(
                reinterpret_cast<const unsigned char *>(self->table) + offset);
            GetRotation(joint, &rotation[index]);
        }
    }
}
static inline void RestoreRotations(Normal3D *self) {
    int i=0;
    JObj *joint;
    self->pad00[1]=i;
    Quat *rotation=self->savedRotation;
    for (;i<self->count;rotation++,i++) {
        joint=self->table[i];
        SetRotation(joint,rotation);
    }
}
static inline void ClearRotationFlags(Normal3D *self, int &index) {
    size_t offset;
    index = 0;
    offset = index;
    for (; index < self->count; offset += sizeof(*self->table), ++index) {
        JObj *joint = *reinterpret_cast<JObj *const *>(
                reinterpret_cast<const unsigned char *>(self->table) + offset);
        if (joint) HSD_JObjClearFlags(joint, 0x20000);
    }
}

static inline void PrepareRotations(Normal3D *self) {
    if (!self->savedRotation) {
        JObj *joint;
        int index;
        self->jointCount=clNormal3D_CountJObjs(self,self->root,0);
        self->savedRotation=(Quat *)FUN_8003b120(self->jointCount * sizeof(Quat));
        SaveRotations(self, joint, index);
    } else {
        int clearIndex;
        ClearRotationFlags(self, clearIndex);
        RestoreRotations(self);
    }
}
static inline void ConvertRotations(Normal3D *self) {
    int i;
    for (i=0;i<self->count;i++) {
        JObj *j=self->table[i];
        if (j) {
            Vec3 v;
            Quat q;
            GetRotation(j,&q);
            v.x=q.x; v.y=q.y; v.z=q.z;
            EulerToQuat(&v,&q);
            SetRotation(j,&q);
            HSD_JObjSetFlags(j,0x20000);
        }
    }
}
static inline int HasDObjDrive(JObj *node) { if (node->flags & 0x4020) return 0; return 1; }
static inline void AnimateDrive(JObj **table, int count, int &index) {
    if (table != 0) {
        JObj **cursor = table;
        for (index = 0; index < count; ++cursor, ++index) {
            JObj *node = *cursor;
            if (node != 0) {
                HSD_AObjInterpretAnim(node->aobj, node, node->klass->animate);
                if (HasDObjDrive(node)) HSD_DObjAnimAll(node->dobj);
            }
        }
        HSD_JObjCheckDepend(*table);
    }
}
static inline void RequestDrive(JObj **&cursor, int count, float frame) {
    if (cursor != 0) {
        for (int i=0;i<count;++cursor,++i)
            HSD_JObjReqAnimByFlags(*cursor,0x7FF,frame);
    }
}
static inline void AnimateAllDrive(Normal3D *self) {
    int count;
    JObj **table;
    int index;
    table = self->table;
    count = self->count;
    if (table) {
        HSD_AObjInitEndCallBack();
        AnimateDrive(table, count, index);
        HSD_AObjInvokeCallBacks();
    }
}
extern "C" int Object_DriveAnimAndSkin(Normal3D *self, Normal3D *source, float frame, float speed)
{
    if (!self->root) return 0;
    PrepareRotations(self);
    self->changed=1;
    self->x=speed;
    if (!source) {
        if (frame>=lbl_806D2340) self->frame=frame;
        { ScopedTimer timer(8); Attach(self,self->row); }
        {
            ScopedTimer timer(11);
            JObj **cursor = self->table;
            RequestDrive(cursor, self->count, self->frame);
        }
    } else {
        if (frame>=lbl_806D2340) source->frame=frame;
        { ScopedTimer timer(8); Attach(self,source->row); }
        {
            ScopedTimer timer(11);
            JObj **cursor = self->table;
            RequestDrive(cursor, self->count, source->frame);
        }
    }
    {
        ScopedTimer timer(7);
        AnimateAllDrive(self);
    }
    ConvertRotations(self);
    self->pad00[1]=1;
    return 1;
}
