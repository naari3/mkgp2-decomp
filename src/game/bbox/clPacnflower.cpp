#include "game/types/clPacnflower.h"
extern "C" {
extern int g_cupId;
void DebugPrintf(const char *, ...);
void clNormal3D_SetScale(clNormal3D *, float, int, float, float, float);
void *AllocArray(unsigned long);
}
/* This TU owns its rodata pool (0x803776C8..0x80377BC0); the ctor reaches
 * it through the section anchor, which is what puts the pool `lis` ahead of
 * the vtable stores. */
extern "C" {
#include "game/speed_curves.h"
}
extern "C" const char kPacnflowerModelFile[0x13] = "MRA_pacnflower.dat";
extern "C" const Vec sPacnflowerPos[2] = {{1864.099f, -209.300003f, -4210.87012f}, {1405.80701f, -209.300003f, -3928.46997f}};
extern "C" const char kPacnModelFile[0xD] = "DKA_pacn.dat";
extern "C" const float sPacnflowerRot[2] = {0.0f, 3.1415927f};
extern "C" const Vec sPacnPos[5] = {
    {41.6474991f, 125.972099f, -2110.48999f},
    {342.098785f, 127.375999f, -2234.55005f},
    {794.155518f, 123.944504f, -2113.59009f},
    {525.346313f, -0.310600013f, -1843.51001f},
    {205.288696f, 1.63339996f, -1755.08997f},
};
extern "C" const float sPacnRot[5] = {0.620000303f, 0.0699999258f, -0.609999597f, 2.82318544f, -2.21998906f};
/* The two model files the ctor picks from by cup (.sdata). */
extern "C" void *g_pacnflowerModelName = (void *)kPacnflowerModelFile;
extern "C" void *g_pacnModelName = (void *)kPacnModelFile;


extern "C" {
extern char __vt__12clPacnflower[];
extern char __vt__16clMapEffectParts[];
void Object_DtorWithGXSync(void *obj, int flag);
void MemoryManager_Free(void *p);
void MemoryManager_TimedFree(void *p);
}

clPacnflower::clPacnflower() {
    void *resource;
    DebugPrintf(" CreateMapEffect : clPacnflower\n");
    model = 0;
    radius = 0.0f;
    yoff = 0.0f;
    frames = 0;
    count = 0;
    pos = 0;
    rot = 0;
    resource = 0;
    switch (g_cupId) {
    case 1:
        resource = g_pacnflowerModelName;
        pos = (Vec *)sPacnflowerPos;
        rot = (float *)sPacnflowerRot;
        count = 2;
        radius = 90.0f;
        yoff = 45.0f;
        break;
    case 2:
        resource = g_pacnModelName;
        pos = (Vec *)sPacnPos;
        rot = (float *)sPacnRot;
        count = 5;
        radius = 90.0f;
        yoff = 45.0f;
        break;
    case 3: /* no sound props on this course */
        break;
    }
    if (!resource || !pos || !rot || count == 0) return;
    model = new clNormal3D((const char *)resource,0);
    clNormal3D_SetScale(model,0.0f,0,1.0f,0.0f,0.0f);
    frames = (ObjViewFrame *)AllocArray(count * sizeof(ObjViewFrame));
    for (int i=0; i<count; i++) {
        frames[i].active = 0;
        frames[i].time = 0.0f;
    }
}

clPacnflower::~clPacnflower() {
    if (model != 0) {
        delete model;
    }
    if (frames != 0) {
        MemoryManager_Free(frames);
    }
    DebugPrintf(" DeleteMapEffect : clPacnflower\n");
}

extern "C" {

extern unsigned char SoundMgr_IsActive(int);
extern unsigned char SoundMgr_PlaySE(int);
extern void SoundMgr_SetPosNearest(int, Vec *, int);
extern void *GetKartSlotKartVariant(int);
extern float *KartDriver_GetKartRootMtx(void *);
extern void Vec3_Subtract(Vec *, Vec *, Vec *);
extern float PSVECSquareMag(Vec *);
extern unsigned char SoundMgr_IsReady(int);
extern unsigned char SoundMgr_Calc3DParams(int, Vec *, unsigned char *, unsigned char *, unsigned char *);
extern void SoundMgr_SetVolume(int, unsigned char);
extern void SoundMgr_SetPan(int, unsigned char);
extern void SoundMgr_SetSurround(int, unsigned char);
}
static inline float AdvanceFrameTime(ObjViewFrame *frame, float step) {
    step = frame->time + step;
    frame->time = step;
    return step;
}
void clPacnflower::Update() {
    unsigned int triggered;
    int i;
    if (count == 0) return;
    if (!SoundMgr_IsActive(40)) SoundMgr_PlaySE(40);
    SoundMgr_SetPosNearest(40, pos, count);
    triggered = 0;
    for (i=0; i<count; i++) {
        ObjViewFrame *f = &frames[i];
        void *kart;
        int j;
        if (f->active == 0) {
            float time = AdvanceFrameTime(f, 1.0f);
            if (time > 44.0f) f->time = 0.0f;
        } else {
            float time = AdvanceFrameTime(f, 1.0f);
            if (time > 90.0f) { f->time = 0.0f; f->active = 0; }
        }
        for (j=0; j<8; j++) {
            kart = GetKartSlotKartVariant(j);
            if (kart) {
                Vec p;
                p.x = KartDriver_GetKartRootMtx(kart)[3];
                p.y = KartDriver_GetKartRootMtx(kart)[7];
                p.z = KartDriver_GetKartRootMtx(kart)[11];
                Vec3_Subtract(&p, &pos[i], &p);
                if (PSVECSquareMag(&p) < 90000.0f) {
                    if (f->active == 0) {
                        f->active = 1;
                        triggered |= 1 << i;
                        f->time = 45.0f;
                    }
                    break;
                }
            }
        }
    }
    if (triggered && SoundMgr_IsReady(41)) {
        unsigned char best=0, pan, pitch;
        int k;
        for (k=0; k<count; k++) {
            if (triggered & (1 << k)) {
                unsigned char volume, p, q;
                if (SoundMgr_Calc3DParams(41, &pos[k], &volume, &p, &q) && volume > best) {
                    pan=p; best=volume; pitch=q;
                }
            }
        }
        if (best && SoundMgr_PlaySE(41)) {
            SoundMgr_SetVolume(41,best); SoundMgr_SetPan(41,pan); SoundMgr_SetSurround(41,pitch);
        }
    }
}

extern "C" {
extern unsigned char Cull_SphereVisible(Vec *p, float radius);
extern void Object_SetField8_AndDirty(void *model, float v);
extern void clNormal3D_Exec(void *model);
extern void Object_SetJObjPositionVec(void *model, Vec *p);
extern void Object_SetJObjRotationY(void *model, float r);
extern void Object_RenderJObjTree(void *model, int mask);

}
void clPacnflower::Draw() {
    int i;
    Vec p;
    if (count == 0) {
        return;
    }
    for (i = 0; i < count; i++) {
        Vec *src = &pos[i];
        p.x = src->x;
        p.y = src->y;
        p.z = src->z;
        p.y = p.y + yoff;
        if (Cull_SphereVisible(&p, radius)) {
            Object_SetField8_AndDirty(model, frames[i].time);
            clNormal3D_Exec(model);
            Object_SetJObjPositionVec(model, &pos[i]);
            Object_SetJObjRotationY(model, rot[i]);
            Object_RenderJObjTree(model, 7);
        }
    }
}

