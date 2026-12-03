#ifndef GAME_TYPES_YISTATE_H
#define GAME_TYPES_YISTATE_H

struct YIState {
    unsigned char a;
    float x04;
    unsigned char b;
    int x0c;
    unsigned char c;
    float x14;
    unsigned char d;
    float x1c;
    int x20;
    int x24;
    int x28;
    int x2c;

    YIState() {
        x20 = 0;
        x24 = 0;
        x2c = 0;
        a = 0;
        b = 0;
        c = 0;
        d = 0;
        x14 = 0.0f;
        x1c = 0.0f;
    }

    ~YIState() {
        if (a == 1) {
            SoundMgr_Stop(0x3E);
        }
        if (d == 1) {
            SoundMgr_Stop(0x3F);
        }
        if (c == 1) {
            SoundMgr_Stop(0x40);
        }
        if (b == 1) {
            SoundMgr_Stop(0x3B);
        }
    }

    void Update();
};

extern "C" const float lbl_806D8E90;

static inline float QuadCross(float edgeX, float posZ, float edgeZ, float posX) {
    return edgeX * posZ - edgeZ * posX;
}

static inline unsigned char InQuad(const float *q, const Vec3f *p) {
    float z0, x3, z3, x2, z2, pz, px, x1, z1, x0;
    x0 = q[0]; px = p->x; z0 = q[1]; z1 = q[3]; x1 = q[2]; pz = p->z;
    if ((QuadCross(x1 - x0, pz - z0, z1 - z0, px - x0) <= 0.0f) == 0) {
        return 0;
    }
    z2 = q[5]; x2 = q[4];
    if ((QuadCross(x2 - x1, pz - z1, z2 - z1, px - x1) <= 0.0f) == 0) {
        return 0;
    }
    z3 = q[7]; x3 = q[6];
    if ((QuadCross(x3 - x2, pz - z2, z3 - z2, px - x2) <= 0.0f) == 0) {
        return 0;
    }
    if ((QuadCross(x0 - x3, pz - z3, z0 - z3, px - x3) <= 0.0f) == 0) {
        return 0;
    }
    return 1;
}

inline void YIState::Update() {
    Vec3f pos;

    if (!IsRaceStarted()) {
        if (!a) {
            SoundMgr_PlaySE(0x3E);
            a = 1;
            x04 = 1.0f;
        }
    } else if (a == 1) {
        x04 -= 0.003000000026077032f;
        SoundMgr_SetVolumeScale(0x3E, x04);
        if (x04 <= 0.0f) {
            a = 0;
            SoundMgr_Stop(0x3E);
        }
    }
    CObj_GetEyePosition(GetCourseScene3D(), &pos);
    if (!g_longRoundFlag) {
        if (InQuad((const float *)lbl_80370C78, &pos) == 1) {
            if (++x20 >= 0x78) {
                x20 = 0;
            }
            if (x20 == 0x1A) {
                SoundMgr_PlaySE(0x3B);
            }
        }
    } else {
        if (InQuad((const float *)lbl_80370CB8, &pos) == 1) {
            if (!c) {
                SoundMgr_PlaySE(0x40);
                c = 1;
            } else if (x14 < 1.0f) {
                x14 += lbl_806D8E90;
                if (x14 >= 1.0f) {
                    x14 = 1.0f;
                }
                SoundMgr_SetVolumeScale(0x40, x14);
            }
        } else if (c == 1) {
            x14 -= 0.003000000026077032f;
            SoundMgr_SetVolumeScale(0x40, x14);
            if (x14 <= 0.0f) {
                c = 0;
                SoundMgr_Stop(0x40);
            }
        }
        if (InQuad((const float *)lbl_80370C98, &pos) == 1) {
            x24++;
            if (x24 >= 0x168) {
                SoundMgr_Stop(0x3F);
                d = 0;
                x24 = 0;
            }
            if (x24 > 0x96) {
                if (!d) {
                    SoundMgr_PlaySE(0x3F);
                    d = 1;
                    x1c = 1.0f;
                } else if (x1c < 1.0f) {
                    x1c += lbl_806D8E90;
                    if (x1c >= 1.0f) {
                        x1c = 1.0f;
                    }
                    SoundMgr_SetVolumeScale(0x3F, x1c);
                }
            }
        } else if (d == 1) {
            x1c -= 0.003000000026077032f;
            SoundMgr_SetVolumeScale(0x3F, x1c);
            if (x1c <= 0.0f) {
                d = 0;
                SoundMgr_Stop(0x3F);
            }
        }
    }
}

#endif /* GAME_TYPES_YISTATE_H */
