/* clNormal3D: a model loaded from a .dat archive, 0x80030D24..0x80034A3C.
 * One file: its float and short-string pool (.sdata2 0x806D2340..0x806D2380)
 * and its strings (.rodata 0x802E9780..0x802E9800) come out in the target's
 * order only when every function below is compiled together. */
#include "game/types/HSD_JObj.h"
#include "game/types/AnimRow.h"
#include "game/types/clNormal3D.h"
#include "game/types/clRom.h"
#include "game/types/HSD_RenderMode.h"
#include "game/types/HSD_TObj.h"
#include "game/types/HSD_MObj.h"
#include "game/types/Quat.h"
#include "game/types/ScopedTimer.h"
#include "game/types/size_t.h"
#include "game/types/Vec.h"
#include "game/clRom.h"
#include "sysdolphin/baselib/archive.h"
#include <dolphin/gx/GXManage.h>
extern "C" {
#include "sysdolphin/baselib/jobj.h"
#include "sysdolphin/baselib/dobj.h"
#include "sysdolphin/baselib/mobj.h"
#include "sysdolphin/baselib/aobj.h"
#include "sysdolphin/baselib/mtx.h"
#include "sysdolphin/baselib/debug.h"
#include "game/JObjInline.h"
/* model.cpp has no header of its own. */
void MJObj_SetColorRGBA_Float(struct MJObj *self, float r, float g, float b, float a);
/* quatlib.c (sysdolphin) has no header here; it takes Vec3 and Quaternion,
 * the same layouts as Vec and Quat. */
void EulerToQuat(Vec *, Quat *);

#include "game/types/MtxTypes.h"

#include "sysdolphin/baselib/tobj.h"
#include "game/types/mtx_fns.h"

#include "game/JObjNav.h"
#include "game/DObjNav.h"

/* The quaternion calls are declared here: mtx_fns.h has none, and the SDK's
 * take its Quaternion, not game/types/Quat.h's Quat. */
extern void PSQUATAdd(const Quat *p, const Quat *q, Quat *r);
extern void PSQUATSubtract(const Quat *p, const Quat *q, Quat *r);
extern float PSQUATDotProduct(const Quat *p, const Quat *q);
extern void C_QUATLerp(const Quat *p, const Quat *q, Quat *r, float t);

typedef void (*AnimCallback)(void);
extern "C" {
#include "game/types/operator_new.h"
}
}

/* jobj.c's joint search; jobj.h does not declare it. Declared with the
 * untyped pointers this file passes (the archive symbol and descriptor). */
extern "C" HSD_JObj *HSD_JObjFindByJoint(void *symbol, void *root, HSD_JObj *jobj);

extern "C" {
/* model.cpp, which has no header. */
extern void clModelM_Construct(AnimRow*, HSD_JObj**, HSD_JObj**);
extern int lGetJObjList(HSD_JObj *, HSD_JObj**, int);
#include "game/Debug.h"
}

void clNormal3D::ReleaseAnimResource()
{
    if (archive != 0) {
        archive->TakeArchiveData();
    }
}

/* Puts jobj and its subtree (not looking under instances) into table from
 * `index` on, and returns the next free index. */
int lGetJObjList(HSD_JObj* jobj, HSD_JObj** table, int index)
{
    if (jobj != 0) {
        table[index++] = jobj;
        if (!(jobj->flags & JOBJ_INSTANCE)) {
            for (HSD_JObj *child = jobj->child; child != 0; child = child->next) {
                index = lGetJObjList(child, table, index);
            }
        }
    }
    return index;
}

/* The flag is an unsigned char all the way down: callers pass their byte
 * unconverted (KPPlayerKart, clCSOrgKartModel,
 * clNormal3DNodeManager::AcquireSlot) and Load tests its low byte. */
clNormal3D::clNormal3D(const char *filename, unsigned char useSkinModel) {

    archive    = 0;
    sceneData  = 0;
    root       = 0;
    frame      = -1.0f;
    animated   = 0;
    mtx        = 0;
    animMtx    = 0;
    savedRotation = 0;
    quatRotations    = 0;
    root       = 0;   /* intentional double-store */
    model      = 0;
    unused38    = 0;
    ownsModel = 0;
    table      = 0;
    count      = -1;
    boundJoint = 0;
    enabled    = 1;
    colorR   = -1.0f;
    colorG   = -1.0f;
    colorB   = -1.0f;
    colorA   = -1.0f;
    Load(filename, 0, useSkinModel);
}

clNormal3D::~clNormal3D() {
    GXDrawDone();
    if (archive != 0 || ownsModel == 1) {
        if (model != 0) {
            HSD_JObjUnref(model);
        } else if (root != 0) {
            HSD_JObjUnref(root);
        }
        if (archive != 0) {
            archive->Release();
        }
    }
    if (savedRotation != 0) {
        delete[] savedRotation;
    }
    delete[] table;
}

static void* FirstAnimation(void** list)
{
    if (list == 0) return 0;
    return list[0];
}

/* Loads model `slot` of the archive's scene_data: as a model with its
 * render setup (construct 1, translucent pass off) or as a bare joint
 * tree, then the flat joint table (hangs if the count disagrees) and
 * whether the row has any animation. 0 when already loaded or missing. */
int clNormal3D::Load(const char* path, int slot, unsigned char construct)
{
    AnimRow** rows;
    AnimRow** cursor;
    int i;
    if (root != 0) return 0;
    archive = FileLoader_Open(path);
    if (archive == 0) return 0;
    sceneData = (AnimRows*)HSD_ArchiveGetPublicAddress(
        archive->GetCurrent(), "scene_data");
    rows = sceneData->rows;
    if (rows == 0) return 0;
    for (cursor = rows, i = 0; i < slot; ++i, ++cursor) {
        if (*cursor == 0) return 0;
    }
    row = rows[slot];
    if (construct == 1) {
        clModelM_Construct(row, &model, &root);
        SetFlags(RENDER_XLU, 0);
    } else {
        root = HSD_JObjLoadJoint((HSD_Joint *)row->descriptor);
    }
    count = CountJObjs(root, 0);
    table = new HSD_JObj*[count];
    int flattened = lGetJObjList(root, table, 0);
    if (flattened != count) {
        DebugPrintf("clNormal3D::load::lGetJObjList is over member\n");
        for (;;) {}
    }
    if (FirstAnimation(row->joint) != 0 ||
        FirstAnimation(row->material) != 0 ||
        FirstAnimation(row->shape) != 0) {
        animated = 1;
    }
    return 1;
}

/* Hands the bound joint its matrix (the set one, else the animation's);
 * with neither and no animation, refreshes the tree's matrices. */
int clNormal3D::DriveAnimMatrix()
{
    ScopedTimer timer(METRIC_YOKOME);

    if (root == 0) {
        return 0;
    }
    if (mtx != 0) {
        HSD_JObjSetUserMtx(boundJoint, mtx);
    } else if (animMtx != 0) {
        HSD_JObjSetUserMtx(boundJoint, animMtx);
    } else if (!animated) {
        HSD_JObjCheckDependAll(root);
    }
    return 1;
}

int clNormal3D::RenderJObjTree(int mode)
{
    if (root == 0) {
        return 0;
    }
    HSD_JObjDispAll(root, 0, mode, 0);
    return 1;
}

int clNormal3D::RenderJObjEx(HSD_JObj *jobj, int mode)
{
    if (jobj == 0) {
        return 0;
    }
    HSD_JObjDispAll(jobj, 0, mode, 0);
    return 1;
}

/* Each frame `mtx` becomes jobj's user matrix (the root when jobj is 0),
 * and the position and matrix getters read it. */
int clNormal3D::BindMatrixSource(float (*mtx)[4], HSD_JObj *jobj)
{
    if (root == 0) {
        return 0;
    }
    if (boundJoint != 0) {
        ClearAnimBinding();
    }
    this->mtx = mtx;
    animMtx = 0;
    boundJoint = jobj == 0 ? root : jobj;
    return 1;
}

/* As BindMatrixSource, but the getters keep reading the joint. */
int clNormal3D::SetAnimBinding(float (*mtx)[4], HSD_JObj *jobj)
{
    if (root == 0) {
        return 0;
    }
    if (boundJoint != 0) {
        ClearAnimBinding();
    }
    this->mtx = 0;
    animMtx = mtx;
    boundJoint = jobj == 0 ? root : jobj;
    return 1;
}

/* Object JObj binding helpers, 0x80033F10..0x80034508: animation/matrix
 * source binding, JObj display, and the per-frame matrix drive (timed). */
static void jobj_clear_flags(HSD_JObj *jobj, unsigned int flags)
{
    if (jobj == 0) {
        __assert("jobj.h", 0x4AF, "jobj");
    }
    jobj->flags &= ~flags;
}

/* Drops either binding and clears the joint's user-matrix flags
 * (set by HSD_JObjSetUserMtx). */
int clNormal3D::ClearAnimBinding()
{
    if (root == 0) {
        return 0;
    }
    mtx = 0;
    animMtx = 0;
    HSD_JObj *jobj = boundJoint;
    if (jobj != 0) {
        jobj_clear_flags(jobj, JOBJ_USER_DEFINED_MTX | JOBJ_MTX_INDEPEND_PARNT | JOBJ_MTX_INDEPEND_SRT);
        HSD_JObjSetMtxDirty(jobj);
    }
    boundJoint = 0;
    return 1;
}

/* The model's root joint (the argument is the model, not an archive). */
HSD_JObj *clNormal3D::GetRootJObj()
{
    HSD_JObj *root = this->root;
    if (root != 0) return root;
    return 0;
}

/* The joint whose descriptor the current archive exports as `name`; 0
 * with no model, and 0 when the search lands on the root. */
HSD_JObj *clNormal3D::ResolveJointByName(const char *name)
{
    void *archive;

    if (root == 0) {
        return 0;
    }
    archive = this->archive->GetCurrent();
    HSD_JObj *jobj = root;
    AnimRows *model = jobj == 0 ? 0 : sceneData;
    if (jobj == 0) {
        jobj = 0;
    }
    HSD_JObj *result = HSD_JObjFindByJoint(HSD_ArchiveGetPublicAddress(archive, name), (*model->rows)->descriptor, jobj);
    if (result == root) {
        return 0;
    }
    return result;
}

inline void clNormal3D::Attach(AnimRow *row) {
    void *joint = FirstAnimation(row->joint);
    void *material = FirstAnimation(row->material);
    void *shape = FirstAnimation(row->shape);
    HSD_JObjAddAnimAll(root, (HSD_AnimJoint *)joint, (HSD_MatAnimJoint *)material,
                       (HSD_ShapeAnimJoint *)shape);
}

static void RequestJoints(HSD_JObj **table, int count, float frame) {
    for (int index = 0; index < count; ++index) {
        HSD_JObjReqAnimByFlags(table[index], 0x7FF, frame);
    }
}

/* Requests every joint's animation at `frame`. */
inline void clNormal3D::RequestJointAnims(float frame) {
    HSD_JObj **joints = table;
    int n = count;
    if (joints) RequestJoints(joints, n, frame);
}

static int HasDObjList(HSD_JObj *joint) {
    if (joint->flags & (JOBJ_PTCL | JOBJ_SPLINE)) return 0;
    return 1;
}

static void AnimateJoint(HSD_JObj *joint) {
    if (joint != 0) {
        HSD_AObjInterpretAnim(joint->aobj, joint, joint->class_info->animate);
        if (HasDObjList(joint)) HSD_DObjAnimAll(joint->dobj);
    }
}

static void AnimateJoints(HSD_JObj **table, int count) {
    if (table != 0) {
        for (int index = 0; index < count; ++index) {
            AnimateJoint(table[index]);
        }
        HSD_JObjCheckDepend(*table);
    }
}

/* Runs every joint's animation, then the end-of-animation callbacks. */
inline void clNormal3D::AnimateJointTable() {
    int n;
    HSD_JObj **joints;
    joints = table;
    n = count;
    if (joints) {
        HSD_AObjInitEndCallBack();
        AnimateJoints(joints, n);
        HSD_AObjInvokeCallBacks();
    }
}

/* Sets the playback speed and the loop and end frames, and when the
 * model's (or `source`'s) animation row has any joint, material or shape
 * animation, attaches that row at `frame` (kept as it is when negative)
 * and animates the joint table once. 0 without a model. */
int clNormal3D::SetAnimLoop(float frame,
    clNormal3D *source, float speed, float loopFrame, float endFrame)
{
    if (root == 0) return 0;
    changed = 1;
    this->speed = speed;
    this->loopFrame = loopFrame;
    this->endFrame = endFrame;
    unsigned char updated = 0;
    if (source == 0) {
        if (frame >= 0.0f) this->frame = frame;
        if (FirstAnimation(row->joint) || FirstAnimation(row->material) || FirstAnimation(row->shape)) {
            {
                ScopedTimer timer(METRIC_YAMANA);
                Attach(row);
            }
            {
                ScopedTimer timer(METRIC_MIYAZAKI);
                RequestJointAnims(this->frame);
            }
            animated = 1;
            updated = 1;
        }
    } else {
        if (frame >= 0.0f) source->frame = frame;
        if (FirstAnimation(source->row->joint) || FirstAnimation(source->row->material) || FirstAnimation(source->row->shape)) {
            {
                ScopedTimer timer(METRIC_YAMANA);
                Attach(source->row);
            }
            {
                ScopedTimer timer(METRIC_MIYAZAKI);
                RequestJointAnims(source->frame);
            }
            animated = 1;
            updated = 1;
        }
    }
    if (updated == 1) {
        ScopedTimer timer(METRIC_MIYOSHI);
        AnimateJointTable();
    }
    return 1;
}

/* The loops over the joint table. An animation sets a joint's rotation as
 * angles. ConvertRotations turns them into quaternions after the step, and
 * RestoreRotations puts the saved angles back before the next one. */
inline void clNormal3D::ClearRotationFlags() {
    for (int index = 0; index < count; ++index) {
        HSD_JObj *joint = table[index];
        if (joint) HSD_JObjClearFlags(joint, JOBJ_USE_QUATERNION);
    }
}

inline void clNormal3D::RestoreRotations() {
    quatRotations = 0;
    Quat *rotation = savedRotation;
    for (int index = 0; index < count; ++index) {
        HSD_JObjSetRotation(table[index], &rotation[index]);
    }
}

/* The joint's rotation holds Euler angles in x, y and z: turns them into
 * a quaternion and marks the joint as using one. */
static void ConvertRotation(HSD_JObj *joint) {
    if (joint) {
        Vec angles;
        Quat rotation;
        HSD_JObjGetRotation(joint, &rotation);
        angles.x = rotation.x;
        angles.y = rotation.y;
        angles.z = rotation.z;
        EulerToQuat(&angles, &rotation);
        HSD_JObjSetRotation(joint, &rotation);
        HSD_JObjSetFlags(joint, JOBJ_USE_QUATERNION);
    }
}

inline void clNormal3D::ConvertRotations() {
    for (int index = 0; index < count; index++) {
        ConvertRotation(table[index]);
    }
    quatRotations = 1;
}

inline void clNormal3D::SaveRotations() {
    if (savedRotation) {
        Quat *rotation = savedRotation;
        for (int index = 0; index < count; ++index) {
            HSD_JObjGetRotation(table[index], &rotation[index]);
        }
    }
}

/* Plays the animation at `speed` for a model whose rotations are blended
 * as quaternions: the rest rotations are saved the first time and restored
 * before each step, the row (this model's or `source`'s) is attached at
 * `frame` and animated, and the angles become quaternions after. */
int clNormal3D::DriveAnimAndSkin(float frame, float speed, clNormal3D *source)
{
    if (!root) return 0;
    if (!savedRotation) {
        jointCount = CountJObjs(root, 0);
        savedRotation = new Quat[jointCount];
        SaveRotations();
    } else {
        ClearRotationFlags();
        RestoreRotations();
    }
    changed=1;
    this->speed=speed;
    if (!source) {
        if (frame>=0.0f) this->frame=frame;
        { ScopedTimer timer(METRIC_YAMANA); Attach(row); }
        {
            ScopedTimer timer(METRIC_MIYAZAKI);
            RequestJointAnims(this->frame);
        }
    } else {
        if (frame>=0.0f) source->frame=frame;
        { ScopedTimer timer(METRIC_YAMANA); Attach(source->row); }
        {
            ScopedTimer timer(METRIC_MIYAZAKI);
            RequestJointAnims(source->frame);
        }
    }
    {
        ScopedTimer timer(METRIC_MIYOSHI);
        AnimateJointTable();
    }
    ConvertRotations();
    return 1;
}

/* Per-frame update of a clNormal3D model. Advances and loops the animation
 * frame, then requests and runs the joint/material/shape animation under the
 * profiler timers. When the rotations were converted to quaternions (see
 * clNormal3D::DriveAnimAndSkin), the saved rotations are restored first and
 * converted again afterwards. */
int clNormal3D::Exec()
{
    if (!root) return 0;
    if (frame < 0.0f) return 0;
    if (changed) {
        changed=0;
    } else {
        frame=frame+speed;
        if (0.0f < endFrame && endFrame < frame) frame=loopFrame;
    }
    AnimRow *row=this->row;
    if (!FirstAnimation(row->joint) && !FirstAnimation(row->material) && !FirstAnimation(row->shape)) return 1;
    if (!quatRotations) {
        { ScopedTimer timer(METRIC_MIYAZAKI); RequestJointAnims(frame); }
        { ScopedTimer timer(METRIC_MIYOSHI); AnimateJointTable(); }
    } else if (savedRotation) {
        ClearRotationFlags();
        RestoreRotations();
        { ScopedTimer timer(METRIC_YAMANA); Attach(this->row); }
        { ScopedTimer timer(METRIC_MIYAZAKI); RequestJointAnims(frame); }
        { ScopedTimer timer(METRIC_MIYOSHI); AnimateJointTable(); }
        ConvertRotations();
    }
    return 1;
}

/* Starts at `frame` (a negative one is refused) with `speed` frames per
 * Exec; endFrame 0 means no loop. */
int clNormal3D::StartAnim(float frame, float speed, float endFrame)
{
    if (root == 0) {
        return 0;
    }
    if (frame < 0.0f) {
        return 0;
    }
    this->frame = frame;
    this->speed = speed;
    this->endFrame = endFrame;
    return 1;
}

/* count plus the joints in jobj's subtree, not looking under instances. */
int clNormal3D::CountJObjs(HSD_JObj *jobj, int count)
{
    if (jobj != 0) {
        count++;
        if (!(jobj->flags & JOBJ_INSTANCE)) {
            for (HSD_JObj *child = jobj->child; child != 0; child = child->next) {
                count = CountJObjs(child, count);
            }
        }
    }
    return count;
}

/* Blend two JObj transforms into a third one. Position and scale are linearly
 * interpolated; the rotation is lerped along the shorter arc (src's
 * quaternion is compared against dst's and dst's is negated when the sum is
 * shorter than the difference). */
void clNormal3D::BlendQuatLerp(HSD_JObj *src, HSD_JObj *dst,
                              HSD_JObj *blend, float weight)
{
    Quat srcRotation;
    Quat dstRotation;
    Quat combined;

    float srcPosX = src->translate.x;
    float dstPosX = dst->translate.x;
    blend->translate.x = srcPosX * (1.0f - weight) + dstPosX * weight;
    float srcPosY = src->translate.y;
    float dstPosY = dst->translate.y;
    blend->translate.y = srcPosY * (1.0f - weight) + dstPosY * weight;
    float srcPosZ = src->translate.z;
    float dstPosZ = dst->translate.z;
    blend->translate.z = srcPosZ * (1.0f - weight) + dstPosZ * weight;
    float srcScaleX = src->scale.x;
    float dstScaleX = dst->scale.x;
    blend->scale.x = srcScaleX * (1.0f - weight) + dstScaleX * weight;
    float srcScaleY = src->scale.y;
    float dstScaleY = dst->scale.y;
    blend->scale.y = srcScaleY * (1.0f - weight) + dstScaleY * weight;
    float srcScaleZ = src->scale.z;
    float dstScaleZ = dst->scale.z;
    blend->scale.z = srcScaleZ * (1.0f - weight) + dstScaleZ * weight;

    HSD_JObjGetRotation(src, &srcRotation);
    HSD_JObjGetRotation(dst, &dstRotation);
    PSQUATSubtract(&srcRotation, &dstRotation, &combined);
    float difference = PSQUATDotProduct(&combined, &combined);
    PSQUATAdd(&srcRotation, &dstRotation, &combined);
    float sum = PSQUATDotProduct(&combined, &combined);
    if (difference > sum) {
        dstRotation.x = -dstRotation.x;
        dstRotation.y = -dstRotation.y;
        dstRotation.z = -dstRotation.z;
        dstRotation.w = -dstRotation.w;
    }
    C_QUATLerp(&srcRotation, &dstRotation, &blend->rotate, weight);
}

void clNormal3D::CopyTransform(HSD_JObj *src, HSD_JObj *dst)
{
    dst->translate = src->translate;
    dst->rotate = src->rotate;
    dst->scale = src->scale;
}

void clNormal3D::BlendOrCopyTimed(HSD_JObj *source, HSD_JObj *destination, float weight, HSD_JObj *blend)
{
    ScopedTimer timer(METRIC_HIDAKA);
    BlendOrCopy(source, destination, blend, weight);
    if (blend != 0 && !(blend->flags & JOBJ_MTX_INDEPEND_SRT)) {
        HSD_JObjSetMtxDirty(blend);
    }
}

/* Walks two or three joint trees in parallel: blends src's and dst's
 * transforms into blend's, or without one copies src's onto dst. */
void clNormal3D::BlendOrCopy(HSD_JObj *src, HSD_JObj *dst, HSD_JObj *blend, float weight)
{
    HSD_JObj *srcChild;
    HSD_JObj *dstChild;
    HSD_JObj *blendChild;

    if (src == 0 || dst == 0) {
        return;
    }
    if (blend != 0) {
        BlendQuatLerp(src, dst, blend, weight);
    } else {
        CopyTransform(src, dst);
    }
    if (HSD_JObjGetFlags(src) & JOBJ_INSTANCE) {
        return;
    }
    if (blend != 0) {
        for (srcChild = src->child, dstChild = dst->child, blendChild = blend->child; srcChild != 0;
             srcChild = srcChild->next, dstChild = dstChild->next, blendChild = blendChild->next) {
            BlendOrCopy(srcChild, dstChild, blendChild, weight);
        }
    } else {
        for (srcChild = src->child, dstChild = dst->child; srcChild != 0; srcChild = srcChild->next, dstChild = dstChild->next) {
            BlendOrCopy(srcChild, dstChild, 0, 0.0f);
        }
    }
}

float clNormal3D::GetAnimFrame() {
    float frame;

    if (root == 0) {
        return 0.0f;
    }
    frame = this->frame;
    if (frame < 0.0f) {
        return 0.0f;
    }
    return frame;
}

int clNormal3D::SetAnimFrame(float frame) {
    if (root == 0) {
        return 0;
    }
    if (this->frame < 0.0f) {
        return 0;
    }
    if (frame < 0.0f) {
        return 0;
    }
    changed = 1;
    this->frame = frame;
    return 1;
}

int clNormal3D::SetAnimSpeed(float speed) {
    if (root == 0) {
        return 0;
    }
    if (frame < 0.0f) {
        return 0;
    }
    if (speed < 0.0f) {
        return 0;
    }
    this->speed = speed;
    return 1;
}

float (*clNormal3D::GetJObjLocalMatrix())[4] {
    HSD_JObj *jobj = this->root;

    if (jobj == 0) {
        return 0;
    }
    if (this->mtx != 0) {
        return this->mtx;
    }
    return HSD_JObjGetMtxPtr(jobj);
}

int clNormal3D::GetJObjPositionVec(Vec *position)
{
    HSD_JObj *jobj = root;

    if (jobj == 0) {
        return 0;
    }
    if (mtx != 0) {
        HSD_MtxGetTranslate(mtx, &position->x);
    } else {
        HSD_JObjGetTranslation(jobj, position);
    }
    return 1;
}

void clNormal3D::SetEnabled(unsigned char value)
{
    enabled = value;
}

float clNormal3D::GetJObjRotationX() {
    HSD_JObj *jobj = root;

    if (jobj == 0) {
        return 0.0f;
    }
    return HSD_JObjGetRotationX(jobj);
}

float clNormal3D::GetJObjRotationY()
{
    HSD_JObj *jobj = root;

    if (jobj == 0) {
        return 0.0f;
    }
    return HSD_JObjGetRotationY(jobj);
}

float clNormal3D::GetJObjRotationZ() {
    HSD_JObj *jobj = root;

    if (jobj == 0) {
        return 0.0f;
    }
    return HSD_JObjGetRotationZ(jobj);
}

void clNormal3D::SetJObjPositionVec(const Vec *position)
{
    HSD_JObj *jobj = root;

    if (jobj != 0) {
        HSD_JObjSetTranslate(jobj, position);
    }
}

void clNormal3D::SetJObjPositionXYZ(float x, float y, float z)
{
    HSD_JObj *jobj = root;

    if (jobj != 0) {
        Vec translate;
        translate.x = x;
        translate.y = y;
        translate.z = z;
        HSD_JObjSetTranslate(jobj, &translate);
    }
}

void clNormal3D::SetJObjPositionX(float position) {
    HSD_JObj *jobj = root;

    if (jobj != 0) {
        HSD_JObjSetTranslateX(jobj, position);
    }
}

void clNormal3D::SetJObjPositionY(float position) {
    HSD_JObj *jobj = root;

    if (jobj != 0) {
        HSD_JObjSetTranslateY(jobj, position);
    }
}

void clNormal3D::SetJObjPositionZ(float value) {
    HSD_JObj *jobj = root;

    if (jobj != 0) {
        HSD_JObjSetTranslateZ(jobj, value);
    }
}

void clNormal3D::SetJObjScaleVec(float *scale) {
    HSD_JObj *jobj = root;

    if (jobj != 0) {
        HSD_JObjSetScale(jobj, (const Vec *)scale);
    }
}

void clNormal3D::SetJObjScaleXYZ(float x, float y, float z)
{
    HSD_JObj *jobj = root;

    if (jobj != 0) {
        Vec scale;
        scale.x = x;
        scale.y = y;
        scale.z = z;
        HSD_JObjSetScale(jobj, &scale);
    }
}

void clNormal3D::SetJObjRotationX(float rotation)
{
    HSD_JObj *jobj = root;

    if (jobj != 0) {
        HSD_JObjSetRotationX(jobj, rotation);
    }
}

void clNormal3D::SetJObjRotationY(float rotation)
{
    HSD_JObj *jobj = root;

    if (jobj != 0) {
        HSD_JObjSetRotationY(jobj, rotation);
    }
}

void clNormal3D::SetJObjRotationZ(float rotation)
{
    HSD_JObj *jobj = root;

    if (jobj != 0) {
        HSD_JObjSetRotationZ(jobj, rotation);
    }
}

void clNormal3D::SetRotationQuat(float x, float y, float z)
{
    HSD_JObj *jobj = root;

    if (jobj != 0) {
        Quat quat = { 0.0f, 0.0f, 0.0f, 0.0f };

        quat.x = x;
        quat.y = y;
        quat.z = z;
        HSD_JObjSetRotation(jobj, &quat);
    }
}

void clNormal3D::SetJObjFlagsAll(unsigned int flags) {
    HideJObj(root, flags);
}

/* Small Object wrappers around the HSD_JObj flag update helpers. */
void clNormal3D::ClearJObjFlagsAll(unsigned int flags) {
    ShowJObj(root, flags);
}

void clNormal3D::HideJObj(HSD_JObj *jobj, unsigned int flags)
{
    if (jobj != 0) {
        HSD_JObjSetFlagsAll(jobj, flags);
    }
}

void clNormal3D::ShowJObj(HSD_JObj *jobj, unsigned int flags)
{
    if (jobj != 0) {
        HSD_JObjClearFlagsAll(jobj, flags);
    }
}

void clNormal3D::SetJointScale(HSD_JObj *jobj, float x, float y, float z) {
    if (jobj != 0) {
        HSD_JObjSetScaleX(jobj, x);
        HSD_JObjSetScaleY(jobj, y);
        HSD_JObjSetScaleZ(jobj, z);
    }
}

void clNormal3D::SetColorAlphaOnly(float a, HSD_JObj *model)
{
    if (model == 0) {
        model = this->model ? this->model : root;
    }
    if (1.0f != colorR || 1.0f != colorG || 1.0f != colorB || colorA != a) {
        colorR = 1.0f;
        colorG = 1.0f;
        colorB = 1.0f;
        colorA = a;
        MJObj_SetColorRGBA_Float((MJObj *)model, 1.0f, 1.0f, 1.0f, a);
    }
}

void clNormal3D::SetColorRGBA(HSD_JObj *model, float r, float g, float b, float a)
{
    if (colorR != r || colorG != g || colorB != b || colorA != a) {
        colorR = r;
        colorG = g;
        colorB = b;
        colorA = a;
        if (model == 0) {
            model = this->model ? this->model : root;
        }
        MJObj_SetColorRGBA_Float((MJObj *)model, r, g, b, a);
    }
}

/* ORs flags into the render mode of every material from jobj (the root
 * when 0) down, and of the joints after it. */
void clNormal3D::SetFlags(unsigned int flags, HSD_JObj *jobj)
{
    if (jobj == 0) {
        jobj = root;
    }
    for (HSD_DObj *dobj = HSD_JObjGetDObj(jobj); dobj != 0; dobj = HSD_DObjGetNext(dobj)) {
        dobj->mobj->rendermode |= flags;
    }
    if (!(HSD_JObjGetFlags(jobj) & JOBJ_INSTANCE) && HSD_JObjGetChild(jobj) != 0) {
        SetFlags(flags, HSD_JObjGetChild(jobj));
    }
    if (HSD_JObjGetNext(jobj) != 0) {
        SetFlags(flags, HSD_JObjGetNext(jobj));
    }
}

/* Scrolls textures: every UV-mapped texture (coordinate mode 0) under `jobj`
 * (its children and the joints after it too) gets an x, y translation put in
 * front of its matrix; with no joint, the joints of the joint table. Nothing
 * while the model is disabled. */
void clNormal3D::TranslateAndMul(float x, float y, HSD_JObj *jobj)
{
    if (!enabled) {
        return;
    }
    if (jobj != 0) {
        Mtx m;
        HSD_DObj *dobj = HSD_JObjGetDObj(jobj);

        PSMTXTrans(m, x, y, 0.0f);
        for (; dobj != 0; dobj = HSD_DObjGetNext(dobj)) {
            HSD_MObj *mobj = HSD_DObjGetMObj(dobj);
            if (mobj != 0) {
                for (HSD_TObj *tobj = HSD_MObjGetTObj(mobj); tobj != 0; tobj = HSD_TObjGetNext(tobj)) {
                    if ((tobj->flags & 0xF) == 0) {
                        PSMTXConcat(m, tobj->mtx, tobj->mtx);
                    }
                }
            }
        }
        if (!(HSD_JObjGetFlags(jobj) & JOBJ_INSTANCE) && HSD_JObjGetChild(jobj) != 0) {
            TranslateAndMul(x, y, HSD_JObjGetChild(jobj));
        }
        if (HSD_JObjGetNext(jobj) != 0) {
            TranslateAndMul(x, y, HSD_JObjGetNext(jobj));
        }
    } else {
        for (int i = 0; i < count; i++) {
            Mtx m;
            HSD_DObj *dobj = HSD_JObjGetDObj(table[i]);

            PSMTXTrans(m, x, y, 0.0f);
            for (; dobj != 0; dobj = HSD_DObjGetNext(dobj)) {
                HSD_MObj *mobj = HSD_DObjGetMObj(dobj);
                if (mobj != 0) {
                    for (HSD_TObj *tobj = HSD_MObjGetTObj(mobj); tobj != 0; tobj = HSD_TObjGetNext(tobj)) {
                        if ((tobj->flags & 0xF) == 0) {
                            PSMTXConcat(m, tobj->mtx, tobj->mtx);
                        }
                    }
                }
            }
        }
    }
}

/* The first child of `target`, or of the model's root joint (at 0x2C of the
 * model object) when target is null. */
HSD_JObj *clNormal3D::GetFirstChildJObj(HSD_JObj *target)
{
    if (target == 0) {
        target = root;
    }
    if (target == 0) {
        return 0;
    }
    return target->child;
}
