// WIP for game/KartController_Update.cpp. The private KCMatrix definition below is expanded for this draft.
#ifndef KART_CONTROLLER_UPDATE_PRIVATE_H
#define KART_CONTROLLER_UPDATE_PRIVATE_H
#include "game/AIKartInitPrivate.h"
extern "C" {
extern const float lbl_806DA388, lbl_806DA38C, lbl_806DA390;
extern const float lbl_806DA394, lbl_806DA3B8, lbl_806DA3BC;
}
struct KCVec { float x,y,z; };
struct KCMatrix {
    float m[4][4];
    KCMatrix() {
        m[3][3]=m[2][2]=m[1][1]=m[0][0]=0.0f;
        m[1][3]=m[1][2]=m[1][0]=m[0][3]=m[0][2]=m[0][1]=0.0f;
        m[3][2]=m[3][1]=m[3][0]=m[2][3]=m[2][1]=m[2][0]=0.0f;
        m[0][0]=m[1][1]=m[2][2]=m[3][3]=lbl_806DA390;
    }
    void setTranslation(const AIPosition &position) {
        float z=position.z, y=position.y, x=position.x;
        m[3][0]=x; m[3][1]=y; m[3][2]=z;
    }
    KCMatrix &operator*=(const KCMatrix &b) {
        float out[16];
        const float *row=&m[0][0];
        const float *column;
        float *output=out;
        const float *right=&b.m[0][0];
        int n=0;
        for (int i=0; i<4; ++i) {
            column=right;
            for(int j=0;j<4;++j,++column) {
                float v=row[0]*column[0];
                v+=row[1]*column[4];
                v+=row[2]*column[8];
                v+=row[3]*column[12];
                output[n+j]=v;
            }
            row+=4;
            n+=4;
        }
        for(int i=0;i<16;++i) (&m[0][0])[i]=out[i];
        return *this;
    }

    // The final multiplication consumes the retained matrix row cursor.
    KCMatrix &multiplyRows(const KCMatrix &b, const float *&row) {
        float out[16];
        const float *column;
        float *output=out;
        const float *right=&b.m[0][0];
        int n=0;
        for (int i=0; i<4; ++i) {
            column=right;
            for(int j=0;j<4;++j,++column) {
                float v=row[0]*column[0];
                v+=row[1]*column[4];
                v+=row[2]*column[8];
                v+=row[3]*column[12];
                output[n+j]=v;
            }
            row+=4;
            n+=4;
        }
        for(int i=0;i<16;++i) (&m[0][0])[i]=out[i];
        return *this;
    }
};
struct KCDispatch {
    virtual void s08(); virtual void s0c(); virtual void s10(); virtual void s14();
    virtual void s18(); virtual void s1c(); virtual void s20(); virtual void s24();
    virtual void s28(); virtual void s2c(); virtual void s30(); virtual void s34();
    virtual void collision(int);
};
extern "C" {
extern int g_cupId;
extern void *g_shadowAreaMgr;
unsigned char fn_801DF358(void *),fn_801DF318(void *),fn_801DEC5C(void *),fn_801DEC3C(void *);
float fn_801DF310(void *),fn_801DEC44(void *),fn_801DEC54(void *),fn_801DEC4C(void *);
int fn_801DF398(void *),fn_801DF308(void *),fn_801EC784(void *);
void PhysicsState_SetAccel(void *,int),PhysicsState_SetBrake(void *,int);
void PhysicsState_SetSpeedImmediate(void *,float,float),PhysicsState_AccelInterpolate(void *,float,float);
void PhysicsState_SetField90(void *,float),PhysicsState_SetField94(void *,float);
void PhysicsState_SetGrounded(void *,int),PhysicsState_SetFlag188(void *,int);
void *WarpDashMgr_GetInstance(int);
int WarpZone_FindContaining(void *,float,float,float);
#ifdef __MWERKS__
void WarpZone_CalcExitPosition(void *,int,float *,float *,float *,float *,float,float,float);
#else
/* The definition orders its int and float parameters differently; see docs/notes/port_abi.md. */
extern void WarpZone_CalcExitPosition(void *, int, float, float, float, float *, float *, float *, float *);
static inline void WarpZone_CalcExitPosition_Reordered(void *a0, int a1, float *a2, float *a3, float *a4, float *a5, float a6, float a7, float a8) { WarpZone_CalcExitPosition(a0, a1, a6, a7, a8, a2, a3, a4, a5); }
#define WarpZone_CalcExitPosition WarpZone_CalcExitPosition_Reordered
#endif
void PhysicsState_SetPosition(void *,AIPosition *),fn_801EC830(void *,float),fn_801ECA14(void *);
void RenderObj_ToggleLapSegment(void *,int),KartPhysics_UpdateSmoothing(void *);
void fn_801EC7B4(void *,int),fn_801DF008(void *,int),fn_801DF3B0(void *),fn_801DEC74(void *),fn_801ECB04(void *);
void ItemEffectBus_SnapshotAndFullReset(void *);
int PhysicsState_GetCollisionKartIdx(void *);
KCMatrix *fn_801DF3A8(void *),*fn_801DEC6C(void *),*PhysicsState_GetOrientMatrixPtr(void *),*fn_801DF3A0(void *);
AIPosition *PhysicsState_GetPositionPtr(void *);
void *KartDriver_GetKartRootMtx(void *),*KartDriver_GetJObjRootIfReady(void *);
void PSMTXMultVec(const void *,const void *,void *),PSVECAdd(const void *,const void *,void *),PSVECScale(const void *,void *,float);
float Object_GetJObjRotationZ(void *),Object_GetJObjRotationX(void *),PhysicsState_GetHeading(void *);
#ifdef __MWERKS__
void CollisionObject_SetPosAndBounds(void *,const void *,const void *,float,float,float);
#else
/* The definition orders its int and float parameters differently; see docs/notes/port_abi.md. */
extern void CollisionObject_SetPosAndBounds(void *, float, float, float, const void *, const void *);
static inline void CollisionObject_SetPosAndBounds_Reordered(void *a0, const void *a1, const void *a2, float a3, float a4, float a5) { CollisionObject_SetPosAndBounds(a0, a3, a4, a5, a1, a2); }
#define CollisionObject_SetPosAndBounds CollisionObject_SetPosAndBounds_Reordered
#endif
void PhysicsState_SetCollidedObject(void *,void *),Mtx4x4_TransposeTo4x3(const void *,void *);
float PhysicsState_GetSpeed(void *),PhysicsState_GetAngularVelocity(void *);
void RenderObj_ItemStateMachine_Timed(void *,int,float,float);
void TornadoEffect_SetScalePairB0BC(void *,float,float),TornadoEffect_SetColorPairC8CC(void *,int,int);
unsigned char Terrain_GetGroundHeightWithPenetration(const void *,float *,void *,int *,float);
void TornadoEffect_SetMatrixRow0_5c(void *,float,float,float),TornadoEffect_SetMatrix1c(void *,const void *),TornadoEffect_Tick(void *,int);
unsigned char ShadowAreaMgr_QueryPoint(void *,float,float,float);
void TornadoEffect_TriggerField140(void *),AI_UpdateItemEffects(AIKart *),ItemEffectBus_TickTornadoCooldown(void *);
void *GetEnemyParam();
unsigned char fn_801DE6E0(void *);
int fn_801EC700(void *),fn_801EC698(void *);
void OverlayText(int,int,void *,const char *,...);
}
#endif

#pragma use_lmw_stmw on
#pragma force_active on
extern "C" {
// Shared AI tuning curves, followed by kart bounds and attachment offsets.
static const float KartController_Update_rodata_803BD320[255] = {
    1.0f, 0.7f, 0.9f, 0.0f, 0.0f, 500.0f, 66.6666718f,
    1000.0f, 66.6666718f, 2000.0f, 66.6666718f, 3000.0f, 66.6666718f, 4000.0f,
    66.6666718f, 5000.0f, 66.6666718f, 0.0f, 0.0f, 500.0f, 66.6666718f,
    1000.0f, 66.6666718f, 2000.0f, 66.6666718f, 3000.0f, 66.6666718f, 4000.0f,
    66.6666718f, 5000.0f, 66.6666718f, 0.0f, 0.0f, 500.0f, 66.6666718f,
    1000.0f, 66.6666718f, 2000.0f, 66.6666718f, 3000.0f, 66.6666718f, 4000.0f,
    66.6666718f, 5000.0f, 66.6666718f, 0.0f, 0.0f, 500.0f, 66.6666718f,
    1000.0f, 66.6666718f, 2000.0f, 66.6666718f, 3000.0f, 66.6666718f, 4000.0f,
    66.6666718f, 5000.0f, 66.6666718f, 0.0f, 0.0f, 500.0f, 66.6666718f,
    1000.0f, 66.6666718f, 2000.0f, 66.6666718f, 3000.0f, 66.6666718f, 4000.0f,
    66.6666718f, 5000.0f, 66.6666718f, 0.0f, 0.0f, 500.0f, 66.6666718f,
    1000.0f, 66.6666718f, 2000.0f, 66.6666718f, 3000.0f, 66.6666718f, 4000.0f,
    66.6666718f, 5000.0f, 66.6666718f, 0.0f, 0.0f, 500.0f, 66.6666718f,
    1000.0f, 66.6666718f, 2000.0f, 66.6666718f, 3000.0f, 66.6666718f, 4000.0f,
    66.6666718f, 5000.0f, 66.6666718f, 0.0f, 0.0f, 500.0f, 66.6666718f,
    1000.0f, 66.6666718f, 2000.0f, 66.6666718f, 3000.0f, 66.6666718f, 4000.0f,
    66.6666718f, 5000.0f, 66.6666718f, 0.0f, 0.0f, 500.0f, 66.6666718f,
    1000.0f, 66.6666718f, 2000.0f, 66.6666718f, 3000.0f, 66.6666718f, 4000.0f,
    66.6666718f, 5000.0f, 66.6666718f, 0.0f, 0.0f, 500.0f, 66.6666718f,
    1000.0f, 66.6666718f, 2000.0f, 66.6666718f, 3000.0f, 66.6666718f, 4000.0f,
    66.6666718f, 5000.0f, 66.6666718f, 0.0f, 0.0f, 500.0f, 66.6666718f,
    1000.0f, 66.6666718f, 2000.0f, 66.6666718f, 3000.0f, 66.6666718f, 4000.0f,
    66.6666718f, 5000.0f, 66.6666718f, 0.0f, 0.0f, 500.0f, 66.6666718f,
    1000.0f, 66.6666718f, 2000.0f, 66.6666718f, 3000.0f, 66.6666718f, 4000.0f,
    66.6666718f, 5000.0f, 66.6666718f, 0.0f, 0.0f, 500.0f, 83.3333359f,
    1000.0f, 83.3333359f, 2000.0f, 83.3333359f, 3000.0f, 83.3333359f, 4000.0f,
    83.3333359f, 5000.0f, 83.3333359f, 0.0f, 0.0f, 500.0f, 83.3333359f,
    1000.0f, 83.3333359f, 2000.0f, 83.3333359f, 3000.0f, 83.3333359f, 4000.0f,
    83.3333359f, 5000.0f, 83.3333359f, 0.0f, 0.0f, 500.0f, 83.3333359f,
    1000.0f, 83.3333359f, 2000.0f, 83.3333359f, 3000.0f, 83.3333359f, 4000.0f,
    83.3333359f, 5000.0f, 83.3333359f, 0.0f, 0.0f, 500.0f, 83.3333359f,
    1000.0f, 83.3333359f, 2000.0f, 83.3333359f, 3000.0f, 83.3333359f, 4000.0f,
    83.3333359f, 5000.0f, 83.3333359f, 0.0f, 0.0f, 500.0f, 83.3333359f,
    1000.0f, 83.3333359f, 2000.0f, 83.3333359f, 3000.0f, 83.3333359f, 4000.0f,
    83.3333359f, 5000.0f, 83.3333359f, 0.0f, 0.0f, 500.0f, 83.3333359f,
    1000.0f, 83.3333359f, 2000.0f, 83.3333359f, 3000.0f, 83.3333359f, 4000.0f,
    83.3333359f, 5000.0f, 83.3333359f,
};
static const KCVec lbl_803BD71C = {9.6f, 9.6f, 12.0f};
static const KCVec lbl_803BD728[4] = {
    {7.20000029f, 0.0f, 9.6f},
    {-7.20000029f, 0.0f, 9.6f},
    {7.20000029f, 0.0f, -9.6f},
    {-7.20000029f, 0.0f, -9.6f},
};
static const KCVec lbl_803BD758 = {0.0f, 4.8f, 2.4f};
static const KCVec lbl_803BD764 = {0.0f, 12.0f, 0.0f};
#include "game/types/shared_data.h"
SHARED_STATIC const int KartController_Update_rodata_803BD770[3] = {73,43,62};
SHARED_STATIC const char lbl_803BD77C[13] = "clEnemyThink";
SHARED_STATIC const char lbl_803BD78C[19] = "clItemBoxResponder";
static const char lbl_803BD7A0[38] = "GRID %d: speed %6.2f(km/h) line %d-%d";
}
#pragma force_active reset

#pragma inline_max_size(10000)
#pragma inline_max_total_size(100000)
static inline void TransformOffset(const KCMatrix *matrix, KCVec *offset) {
    float mtx[12];
    Mtx4x4_TransposeTo4x3(matrix,mtx);
    PSMTXMultVec(mtx,offset,offset);
}
static inline void *UpdateTerrainColors(AIKart *self, const KCMatrix &mat, KCVec &left, KCVec &right, KCVec &normal, float &ground, int &color) {
    void *tornado=self->tornado.p;
    TornadoEffect_SetScalePairB0BC(tornado,lbl_806DA388,lbl_806DA390);
    int c0,c1; // Inline locals permit the shared zero to coalesce.
    c0=0; c1=0;
    const KCVec *coords=lbl_803BD728;
    const KCMatrix &matrix=mat;
    const KCVec &a=coords[3], &b=coords[2];

    float ay, m10, m11, by, m12, ax, m00, m01, m02;
    float bx, az, m20, bz, m21, m22, m30, m31, m32;
    ay=a.y;
    m10=matrix.m[1][0];
    m11=matrix.m[1][1];
    by=b.y;
    m12=matrix.m[1][2];
    ax=a.x;
    m00=matrix.m[0][0];
    m01=matrix.m[0][1];
    m02=matrix.m[0][2];
    bx=b.x;
    az=a.z;
    m20=matrix.m[2][0];
    bz=b.z;
    m21=matrix.m[2][1];
    m22=matrix.m[2][2];
    m30=matrix.m[3][0];
    m31=matrix.m[3][1];
    m32=matrix.m[3][2];
    float lx=ay*m10;
    float ly=ay*m11;
    float lz=ay*m12;
    float rx=by*m10;
    float ry=by*m11;
    float rz=by*m12;
    lx+=m00*ax;
    ly+=m01*ax;
    lz+=ax*m02;
    rx+=m00*bx;
    ry+=m01*bx;
    rz+=bx*m02;
    lx+=az*m20;
    ly+=az*m21;
    lz+=az*m22;
    rx+=bz*m20;
    ry+=bz*m21;
    rz+=bz*m22;
    left.x=m30+lx;
    left.y=m31+ly;
    left.z=m32+lz;
    right.x=m30+rx;
    right.y=m31+ry;
    right.z=m32+rz;

    if(Terrain_GetGroundHeightWithPenetration(&left,&ground,&normal,&color,lbl_806DA394)) c0=color;
    if(Terrain_GetGroundHeightWithPenetration(&right,&ground,&normal,&color,lbl_806DA394)) c1=color;
    TornadoEffect_SetColorPairC8CC(tornado,c0,c1);
    return tornado;
}
extern "C" void KartController_Update(AIKart *self) {
    if (!self->path) return;
    self->previous.x=self->position.x;
    self->previous.y=self->position.y;
    self->previous.z=self->position.z;
    if (fn_801DF358(self->steering.p)) PhysicsState_SetAccel(self->run.p,0);
    else PhysicsState_SetAccel(self->run.p,1);
    if (fn_801DF318(self->steering.p)) PhysicsState_SetBrake(self->run.p,0);
    else PhysicsState_SetBrake(self->run.p,1);
    void *aux=self->aux.p;
    float steeringScale=fn_801DF310(self->steering.p);
    float auxScale=fn_801DEC44(aux);
    float scale=auxScale*steeringScale;
    if(scale<lbl_806DA390) PhysicsState_SetSpeedImmediate(self->run.p,self->f90*scale,self->f8c*scale);
    else PhysicsState_AccelInterpolate(self->run.p,self->f90*scale,self->f8c*scale);
    void *physics=self->run.p;
    PhysicsState_SetField90(physics,fn_801DEC54(self->aux.p));
    physics=self->run.p;
    PhysicsState_SetField94(physics,fn_801DEC4C(self->aux.p));
    int grounded=0;
    if(fn_801DF398(self->steering.p)==0 && !fn_801DEC5C(self->aux.p)) grounded=1;
    PhysicsState_SetGrounded(self->run.p,grounded);
    PhysicsState_SetFlag188(self->run.p,0);
    void *warp=WarpDashMgr_GetInstance(0);
    int zone=WarpZone_FindContaining(warp,self->position.x,self->position.y,self->position.z);
    if ((zone!=-1 && g_cupId==7) || zone==*(int *)((char *)self->driver.p+0x24c)) {
        AIPosition exit;
        float angle;
        WarpZone_CalcExitPosition(warp,zone,&exit.x,&exit.y,&exit.z,&angle,self->position.x,self->position.y,self->position.z);
        PhysicsState_SetPosition(self->run.p,&exit);
        fn_801EC830(self->run.p,angle);
        fn_801ECA14(self->run.p);
        RenderObj_ToggleLapSegment(self->driver.p,-1);
        PhysicsState_SetFlag188(self->run.p,1);
    }
    KartPhysics_UpdateSmoothing(self->run.p);
    physics=self->run.p;
    fn_801EC7B4(physics,fn_801DF308(self->steering.p));
    void *steering=self->steering.p;
    fn_801DF008(steering,fn_801EC784(self->run.p));
    fn_801DF3B0(self->steering.p);
    fn_801DEC74(self->aux.p);
    if(fn_801DEC3C(self->aux.p)) fn_801ECB04(self->run.p);
    void *bus=*(void **)((char *)self->driver.p+0x304);
    ItemEffectBus_SnapshotAndFullReset(bus);
    ((KCDispatch *)self)->collision(PhysicsState_GetCollisionKartIdx(self->run.p));
    KCMatrix mat;
    const float *baseRow=&mat.m[0][0];
    {
        KCMatrix *rhs = fn_801DF3A8(self->steering.p);
        const float *row = baseRow;
        mat.multiplyRows(*rhs, row);
    }
    {
        KCMatrix *rhs = fn_801DEC6C(self->aux.p);
        const float *row = baseRow;
        mat.multiplyRows(*rhs, row);
    }
    {
        KCMatrix *rhs = PhysicsState_GetOrientMatrixPtr(self->run.p);
        const float *row = baseRow;
        mat.multiplyRows(*rhs, row);
    }
    AIPosition *pos=PhysicsState_GetPositionPtr(self->run.p);
    self->position.x=pos->x; self->position.y=pos->y; self->position.z=pos->z;
    mat.setTranslation(self->position);
    mat.multiplyRows(*fn_801DF3A0(self->steering.p),baseRow);
    KCMatrix scaled;
    scaled.m[2][2]=scaled.m[1][1]=scaled.m[0][0]=lbl_806DA3B8;
    scaled *= mat;
    mat=scaled;
    KCVec rotation,bounds,center,velocity;
    float dx=self->position.x-self->previous.x;
    velocity.x=dx*lbl_806DA38C;
    float dy=self->position.y-self->previous.y;
    velocity.y=dy*lbl_806DA38C;
    float dz=self->position.z-self->previous.z;
    velocity.z=dz*lbl_806DA38C;
    PSMTXMultVec(KartDriver_GetKartRootMtx(self->driver.p),&lbl_803BD758,&center);
    PSVECAdd(&center,&velocity,&center);
    bounds=lbl_803BD71C;
    PSVECScale(&bounds,&bounds,self->fa4);
    float z=Object_GetJObjRotationZ(KartDriver_GetJObjRootIfReady(self->driver.p));
    float heading=PhysicsState_GetHeading(self->run.p);
    rotation.x=Object_GetJObjRotationX(KartDriver_GetJObjRootIfReady(self->driver.p));
    rotation.y=heading; rotation.z=z;
    CollisionObject_SetPosAndBounds(self->extra.p,&center,&rotation,bounds.x,bounds.y,bounds.z);
    PhysicsState_SetCollidedObject(self->run.p,self->extra.p);
    Mtx4x4_TransposeTo4x3(&mat,self->matrix);
    float speed=PhysicsState_GetSpeed(self->run.p);
    float angular=PhysicsState_GetAngularVelocity(self->run.p);
    RenderObj_ItemStateMachine_Timed(self->driver.p,0,angular,speed);
    KCVec offset,normal,right,left;
    float ground;
    int color;
    void *tornado=UpdateTerrainColors(self,mat,left,right,normal,ground,color);
    const KCVec *offsetData=&lbl_803BD764;
    offset.x=offsetData->x; offset.y=offsetData->y; offset.z=offsetData->z;
    TransformOffset(&mat,&offset);
    TornadoEffect_SetMatrixRow0_5c(tornado,offset.x,offset.y,offset.z);
    TornadoEffect_SetMatrix1c(tornado,&mat);
    TornadoEffect_Tick(self->tornado.p,6);
    if(ShadowAreaMgr_QueryPoint(g_shadowAreaMgr,mat.m[3][0],mat.m[3][1],mat.m[3][2])==1) TornadoEffect_TriggerField140(self->tornado.p);
    AI_UpdateItemEffects(self);
    ItemEffectBus_TickTornadoCooldown(bus);
    if(fn_801DE6E0(GetEnemyParam())) {
        void *pathpos=(char *)self->kartId+0x14;
        float s=PhysicsState_GetSpeed(self->run.p)/lbl_806DA3BC/lbl_806DA394;
        int a=fn_801EC700(self->run.p);
        int b=fn_801EC698(self->run.p);
        OverlayText(1,1,pathpos,lbl_803BD7A0,self->kartId,a,b,s);
    }
}
#pragma use_lmw_stmw reset
