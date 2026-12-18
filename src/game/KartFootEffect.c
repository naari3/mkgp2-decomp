#include "game/types/DrawEffect.h"
#include "game/types/Vec.h"

/* Actor is opaque in Ghidra; named accessors document the observed layout. */
const float KartFootEffect_Tick_rodata_80329908[255] = {
    1.0f, 0.7f, 0.9f, 0.0f, 0.0f, 5e+02f, 66.66667f, 1e+03f,
    66.66667f, 2e+03f, 66.66667f, 3e+03f, 66.66667f, 4e+03f, 66.66667f, 5e+03f,
    66.66667f, 0.0f, 0.0f, 5e+02f, 66.66667f, 1e+03f, 66.66667f, 2e+03f,
    66.66667f, 3e+03f, 66.66667f, 4e+03f, 66.66667f, 5e+03f, 66.66667f, 0.0f,
    0.0f, 5e+02f, 66.66667f, 1e+03f, 66.66667f, 2e+03f, 66.66667f, 3e+03f,
    66.66667f, 4e+03f, 66.66667f, 5e+03f, 66.66667f, 0.0f, 0.0f, 5e+02f,
    66.66667f, 1e+03f, 66.66667f, 2e+03f, 66.66667f, 3e+03f, 66.66667f, 4e+03f,
    66.66667f, 5e+03f, 66.66667f, 0.0f, 0.0f, 5e+02f, 66.66667f, 1e+03f,
    66.66667f, 2e+03f, 66.66667f, 3e+03f, 66.66667f, 4e+03f, 66.66667f, 5e+03f,
    66.66667f, 0.0f, 0.0f, 5e+02f, 66.66667f, 1e+03f, 66.66667f, 2e+03f,
    66.66667f, 3e+03f, 66.66667f, 4e+03f, 66.66667f, 5e+03f, 66.66667f, 0.0f,
    0.0f, 5e+02f, 66.66667f, 1e+03f, 66.66667f, 2e+03f, 66.66667f, 3e+03f,
    66.66667f, 4e+03f, 66.66667f, 5e+03f, 66.66667f, 0.0f, 0.0f, 5e+02f,
    66.66667f, 1e+03f, 66.66667f, 2e+03f, 66.66667f, 3e+03f, 66.66667f, 4e+03f,
    66.66667f, 5e+03f, 66.66667f, 0.0f, 0.0f, 5e+02f, 66.66667f, 1e+03f,
    66.66667f, 2e+03f, 66.66667f, 3e+03f, 66.66667f, 4e+03f, 66.66667f, 5e+03f,
    66.66667f, 0.0f, 0.0f, 5e+02f, 66.66667f, 1e+03f, 66.66667f, 2e+03f,
    66.66667f, 3e+03f, 66.66667f, 4e+03f, 66.66667f, 5e+03f, 66.66667f, 0.0f,
    0.0f, 5e+02f, 66.66667f, 1e+03f, 66.66667f, 2e+03f, 66.66667f, 3e+03f,
    66.66667f, 4e+03f, 66.66667f, 5e+03f, 66.66667f, 0.0f, 0.0f, 5e+02f,
    66.66667f, 1e+03f, 66.66667f, 2e+03f, 66.66667f, 3e+03f, 66.66667f, 4e+03f,
    66.66667f, 5e+03f, 66.66667f, 0.0f, 0.0f, 5e+02f, 83.333336f, 1e+03f,
    83.333336f, 2e+03f, 83.333336f, 3e+03f, 83.333336f, 4e+03f, 83.333336f, 5e+03f,
    83.333336f, 0.0f, 0.0f, 5e+02f, 83.333336f, 1e+03f, 83.333336f, 2e+03f,
    83.333336f, 3e+03f, 83.333336f, 4e+03f, 83.333336f, 5e+03f, 83.333336f, 0.0f,
    0.0f, 5e+02f, 83.333336f, 1e+03f, 83.333336f, 2e+03f, 83.333336f, 3e+03f,
    83.333336f, 4e+03f, 83.333336f, 5e+03f, 83.333336f, 0.0f, 0.0f, 5e+02f,
    83.333336f, 1e+03f, 83.333336f, 2e+03f, 83.333336f, 3e+03f, 83.333336f, 4e+03f,
    83.333336f, 5e+03f, 83.333336f, 0.0f, 0.0f, 5e+02f, 83.333336f, 1e+03f,
    83.333336f, 2e+03f, 83.333336f, 3e+03f, 83.333336f, 4e+03f, 83.333336f, 5e+03f,
    83.333336f, 0.0f, 0.0f, 5e+02f, 83.333336f, 1e+03f, 83.333336f, 2e+03f,
    83.333336f, 3e+03f, 83.333336f, 4e+03f, 83.333336f, 5e+03f, 83.333336f
};
static const float footKeys[5][9] = {
    {1.0f, 5.0f, 7.0f, 0.5f, 1.0f, 1.0f, 1.0f, 1.0f, 0.0f},
    {1.0f, 5.0f, 8.0f, 0.5f, 1.2f, 1.2f, 1.0f, 1.0f, 0.0f},
    {1.0f, 6.0f, 1e+01f, 0.3f, 0.96f, 1.5f, 1.0f, 1.0f, 0.0f},
    {1.0f, 6.0f, 1e+01f, 0.1f, 0.6f, 1.0f, 1.0f, 1.0f, 0.0f},
    {1.0f, 8.0f, 11.0f, 0.1f, 0.87f, 1.2f, 1.0f, 1.0f, 0.0f}
};
const unsigned char KartFootEffect_Spawn_rodata_80329DB8[3][3][3] = {{{0x1F, 0x22, 0x00}, {0x23, 0x00, 0x00}, {0x00, 0x00, 0x00}}, {{0x20, 0x22, 0x00}, {0x23, 0x23, 0x00}, {0x24, 0x00, 0x00}}, {{0x21, 0x22, 0x00}, {0x23, 0x23, 0x23}, {0x24, 0x24, 0x00}}};
static const unsigned char footKeyIdx[3][3][3] = {{{0x00, 0x00, 0x00}, {0x02, 0x00, 0x00}, {0x00, 0x00, 0x00}}, {{0x01, 0x01, 0x00}, {0x02, 0x02, 0x00}, {0x03, 0x00, 0x00}}, {{0x01, 0x01, 0x00}, {0x02, 0x02, 0x02}, {0x04, 0x04, 0x00}}};
static const float footRoleScale[3] = {0.0f, 2e+01f, 1e+02f};
static const float footBase[3][3] = {{0.0f, 0.0f, 0.0f}, {0.0f, 3.0f, 5.0f}, {0.0f, 4.0f, 0.0f}};
#include "game/types/CameraView.h"
extern CameraView g_drawEffectCamera;
extern const float lbl_806D5168,lbl_806D516C,lbl_806D5170,lbl_806D5174,lbl_806D5178;
extern const float lbl_806D517C,lbl_806D5180,lbl_806D5184,lbl_806D5188,lbl_806D518C;
extern const float lbl_806D5190,lbl_806D5194,lbl_806D5198;
extern void *KartDriver_GetKartRootMtx(void *);
extern void Mtx44_GetTranslation_RowMajor(Vec *,void *);
extern void VfxSlot_BindResourceEx(void *,unsigned int,int);
extern void Vec3_Subtract_DestFirst(Vec *,const Vec *,const Vec *);
extern void Vec3_Add_DestFirst(Vec *,const Vec *,const Vec *);
extern float Vec3_DistanceSqrt(const Vec *,const Vec *);
extern float Vec3_Magnitude_Wrapper(const Vec *);
extern void Vec3_Scale(float, Vec *, const Vec *);
extern void VfxSlot_SetPositionFromVec(void *,const Vec *);
extern void VfxSlot_SetRotationZ(float, void *);
extern void VfxSlot_SetScaleUniform(float, void *);
extern void DrawEffect_Free(void *);
#define BANK (self->flags[0])
#define ROLE (self->flags[1])
#define SLOT (self->flags[2])
void KartFootEffect_Tick(DrawEffect *self) {
    Vec parent,delta,pos,attractor;
    float t0,t1,t2,s0,s1,s2,a0,a1,a2,phase,blend;
    Vec *camera;
    const float *keys;
    if (self->driver) Mtx44_GetTranslation_RowMajor(&parent,KartDriver_GetKartRootMtx(self->driver));
    switch (self->state) {
    case 0:
        self->slot.resource=KartFootEffect_Spawn_rodata_80329DB8[BANK][ROLE][SLOT];
        VfxSlot_BindResourceEx(&self->slot,(unsigned char)self->slot.resource,0);
        if (ROLE==1) self->rot.z=lbl_806D5168*footRoleScale[SLOT];
        self->param[0]=lbl_806D516C;
        self->param[1]=footBase[BANK][SLOT];
        if(self->driver) Vec3_Subtract_DestFirst(&self->offset,&self->pos,&parent);
        self->state++;
        break;
    case 1: break;
    }
    self->param[0]+=lbl_806D5170;
    phase=self->param[0];
    if(lbl_806D5174<phase) { DrawEffect_Free(self); return; }
    {int k=footKeyIdx[BANK][ROLE][SLOT];
    t0=self->param[1]+footKeys[k][0];t1=self->param[1]+footKeys[k][1];t2=self->param[1]+footKeys[k][2];
    s0=footKeys[k][3];s1=footKeys[k][4];s2=footKeys[k][5];a0=footKeys[k][6];a1=footKeys[k][7];a2=footKeys[k][8];}
    if(phase<t0) { self->scale=lbl_806D516C; self->slot.alpha=lbl_806D516C; }
    else if(phase<t1) {
        blend=(lbl_806D5178/(t1-t0))*(phase-t0);
        self->scale=blend*(s1-s0)+s0;self->slot.alpha=blend*(a1-a0)+a0;
    } else if(phase<t2) {
        blend=(lbl_806D5178/(t2-t1))*(phase-t1);
        self->scale=blend*(s2-s1)+s1;self->slot.alpha=blend*(a2-a1)+a1;
    } else {self->scale=s2;self->slot.alpha=a2;}
    switch(ROLE) {
    case 0:self->scale*=lbl_806D517C;break;
    case 1:self->scale*=lbl_806D5180;break;
    case 2:self->scale*=lbl_806D5184;self->slot.alpha*=lbl_806D5188;break;
    }
    self->scale*=lbl_806D518C;
    if(self->driver) Vec3_Add_DestFirst(&self->pos,&parent,&self->offset);
    camera=(Vec *)(&g_drawEffectCamera.eye);
    phase=Vec3_DistanceSqrt(&self->pos,camera);
    if(lbl_806D5190<phase) self->scale*=lbl_806D5194*(phase-lbl_806D5190)+lbl_806D5178;
    pos=self->pos;VfxSlot_SetPositionFromVec(&self->slot,&pos);
    VfxSlot_SetRotationZ(self->rot.z, &self->slot);VfxSlot_SetScaleUniform(self->scale, &self->slot);
    if((unsigned char)self->slot.resource==0x22) {
        Vec3_Subtract_DestFirst(&delta,&self->pos,camera);
        {float inv=lbl_806D5178/Vec3_Magnitude_Wrapper(&delta);
        Vec3_Scale(lbl_806D5198*inv, &delta, &delta);
        Vec3_Add_DestFirst(&delta,&self->pos,&delta);
        }attractor=delta;VfxSlot_SetPositionFromVec(&self->slot,&attractor);
    }
}

extern unsigned char *DrawEffect_SpawnDirect(void (*)(void *));
extern void Vec3_Copy(void *, const void *);

void KartFootEffect_Spawn(DrawEffect *self) {
    unsigned char *cursor, *row;
    int bank, role, slot;
    DrawEffect *child;
    switch (self->type) {
    case 2: bank = 0; break;
    case 3: bank = 1; break;
    case 4: bank = 2; break;
    }
    row = (unsigned char *)KartFootEffect_Spawn_rodata_80329DB8 + bank * 9;
    for (role = 0; role < 3; role++, row += 3) {
        cursor = row;
        for (slot = 0; slot < 3; slot++, cursor++) {
            if (*cursor) {
                child = (DrawEffect *)DrawEffect_SpawnDirect((void (*)(void *))KartFootEffect_Tick);
                if (child) {
                    Vec3_Copy(&child->pos, &self->pos);
                    child->flags[0] = bank;
                    child->flags[1] = role;
                    child->flags[2] = slot;
                    child->driver = self->driver;
                }
            }
        }
    }
    DrawEffect_Free(self);
}

