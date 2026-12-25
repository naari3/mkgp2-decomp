/*
 * clNormal3DNodeManager (cLNormal3DWrap): pool of 0x200 render slots over
 * 0x99 shared model handles, 0x80088C84..0x80089834.
 * The base is clNodeManager<char *, clNormal3D *> (a std::map at +4); the
 * map's tree functions (0x80089834..0x80089C58) are this unit's template
 * instances and follow the header's destructor.
 *
 * Built with -RTTI on, -inline noauto,deferred and -sym on. Deferred
 * inlining emits the functions in reverse source order, so they are written
 * here from the last address to the first. The base dtor (__dt__31clNodeManager<Pc,P10clNormal3D>Fv) is
 * the inline template dtor from game/types/clNodeManager.h: generated right
 * after the ctor that first uses the base vtable, placed in the header's
 * own .text after every function of this file.
 */

#define CLNORMAL3DWRAP_OWNER
#include "game/cLNormal3DWrap.h"
#include "game/ItemModelTables.h"
#include "game/types/clNormal3D.h"
#include "game/types/size_t.h"

extern "C" {
#include "game/MemoryManager_Alloc.h"
void *memset(void *dst, int val, size_t n);
void PSMTXIdentity(float m[3][4]);

int g_normal3DWrapActiveCount; /* active slot count */
int g_normal3DWrapPeakCount; /* peak active slot count */

HSD_JObj *ResolveJointByName(struct clNormal3D *obj, const char *name);
void HSD_MtxGetTranslate(void *src, float *out);
int Object_BindMatrixSource(struct clNormal3D *self, float (*mtx)[4], struct HSD_JObj *jobj);
void Object_DriveAnimMatrix(struct clNormal3D *obj);
void Object_ClearAnimBinding(struct clNormal3D *obj);
void Object_SetJObjPositionVec(struct clNormal3D *obj, float *v);
void JObj_SetRotationQuat(struct clNormal3D *obj, float x, float y, float z);
void Object_SetColorRGBA(struct clNormal3D *obj, int arg, float r, float g, float b, float a);
void HSD_TObjSetUVMtx(float (*m)[4]);
int clNormal3D_SetAnimLoop(struct clNormal3D *self, float frame, struct clNormal3D *source, float speed, float loopFrame, float endFrame);
int Object_RenderJObjTree(struct clNormal3D *self, int mode);
}

class ModelHandle {
public:
    ModelHandle(const char *archive, clNormal3D *instance);
    ~ModelHandle() {}

    const char *m_archive;
    clNormal3D *m_instance;
    int m_refcount;
    void SetInstance(clNormal3D *instance);
    int DecRefcountToZero();
    void IncRefcount();
    clNormal3D * GetInstance();
    const char * GetArchive();
};

extern "C" {
}

class cLNormal3DWrap_Slot {
public:
    cLNormal3DWrap_Slot();
    ~cLNormal3DWrap_Slot();

    inline void ScrollUV(float du, float dv)
    {
        float u;
        float v;

        if (uvMtxValid == 0) {
            PSMTXIdentity(uvMtx);
            uvMtxValid = 1;
        }
        u = uvMtx[0][3] + du;
        v = uvMtx[1][3] + dv;
        if (u > 0.0f) {
            while (u > 1.0f) {
                u -= 1.0f;
            }
        } else {
            while (u < -1.0f) {
                u += 1.0f;
            }
        }
        if (v > 0.0f) {
            while (v > 1.0f) {
                v -= 1.0f;
            }
        } else {
            while (v < -1.0f) {
                v += 1.0f;
            }
        }
        uvMtx[0][3] = u;
        uvMtx[1][3] = v;
    }

    inline void Deactivate()
    {
        if (active) {
            g_normal3DWrapActiveCount--;
            active = 0;
        }
    }

    inline void Activate(ModelHandle *h, int index)
    {
        g_normal3DWrapActiveCount++;
        if (g_normal3DWrapActiveCount > g_normal3DWrapPeakCount) {
            g_normal3DWrapPeakCount = g_normal3DWrapActiveCount;
        }
        active = 1;
        uvMtxValid = 0;
        model = h;
        matrixSource = 0;
        color[0] = 1.0f;
        color[1] = 1.0f;
        color[2] = 1.0f;
        color[3] = 1.0f;
        pos[0] = 0.0f;
        pos[1] = 0.0f;
        pos[2] = 0.0f;
        rot[0] = 0.0f;
        rot[1] = 0.0f;
        rot[2] = 0.0f;
        renderFlags = 0;
        ScrollUV(0.0f, 0.0f);
        animFrame = 0.0f;
        animSpeed = 1.0f;
        joint = 0;
        modelIndex = index;
    }

    float (*matrixSource)[4];
    ModelHandle *model;
    float pos[3];
    float rot[3];
    float scale[3];
    float color[4];
    int renderFlags;
    unsigned char uvMtxValid;
    unsigned char pad41[3];
    float uvMtx[3][4];
    float animFrame;
    float animSpeed;
    HSD_JObj *joint;
    int modelIndex;
    unsigned char active;
};

#include "game/types/clNormal3DNodeManager.h"

void ModelHandle::SetInstance(clNormal3D *instance) {
    this->m_instance = instance;
}

ModelHandle::ModelHandle(const char *archive, clNormal3D *instance)
{
    m_archive = archive;
    m_instance = instance;
    m_refcount = 1;
}

int ModelHandle::DecRefcountToZero() {
    return --this->m_refcount <= 0 ? 1 : 0;
}

void ModelHandle::IncRefcount() {
    this->m_refcount++;
}
clNormal3D * ModelHandle::GetInstance() {
    return this->m_instance;
}
const char * ModelHandle::GetArchive() {
    return this->m_archive;
}

extern "C" void cLNormal3DWrap_Slot_Render(cLNormal3DWrap_Slot *slot)
{
    clNormal3D *obj = slot->model->GetInstance();

    if (slot->matrixSource != 0) {
        Object_BindMatrixSource(obj, slot->matrixSource, 0);
        Object_DriveAnimMatrix(obj);
    } else {
        Object_ClearAnimBinding(obj);
        Object_SetJObjPositionVec(obj, slot->pos);
        obj->SetJObjScaleVec(slot->scale);
        JObj_SetRotationQuat(obj, slot->rot[0], slot->rot[1], slot->rot[2]);
    }
    Object_SetColorRGBA(obj, 0, slot->color[0], slot->color[1], slot->color[2], slot->color[3]);
    obj->ClearJObjFlagsAll(0x800);
    obj->SetJObjFlagsAll(slot->renderFlags);
    if (slot->uvMtxValid == 1) {
        HSD_TObjSetUVMtx(slot->uvMtx);
    }
    clNormal3D_SetAnimLoop(obj, slot->animFrame, 0, 1.0f, 0.0f, 0.0f);
    obj = slot->model->GetInstance();
    if (slot->joint == 0) {
        Object_RenderJObjTree(obj, 7);
    } else {
        obj->RenderJObjEx(slot->joint, 7);
    }
    HSD_TObjSetUVMtx(0);
}

extern "C" void cLNormal3DWrap_Slot_AdvanceAnimFrame(cLNormal3DWrap_Slot *slot)
{
    slot->animFrame += slot->animSpeed;
}

extern "C" void cLNormal3DWrap_Slot_GetOrLoadJointTransform(cLNormal3DWrap_Slot *slot, float *out)
{
    if (slot->matrixSource == 0) {
        out[0] = slot->pos[0];
        out[1] = slot->pos[1];
        out[2] = slot->pos[2];
    } else {
        HSD_MtxGetTranslate(slot->matrixSource, out);
    }
}

extern "C" void cLNormal3DWrap_Slot_SetPositionXYZ(cLNormal3DWrap_Slot *slot, float x, float y, float z)
{
    slot->pos[0] = x;
    slot->pos[1] = y;
    slot->pos[2] = z;
}

extern "C" void cLNormal3DWrap_Slot_SetScaleVec3(cLNormal3DWrap_Slot *slot, float x, float y, float z)
{
    slot->scale[0] = x;
    slot->scale[1] = y;
    slot->scale[2] = z;
}

extern "C" void cLNormal3DWrap_Slot_SetRotationXYZ(cLNormal3DWrap_Slot *slot, float x, float y, float z)
{
    slot->rot[0] = x;
    slot->rot[1] = y;
    slot->rot[2] = z;
}

extern "C" void cLNormal3DWrap_Slot_SetRotationZ(cLNormal3DWrap_Slot *slot, float z)
{
    slot->rot[2] = z;
}

extern "C" void cLNormal3DWrap_Slot_SetRenderFlags(cLNormal3DWrap_Slot *slot, int flags)
{
    slot->renderFlags = flags;
}

extern "C" void cLNormal3DWrap_Slot_AdvanceUVScrollWrapped(cLNormal3DWrap_Slot *slot, float du, float dv)
{
    float u;
    float v;

    if (slot->uvMtxValid == 0) {
        PSMTXIdentity(slot->uvMtx);
        slot->uvMtxValid = 1;
    }
    u = slot->uvMtx[0][3] + du;
    v = slot->uvMtx[1][3] + dv;
    if (u > 0.0f) {
        while (u > 1.0f) {
            u -= 1.0f;
        }
    } else {
        while (u < -1.0f) {
            u += 1.0f;
        }
    }
    if (v > 0.0f) {
        while (v > 1.0f) {
            v -= 1.0f;
        }
    } else {
        while (v < -1.0f) {
            v += 1.0f;
        }
    }
    slot->uvMtx[0][3] = u;
    slot->uvMtx[1][3] = v;
}

extern "C" void cLNormal3DWrap_Slot_SetRotationQuat(cLNormal3DWrap_Slot *slot, float r, float g, float b, float a)
{
    slot->color[0] = r;
    slot->color[1] = g;
    slot->color[2] = b;
    slot->color[3] = a;
}

extern "C" void cLNormal3DWrap_Slot_SetMatrixSource(cLNormal3DWrap_Slot *slot, void *src)
{
    slot->matrixSource = (float (*)[4])src;
}

extern "C" void cLNormal3DWrap_Slot_ClearMatrixSource(cLNormal3DWrap_Slot *slot)
{
    slot->matrixSource = 0;
}

extern "C" void cLNormal3DWrap_Slot_SetAnimFrame(cLNormal3DWrap_Slot *slot, float frame)
{
    slot->animFrame = frame;
}

extern "C" void cLNormal3DWrap_Slot_SetAnimSpeed(cLNormal3DWrap_Slot *slot, float speed)
{
    slot->animSpeed = speed;
}

extern "C" void cLNormal3DWrap_Slot_ResolveJoint(cLNormal3DWrap_Slot *slot, const char *name)
{
    slot->joint = ResolveJointByName(slot->model->GetInstance(), name);
}

cLNormal3DWrap_Slot::cLNormal3DWrap_Slot()
{
    active = 0;
}

cLNormal3DWrap_Slot::~cLNormal3DWrap_Slot()
{
    Deactivate();
}

static inline const char *EffectArchiveForHandle(int index)
{
#ifndef __MWERKS__
    /* The final unused handle reads the zero following the 152 archive rows
     * in the GameCube image (g_dbgPaletteColors[0]). */
    if (index == 0x98)
        return 0;
#endif
    return g_effectModelTable[index].archive;
}

clNormal3DNodeManager::clNormal3DNodeManager()
{
    int i;
    int j;

    m_handles = new ModelHandle *[0x99];
    memset(m_handles, 0, 0x99 * sizeof(ModelHandle *));
    m_slots = new cLNormal3DWrap_Slot[0x200];
    m_freeList = new cLNormal3DWrap_Slot *[0x200];
    for (i = 0; i < 0x200; i++) {
        m_freeList[i] = &m_slots[i];
    }
    m_freeCount = 0x200;
    for (j = 0; j < 0x99; j++) {
        m_handles[j] = new ModelHandle(EffectArchiveForHandle(j), 0);
        if (m_handles[j] != 0) {
            m_handles[j]->DecRefcountToZero();
        }
    }
}

clNormal3DNodeManager::~clNormal3DNodeManager()
{
    int i;
    clNormal3D *obj;

    g_normal3DWrapActiveCount = 0;
    for (i = 0; i < 0x99; i++) {
        if (m_handles[i] != 0) {
            obj = m_handles[i]->GetInstance();
            if (obj != 0) {
                delete obj;
            }
            m_handles[i]->SetInstance(0);
            delete m_handles[i];
            m_handles[i] = 0;
        }
    }
    delete[] m_freeList;
    delete[] m_slots;
    delete[] m_handles;
}

extern "C" cLNormal3DWrap_Slot *cLNormal3DWrap_Mgr_AcquireSlot(clNormal3DNodeManager *mgr, int index, unsigned char flags)
{
    const char *archive;
    cLNormal3DWrap_Slot *slot;

    if (index < 0 || index >= 0x98) {
        return 0;
    }
    archive = g_effectModelTable[index].archive;
    if (mgr->m_handles[index]->GetInstance() != 0) {
        slot = mgr->PopFreeSlot();
        if (slot == 0) {
            return 0;
        }
        mgr->m_handles[index]->IncRefcount();
        slot->Activate(mgr->m_handles[index], index);
        return slot;
    }
    mgr->m_handles[index]->SetInstance(new clNormal3D(archive, flags));
    mgr->m_handles[index]->IncRefcount();
    slot = mgr->PopFreeSlot();
    slot->Activate(mgr->m_handles[index], index);
    return slot;
}

extern "C" void cLNormal3DWrap_Mgr_ReleaseSlot(clNormal3DNodeManager *mgr, cLNormal3DWrap_Slot *slot)
{
    if (slot != 0) {
        slot->model->GetArchive();
        slot->Deactivate();
        if (mgr->m_freeCount < 0x200) {
            mgr->m_freeList[mgr->m_freeCount] = slot;
            mgr->m_freeCount++;
        }
    }
}

extern "C" int cLNormal3DWrap_Mgr_GetPeakActiveCount(void)
{
    return g_normal3DWrapPeakCount;
}

/* fakematch (pragma): the members of the map's tree are instantiated at the
 * end of the unit, and the image has them built with automatic inlining
 * (__tree::destroy expands itself three levels deep, 0x3C8 bytes), while no
 * function of this file is inlined automatically (-inline noauto). How the
 * original build had both is not known. natural: no pragma. */
#pragma auto_inline on
