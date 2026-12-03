/* JumpDistanceMode_UpdateGameplay: jump-distance challenge state machine
 * (approach, takeoff, flight distance, landing, stop). C++ (-lang=c++).
 * Float literals in JD_sqrtf are remapped to the shared .sdata2 labels by
 * tools/postprocess_sdata2.py.
 */
#include "game/types/Vec3.h"
#include "game/types/XZ.h"
#include "game/types/Rect.h"

#include "game/types/clCGameDN.h"

extern "C" {
extern unsigned char g_raceEnded;
extern const float lbl_806DAD74, lbl_806DAD7C, lbl_806DADA0, lbl_806DADA4, lbl_806DADA8, lbl_806DADAC;
extern const XZ lbl_806DCF60;
extern const Rect JumpDistanceMode_UpdateGameplay_rodata_803C3D54;
extern const Vec3 JumpDistanceMode_rodata_803C3D80;

unsigned char CarObject_IsAirborne(CarObject *car);
void *CarObject_GetRenderObj(CarObject *car);
float KartMovement_GetVelocityMagnitude(void *ro);
float *KartMovement_GetVelocityPtr(void *ro);
float *KartDriver_GetKartRootMtx(void *ro);
void Vec3_Subtract(const Vec3 *a, const Vec3 *b, Vec3 *out);
float Vec3_Dot(const void *a, const Vec3 *b);
unsigned char Terrain_GetGroundHeight(Vec3 *pos, float *height, int a, int b);
unsigned char SoundMgr_IsActive(int id);
void SoundMgr_PlaySE(int id);
void SoundMgr_SetVolumeScale(int id, float v);
void JumpDistanceMode_PredictLanding(clCGameDN *self);
struct CoinStep { int threshold; int coins; };
struct CoinTable { CoinStep *steps; };
CoinTable *NokoNokoChallenge_GetCoinDivisor(void);
unsigned char IsCardValid(void);
}

static inline float JD_sqrtf(float x) {
    volatile float y;
    if (x > 0.0f) {
        double guess = __frsqrte(x);
        guess = 0.5 * guess * (3.0 - x * (guess * guess));
        guess = 0.5 * guess * (3.0 - x * (guess * guess));
        guess = 0.5 * guess * (3.0 - x * (guess * guess));
        y = (float)(x * guess);
        return y;
    }
    return x;
}

static inline unsigned char IsInFront(GoalLine *goal, float *mtx) {
    Vec3 pos = JumpDistanceMode_rodata_803C3D80;
    Vec3 d;

    pos.x = mtx[3];
    pos.z = mtx[11];
    Vec3_Subtract(&pos, goal->pts, &d);
    return Vec3_Dot(&d, &goal->normal) > lbl_806DAD7C ? 1 : 0;
}

static inline unsigned char InRect(const Rect *r, const XZ &p) {
    if (p.x < r->minX) {
        return 0;
    }
    if (p.x > r->maxX) {
        return 0;
    }
    if (p.z < r->minZ) {
        return 0;
    }
    if (p.z > r->maxZ) {
        return 0;
    }
    return 1;
}

static inline unsigned char InStartZone(float *mtx) {
    XZ p = lbl_806DCF60;

    p.x = mtx[3];
    p.z = mtx[11];
    return InRect(&JumpDistanceMode_UpdateGameplay_rodata_803C3D54, p);
}

static inline unsigned char IsLeaving(clCGameDN *self) {
    void *ro = CarObject_GetRenderObj(self->car);
    GoalLine *goal = self->lines[0];

    return InStartZone(KartDriver_GetKartRootMtx(ro)) == 0 ? 1 : (Vec3_Dot(KartMovement_GetVelocityPtr(ro), &goal->normal) < lbl_806DAD7C ? 1 : 0);
}

static inline void CheckTakeoff(clCGameDN *self) {
    void *ro;
    GoalLine *goal;

    if (self->pastGoal == 0) {
        ro = CarObject_GetRenderObj(self->car);
        goal = self->lines[0];
        if (IsInFront(goal, KartDriver_GetKartRootMtx(ro)) == 1) {
            if (InStartZone(KartDriver_GetKartRootMtx(CarObject_GetRenderObj(self->car))) == 1) {
                self->speed = KartMovement_GetVelocityMagnitude(CarObject_GetRenderObj(self->car));
                JumpDistanceMode_PredictLanding(self);
                self->introCam->state = 2;
                self->state = 2;
            }
        }
    }
}

static inline float DistXZ(const Vec3 *a, const Vec3 *b) {
    return JD_sqrtf((a->x - b->x) * (a->x - b->x) + (a->z - b->z) * (a->z - b->z));
}

static inline unsigned char AddDistance(clCGameDN *self) {
    float *mtx = KartDriver_GetKartRootMtx(CarObject_GetRenderObj(self->car));
    Vec3 pos;
    float len;
    int shown;
    TimerDisplay *display;
    CoinTable *tbl;

    pos.x = mtx[3];
    pos.y = mtx[7];
    pos.z = mtx[11];
    len = DistXZ(&pos, &self->last);
    self->distance += lbl_806DADA0 * len / lbl_806DADA4;
    self->last = pos;
    display = self->timer;
    shown = (int)self->distance;
    if (display->value != shown) {
        SoundMgr_PlaySE(0x1B);
    }
    display->value = shown;
    tbl = NokoNokoChallenge_GetCoinDivisor();
    if ((int)self->distance >= tbl->steps[self->coinIdx].threshold && tbl->steps[self->coinIdx].coins > 0) {
        self->coinCount = tbl->steps[self->coinIdx].coins;
        self->grid->pending = self->coinCount - self->grid->next;
        self->coinIdx++;
        return 1;
    }
    return 0;
}

extern "C" void JumpDistanceMode_UpdateGameplay(clCGameDN *self) {
    switch (self->state) {
    case 0:
        if (CarObject_IsAirborne(self->car) == 1) {
            if (IsLeaving(self) != 1) {
                float *mtx = KartDriver_GetKartRootMtx(CarObject_GetRenderObj(self->car));
                Vec3 pos;
                float ground;

                pos.x = mtx[3];
                pos.y = mtx[7];
                pos.z = mtx[11];
                ground = lbl_806DAD7C;
                Terrain_GetGroundHeight(&pos, &ground, 0, 0);
                if (pos.y - ground >= lbl_806DADA8) {
                    JumpGauge *landing;

                    self->last = pos;
                    landing = self->gauge;
                    if (SoundMgr_IsActive(0x42) == 0) {
                        SoundMgr_PlaySE(0x42);
                        SoundMgr_SetVolumeScale(0x42, lbl_806DADAC);
                    }
                    landing->start = 1;
                    landing->count = landing->div;
                    self->introCam->state = 1;
                    self->state = 1;
                    self->launchTimer = lbl_806DAD74;
                }
            }
        } else {
            {
            void *ro;
            GoalLine *goal;
        
            if (self->pastGoal == 0) {
                ro = CarObject_GetRenderObj(self->car);
                goal = self->lines[0];
                if (IsInFront(goal, KartDriver_GetKartRootMtx(ro)) == 1) {
                    if (InStartZone(KartDriver_GetKartRootMtx(CarObject_GetRenderObj(self->car))) == 1) {
                        self->speed = KartMovement_GetVelocityMagnitude(CarObject_GetRenderObj(self->car));
                        JumpDistanceMode_PredictLanding(self);
                        self->introCam->state = 2;
                        self->state = 2;
                    }
                }
            }
                }
        }
        break;
    case 1:
        AddDistance(self);
        self->launchTimer += lbl_806DAD74;
        if (self->gauge->running == 0) {
            self->introCam->state = 0;
            self->launchTimer = lbl_806DAD7C;
            self->state = 0;
        }
        {
    void *ro;
    GoalLine *goal;

    if (self->pastGoal == 0) {
        ro = CarObject_GetRenderObj(self->car);
        goal = self->lines[0];
        if (IsInFront(goal, KartDriver_GetKartRootMtx(ro)) == 1) {
            if (InStartZone(KartDriver_GetKartRootMtx(CarObject_GetRenderObj(self->car))) == 1) {
                self->speed = KartMovement_GetVelocityMagnitude(CarObject_GetRenderObj(self->car));
                JumpDistanceMode_PredictLanding(self);
                self->introCam->state = 2;
                self->state = 2;
            }
        }
    }
        }
        break;
    case 2:
        if (CarObject_IsAirborne(self->car) == 0) {
            self->state = 3;
            self->introCam->state = 4;
            break;
        }
        AddDistance(self);
        break;
    case 3: {
        void *ro = CarObject_GetRenderObj(self->car);
        GoalLine *goal = self->lines[1];

        if (IsInFront(goal, KartDriver_GetKartRootMtx(ro)) == 1) {
            self->state = 4;
        }
        break;
    }
    case 4:
        if (lbl_806DAD7C == KartMovement_GetVelocityMagnitude(CarObject_GetRenderObj(self->car))) {
            self->introCam->state = 0;
            g_raceEnded = 1;
            self->reached = 1;
            if (IsCardValid() == 0) {
                self->reached = self->target < self->distance;
            }
            self->endDelay = 30;
            self->state = 5;
        }
        break;
    case 5:
        break;
    }
}
