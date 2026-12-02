# clNormal3D_Exec: natural form, 54 lines off (2026-12-02)

The landed source matches through a `JointAnimationPass` struct whose fields
MWCC scalarizes in first-use order, plus offset variables passed by
reference between inlines (marked fakematch). The form below has ordinary
helpers with their own locals, keeps the function's existing
`#pragma opt_lifetimes off`, and differs only in register numbers in two
places (54 lines of `fdiff`, same length):

1. RestoreRotations' second loop: the target gives `rotation` r27 and the
   table offset r28 (`addi r27,16` before `addi r28,4`); this form gives the
   reverse. Tried: every declaration order, `joint`/`rotation` as block
   locals or declared at first use, a `{}` block, `++rotation` in the body,
   in the for header in either order, `rotation++` in the call,
   `&rotation[i]`, `rotation + i`, `&self->savedRotation[i]`, a while loop,
   the whole restore written in clNormal3D_Exec's branch: 53 to 182.
2. The second branch's RequestAnimation/RunAnimation: `count` takes r28
   (target r30), RunAnimation's table/count swap r29/r30.

Without the pragma the best is 106. What mattered so far: RunAnimation's
declarations as `joint, count, table, i` (95 against 170 for the worst
order), the clear loop's joint as a block local (`current`, 88), and
ConvertRotations' `i` declared last (54).

```cpp
static inline int HasDObjExec(JObj *joint) {
    if (joint->flags & 0x4020) return 0;
    return 1;
}

static inline void RequestAnimation(Normal3D *self) {
    int i;
    JObj **table;
    float frame;
    int count;
    table = self->table;
    frame = self->frame;
    count = self->count;
    if (table) {
        for (i = 0; i < count; ++i) {
            HSD_JObjReqAnimByFlags(table[i], 0x7FF, frame);
        }
    }
}

static inline void RunAnimation(Normal3D *self) {
    JObj *joint;
    int count;
    JObj **table;
    int i;
    table = self->table;
    count = self->count;
    if (table) {
        HSD_AObjInitEndCallBack();
        if (table) {
            for (i = 0; i < count; ++i) {
                joint = table[i];
                if (joint) {
                    HSD_AObjInterpretAnim(joint->aobj, joint, joint->klass->animate);
                    if (HasDObjExec(joint)) HSD_DObjAnimAll(joint->dobj);
                }
            }
            HSD_JObjCheckDepend(*table);
        }
        HSD_AObjInvokeCallBacks();
    }
}

static inline void RestoreRotations(Normal3D *self) {
    int i;
    JObj *joint;
    Quat *rotation;
    for (i = 0; i < self->count; ++i) {
        JObj *current = self->table[i];
        if (current) HSD_JObjClearFlags(current, 0x20000);
    }
    self->pad00[1] = 0;
    rotation = self->savedRotation;
    for (i = 0; i < self->count; ++i, ++rotation) {
        joint = self->table[i];
        SetRotation(joint, rotation);
    }
}

static inline void ConvertRotations(Normal3D *self) {
    JObj *joint;
    Vec3 angles;
    Quat rotation;
    int i;
    for (i = 0; i < self->count; ++i) {
        joint = self->table[i];
        if (joint) {
            GetRotation(joint, &rotation);
            angles.x = rotation.x;
            angles.y = rotation.y;
            angles.z = rotation.z;
            EulerToQuat(&angles, &rotation);
            SetRotation(joint, &rotation);
            HSD_JObjSetFlags(joint, 0x20000);
        }
    }
    self->pad00[1] = 1;
}

/* The clear and restore loops reuse the same index. */
#pragma opt_lifetimes off
#pragma opt_lifetimes off
extern "C" int clNormal3D_Exec(Normal3D *self)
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
    if (!self->pad00[1]) {
        { ScopedTimer timer(11); RequestAnimation(self); }
        { ScopedTimer timer(7); RunAnimation(self); }
    } else if (self->savedRotation) {
        RestoreRotations(self);
        { ScopedTimer timer(8); Attach(self, self->row); }
        { ScopedTimer timer(11); RequestAnimation(self); }
        { ScopedTimer timer(7); RunAnimation(self); }
        ConvertRotations(self);
    }
    return 1;
}
```
