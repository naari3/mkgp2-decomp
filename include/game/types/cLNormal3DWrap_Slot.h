#ifndef GAME_TYPES_CLNORMAL3DWRAP_SLOT_H
#define GAME_TYPES_CLNORMAL3DWRAP_SLOT_H

#include "game/types/MtxTypes.h"
#include "game/types/Vec.h"

struct clNormal3D;
struct HSD_JObj;

extern "C" {
#include "game/types/mtx_fns.h"
extern int g_normal3DWrapActiveCount; /* active slot count */
extern int g_normal3DWrapPeakCount; /* peak active slot count */
}

/* cLNormal3DWrap.cpp: a shared, reference counted model and the slots that
 * draw it, each with its own place, colour and animation frame. */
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


class cLNormal3DWrap_Slot {
public:
    cLNormal3DWrap_Slot();
    ~cLNormal3DWrap_Slot();
    void Render();
    void AdvanceAnimFrame();
    void GetPosition(float *out);
    void SetPosition(float x, float y, float z);
    void SetScale(float x, float y, float z);
    void SetRotation(float x, float y, float z);
    void SetRotationZ(float z);
    void SetRenderFlags(int flags);
    void AdvanceUVScrollWrapped(float du, float dv);
    void SetColor(float r, float g, float b, float a);
    void SetMatrixSource(float (*src)[4]);
    void ClearMatrixSource();
    void SetAnimFrame(float frame);
    void SetAnimSpeed(float speed);
    void ResolveJoint(const char *name);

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
        for (int k = 0; k < 4; k++) color[k] = 1.0f;
        pos.x = 0.0f;
        pos.y = 0.0f;
        pos.z = 0.0f;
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
    Vec pos;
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

#endif /* GAME_TYPES_CLNORMAL3DWRAP_SLOT_H */
