#ifndef GAME_TYPES_CLCGAMEDEMODN_H
#define GAME_TYPES_CLCGAMEDEMODN_H

#include "game/types/clCGameDemo.h"

struct clACamera;
struct clNormal3D;
struct DemoDriver;
struct DemoTornado;
struct HSD_JObj;
typedef float Mtx[3][4];

extern "C" void PtrVec_InsertFill(void *v, void *pos, int n, const void *val);

template <class T> struct PtrVecData {
    int cap;
    int count;
    T *data;
    PtrVecData() : cap(0), count(0), data(0) {}
    ~PtrVecData() {
        if (data) {
            operator delete(data);
        }
    }
};

template <class T> struct PtrVecBase : PtrVecData<T> {
    PtrVecBase() {}
    ~PtrVecBase() {}
};

template <class T> struct PtrVec : PtrVecBase<T> {
    PtrVec() {}
    ~PtrVec() {}
    T *begin() { return this->data; }
    T *end() { return this->data + this->count; }
    void push_back(const T &v) { PtrVec_InsertFill(this, end(), 1, &v); }
};

/* The stadium effects the demo runs (sizes only; defined in clDNFlash.cpp,
 * clDNLensflare.cpp, clDNStartCamera.cpp). Their base is clMapEffectParts,
 * seen here without its inline destructor so the unit emits no copy. */
struct DemoObj {
    virtual ~DemoObj();
    virtual void Update();
    virtual void Draw();
};

/* The DN challenge cup's opening demo (clCGameDemoDN.cpp). */
struct clCGameDemoDN : clCGameDemo {
    unsigned char first;
    float time;
    clACamera *scene;
    int drawHandle;
    clNormal3D *normal;
    DemoDriver *driver;
    DemoTornado *tornado;
    Mtx matrix;
    HSD_JObj *joint;
    PtrVec<DemoObj *> objs;
    PtrVec<clNormal3D *> models;
    clCGameDemoDN();
    virtual int Update();
    virtual void Draw();
    virtual ~clCGameDemoDN();
};

#endif /* GAME_TYPES_CLCGAMEDEMODN_H */
