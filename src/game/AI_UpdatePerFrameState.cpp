#include "game/types/reg_args.h"
#include "game/AIFramePairPrivate.h"
static inline FramePairRecord *FramePairs() {
    return reinterpret_cast<FramePairRecord *>(lbl_806793D8);
}
static inline void FrameVecSubtract(Vec *v, const Vec *p) {
    v->x -= p->x; v->y -= p->y; v->z -= p->z;
}
static inline float FrameVecSquare(const Vec *v) {
    float x=v->x*v->x, y=v->y*v->y, z=v->z*v->z;
    return (x+y)+z;
}
static inline void FrameUpdatePairs(int &i, AISpeedRender *player, float px, float py, float pz) {
    AISpeedRender *driver;
    FramePairRecord *p;
    for (i=0;i<8;++i) {
        p=&FramePairs()[i];
    if (p && p->driver) {
        driver = (AISpeedRender *)p->driver;
        float *mtx = KartDriver_GetKartRootMtx(driver);
        float z, y, x;
        x=mtx[3]; y=mtx[7]; z=mtx[11];
        p->rankDifference = driver->rank - player->rank;
        p->waypoint = Waypoint_FindNearest(g_pathSystem, 0, x,y,z,lbl_806DA3E8);
        p->nearestKart = -1;
        p->nearestDriver = 0;
        p->distanceSquared = lbl_806DA3EC;
        p->distanceSquared *= p->distanceSquared;
        p->distanceSquared *= lbl_806DA3F0;
        Vec pos; pos.x=x;pos.y=y;pos.z=z;
        for (int j=0;j<8;++j) {
            FramePairRecord *other = &FramePairs()[j];
            if (p != other && other->driver) {
                float *m = KartDriver_GetKartRootMtx(other->driver);
                Vec v;
                float y=m[7],z=m[11],x=m[3];
                v.x=x;v.y=y;v.z=z;
                float d = PSVECSquareDistance(&v,&pos);
                if (d < p->distanceSquared) {
                    p->distanceSquared=d;
                    p->nearestKart=j;
                    p->nearestDriver=other->driver;
                }
            }
        }
        float dz=z-pz;
        float dx=x-px;
        p->playerDistance=dx*dx+dz*dz;
    }
    }
}

static inline void FrameFindRank(int &index, int rank, AISpeedRender *&driver, FramePairRecord *&record) {
    for (; index < 8; ++index) {
        record = &FramePairs()[index];
        if (record && record->driver && record->driver->rank == rank) {
            driver = record->driver;
            break;
        }
    }
}

static inline void FrameRaceProgress(AISpeedRender *player, int waypoint, AISpeedRender *rival,
                                     FramePairRecord *record, int &playerProgress, int &rivalProgress) {
    int count = Path_GetTotalCount(g_pathSystem);
    int playerLap = player->lap;
    int total = g_totalLaps;
    int rivalLap = rival->lap;
    playerProgress = waypoint;
    int playerRemaining = total - playerLap;
    rivalProgress = record->waypoint;
    int rivalRemaining = total - rivalLap;
    playerRemaining *= count;
    rivalRemaining *= count;
    playerProgress += playerRemaining;
    rivalProgress += rivalRemaining;
}

extern "C" void AI_UpdatePerFrameState(AIFrameOwner *self) {
    float distance;
    int maxFrames = lbl_806D1920;
    ++self->frame;
    if (maxFrames < self->frame) self->frame=maxFrames;
    AISpeedRender *player = CarObject_GetRenderObj(self->car);
    float *mtx = KartDriver_GetKartRootMtx(player);
    float px=mtx[3],py=mtx[7],pz=mtx[11];
    /* fakematch: the caller owns the counter used by the inlined pair update. */
    int pairIndex;
    FrameUpdatePairs(pairIndex, player, px, py, pz);
    int waypoint;
    if (self->selectedKart < 0) waypoint=Waypoint_FindNearest(g_pathSystem,0,px,py,pz,lbl_806DA3E8);
    else waypoint=lbl_806793D8[self->selectedKart].waypoint;
    {
        int nearest=-1;
        AIFramePosition pos(mtx[3],mtx[7],mtx[11]);
        distance=lbl_806DA414;
        for (int i=0;i<8;++i) {
            FramePairRecord *p=&FramePairs()[i];
            if (p && p->driver && p->driver != player && p->field1C >= 0) {
                float *m=KartDriver_GetKartRootMtx(p->driver);
                float y=m[7],x=m[3],z=m[11];
                AIFramePosition v(x,y,z);
                FrameVecSubtract(&v,&pos);
                float d=FrameVecSquare(&v);
                if (d <= distance) { nearest=i;distance=d; }
            }
        }
        if (nearest >= 0) {
            FramePairRecord *p=&FramePairs()[nearest];
            int cup, round;
            round=g_roundIndex; cup=g_cupId;
            struct Tuning { char pad[0x18];float duration; };
            Tuning *t=(Tuning *)GetKartTuningGPSpeedParams(GetEnemyParam(),cup,round,nearest);
            if (p->field1C == 0) p->field1C=(int)(lbl_806DA40C*t->duration);
            p->field20=distance;
        } else {
            for (int i=0;i<8;++i) {
                FramePairRecord *p=&FramePairs()[i];
                if (p->field1C > 0) p->field1C=0;
                p->field20=lbl_806DA3F4;
            }
        }
    }
    int behindIndex;
    /* fakematch: reuse the search counter to clear each flag. */
    self->flag18 = behindIndex = 0;
    if (player->rank == 0) {
        AISpeedRender *behind = 0;
        FramePairRecord *behindRecord;
        FrameFindRank(behindIndex, 1, behind, behindRecord);
        if (behind) {
            int playerProgress, rivalProgress;
            FrameRaceProgress(player, waypoint, behind, behindRecord, playerProgress, rivalProgress);
            fn_801DE1B0();
            if (fn_801DE074() <= lbl_806DA3E0 * (float)playerProgress -
                                 lbl_806DA3E0 * (float)rivalProgress) {
                self->flag18 = 1;
            }
        }
    }

    int aheadIndex;
    self->flag19 = aheadIndex = 0;
    if (player->rank == 5) {
        AISpeedRender *ahead = 0;
        FramePairRecord *aheadRecord;
        FrameFindRank(aheadIndex, 4, ahead, aheadRecord);
        if (ahead) {
            int playerProgress, rivalProgress;
            FrameRaceProgress(player, waypoint, ahead, aheadRecord, playerProgress, rivalProgress);
            fn_801DE1B0();
            if (fn_801DDF8C() <= lbl_806DA3E0 * (float)rivalProgress -
                                 lbl_806DA3E0 * (float)playerProgress) {
                self->flag19 = 1;
            }
        }
    }
    int mode=fn_801DCCE4();
    if (mode >= 0) {
        int count=0;
        float radius=fn_801DCCBC(REG_ARGS1(mode)); /* r3 still holds mode */
        float radius2=radius*radius;
        int state[8];
        for (int i=0;i<8;++i) {
            FramePairRecord *p=&FramePairs()[i];
            state[i]=0;
            if (p && p->driver) {
                unsigned char old=p->inSpeedRange;
                float bonus=p->speedBonus;
                p->speedBonus=lbl_806DA3F4;
                p->inSpeedRange=0;
                if (p->playerDistance < radius2) {
                    ++count;
                    if (!old) state[i]=2; else state[i]=1;
                    if (lbl_806DA3F4 != bonus) state[i]=2;
                    p->inSpeedRange=1;
                }
            }
        }
        if (count > fn_801DCC94(mode)) {
            float bonus=fn_801DCC6C(mode);
            for (int i=0;i<8;++i) {
                FramePairRecord *p=&FramePairs()[i];
                if (p && state[i]==2) p->speedBonus=bonus;
            }
        }
    } else {
        for (int i=0;i<8;++i) {
            FramePairRecord *p=&FramePairs()[i];
            if (p) p->speedBonus=lbl_806DA3F4;
        }
    }
}
