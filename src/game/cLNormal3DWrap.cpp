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

#include "game/cLNormal3DWrap.h"
#include "game/ItemModelTables.h"
#include "game/types/clNormal3D.h"
#include "game/clNormal3D.h"
#include "game/types/size_t.h"
#include "game/types/cLNormal3DWrap_Slot.h"
#include "game/types/clNormal3DNodeManager.h"

#include "game/types/operator_new.h"
#include "game/types/mem_fns.h"
#include "game/types/mtx_fns.h"
#include "sysdolphin/baselib/mtx.h"
#include "sysdolphin/baselib/tobj.h"
extern "C" {

int g_normal3DWrapActiveCount; /* active slot count */
int g_normal3DWrapPeakCount; /* peak active slot count */

}

void ModelHandle::SetInstance(clNormal3D *instance) {
    this->m_instance = instance;
}

ModelHandle::ModelHandle(const char *archive, clNormal3D *instance) {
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
clNormal3D *ModelHandle::GetInstance() {
    return this->m_instance;
}
const char *ModelHandle::GetArchive() {
    return this->m_archive;
}

void cLNormal3DWrap_Slot::Render() {
    clNormal3D *obj = model->GetInstance();

    if (matrixSource != 0) {
        obj->BindMatrixSource(matrixSource, 0);
        obj->DriveAnimMatrix();
    } else {
        obj->ClearAnimBinding();
        obj->SetJObjPositionVec(&pos);
        obj->SetJObjScaleVec(scale);
        obj->SetRotationQuat(rot[0], rot[1], rot[2]);
    }
    obj->SetColorRGBA(0, color[0], color[1], color[2], color[3]);
    obj->ClearJObjFlagsAll(0x800);
    obj->SetJObjFlagsAll(renderFlags);
    if (uvMtxValid == 1) {
        HSD_TObjSetUVMtx(uvMtx);
    }
    obj->SetAnimLoop(animFrame, 0, 1.0f, 0.0f, 0.0f);
    obj = model->GetInstance();
    if (joint == 0) {
        obj->RenderJObjTree(7);
    } else {
        obj->RenderJObjEx(joint, 7);
    }
    HSD_TObjSetUVMtx(0);
}

void cLNormal3DWrap_Slot::AdvanceAnimFrame() {
    animFrame += animSpeed;
}

void cLNormal3DWrap_Slot::GetPosition(float *out) {
    if (matrixSource == 0) {
        out[0] = pos.x;
        out[1] = pos.y;
        out[2] = pos.z;
    } else {
        HSD_MtxGetTranslate(matrixSource, out);
    }
}

void cLNormal3DWrap_Slot::SetPosition(float x, float y, float z) {
    pos.x = x;
    pos.y = y;
    pos.z = z;
}

void cLNormal3DWrap_Slot::SetScale(float x, float y, float z) {
    scale[0] = x;
    scale[1] = y;
    scale[2] = z;
}

void cLNormal3DWrap_Slot::SetRotation(float x, float y, float z) {
    rot[0] = x;
    rot[1] = y;
    rot[2] = z;
}

void cLNormal3DWrap_Slot::SetRotationZ(float z) {
    rot[2] = z;
}

void cLNormal3DWrap_Slot::SetRenderFlags(int flags) {
    renderFlags = flags;
}

void cLNormal3DWrap_Slot::AdvanceUVScrollWrapped(float du, float dv) {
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

void cLNormal3DWrap_Slot::SetColor(float r, float g, float b, float a) {
    color[0] = r;
    color[1] = g;
    color[2] = b;
    color[3] = a;
}

void cLNormal3DWrap_Slot::SetMatrixSource(float (*src)[4]) {
    matrixSource = src;
}

void cLNormal3DWrap_Slot::ClearMatrixSource() {
    matrixSource = 0;
}

void cLNormal3DWrap_Slot::SetAnimFrame(float frame) {
    animFrame = frame;
}

void cLNormal3DWrap_Slot::SetAnimSpeed(float speed) {
    animSpeed = speed;
}

void cLNormal3DWrap_Slot::ResolveJoint(const char *name) {
    joint = model->GetInstance()->ResolveJointByName(name);
}

cLNormal3DWrap_Slot::cLNormal3DWrap_Slot() {
    active = 0;
}

cLNormal3DWrap_Slot::~cLNormal3DWrap_Slot() {
    Deactivate();
}

static inline const char *EffectArchiveForHandle(int index) {
#ifndef __MWERKS__
    /* The final unused handle reads the zero following the 152 archive rows
     * in the GameCube image (g_dbgPaletteColors[0]). */
    if (index == 0x98) {
        return 0;
    }
#endif
    return g_effectModelTable[index].archive;
}

clNormal3DNodeManager::clNormal3DNodeManager() {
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

clNormal3DNodeManager::~clNormal3DNodeManager() {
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

cLNormal3DWrap_Slot *clNormal3DNodeManager::AcquireSlot(int index, unsigned char flags) {
    const char *archive;
    cLNormal3DWrap_Slot *slot;

    if (index < 0 || index >= 0x98) {
        return 0;
    }
    archive = g_effectModelTable[index].archive;
    if (this->m_handles[index]->GetInstance() != 0) {
        slot = this->PopFreeSlot();
        if (slot == 0) {
            return 0;
        }
        this->m_handles[index]->IncRefcount();
        slot->Activate(this->m_handles[index], index);
        return slot;
    }
    this->m_handles[index]->SetInstance(new clNormal3D(archive, flags));
    this->m_handles[index]->IncRefcount();
    slot = this->PopFreeSlot();
    slot->Activate(this->m_handles[index], index);
    return slot;
}

void clNormal3DNodeManager::ReleaseSlot(cLNormal3DWrap_Slot *slot) {
    if (slot != 0) {
        slot->model->GetArchive();
        slot->Deactivate();
        if (this->m_freeCount < 0x200) {
            this->m_freeList[this->m_freeCount] = slot;
            this->m_freeCount++;
        }
    }
}

extern "C" int cLNormal3DWrap_Mgr_GetPeakActiveCount()
{
    return g_normal3DWrapPeakCount;
}

/* fakematch (pragma): the members of the map's tree are instantiated at the
 * end of the unit, and the image has them built with automatic inlining
 * (__tree::destroy expands itself three levels deep, 0x3C8 bytes), while no
 * function of this file is inlined automatically (-inline noauto). How the
 * original build had both is not known. With `-inline deferred,auto` and no
 * pragma only the one-line members of ModelHandle are in the way: they are
 * expanded, where the image calls them (12-25; nothing else in the file
 * decides between auto and noauto); up to five compiled-out assertions in
 * each of them do not stop that (12-28). A ModelHandle.cpp of its own does not fit
 * either: its code lies between this file's functions and the map members.
 * Also possible (12-27): the default settings, not deferred, with the functions
 * in address order. ModelHandle's members then follow their callers and are
 * called, the map's members are expanded, and every function has the target's
 * code without a pragma. What is missing there: clNormal3DNodeManager's table
 * and names come behind its base's, unless something that stores the table (a
 * second constructor, dropped by the linker) stands before the destructor.
 * natural: no pragma. */
#pragma auto_inline on
