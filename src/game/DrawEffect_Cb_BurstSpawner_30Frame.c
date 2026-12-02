/* DrawEffect_Cb_BurstSpawner_30Frame (0x800B69C4): over 30 frames, spawns
 * a burst of explosion pieces at the kart's joint 15 every 5 frames (four
 * on the first wave, one afterwards), coloured by variant. */
#include "game/DrawEffectAccess.h"
#include "game/types/DrawEffect.h"

extern const float lbl_806D51C0; /* 0.0 */
extern const float lbl_806D51C4; /* 1.0 */
extern const float lbl_806D51E8; /* 0.5 */
extern const float lbl_806D521C; /* deg->rad */
extern const float lbl_806D5220; /* -180.0 */
extern const float lbl_806D5224; /* 180.0 */
extern const float lbl_806D5230; /* -1.0 */
extern unsigned char KartFxExhaustRay_rodata_80329E20[];
extern void Effect_ExplosionPiece_Update(unsigned char *e);

void DrawEffect_Cb_BurstSpawner_30Frame(DrawEffect *self)
{
    unsigned char *tbl = KartFxExhaustRay_rodata_80329E20;

    switch (self->state) {
    case 0:
        self->timers[0] = 30;
        self->timers[1] = 0;
        self->flags[0] = 0;
        self->state++;
    case 1:
        break;
    }

    if (self->timers[0] == 0) {
        DrawEffect_Free(self);
        return;
    }
    if (self->timers[1] == 0) {
        int n = 4;
        int i;

        if (self->flags[0]) {
            n = 1;
        }
        for (i = 0; i < n; i++) {
            DrawEffect *e = (DrawEffect *)DrawEffect_SpawnDirect(Effect_ExplosionPiece_Update);
            if (e == 0) {
                continue;
            }
            Mtx44_GetTranslation_RowMajor(&e->pos, KartDriver_GetJointByIdx(self->driver, 0xF));
            e->pos.x += Rand_RangeFloat(lbl_806D5230, lbl_806D51C4);
            e->pos.y += Rand_RangeFloat(lbl_806D5230, lbl_806D51C4);
            e->pos.z += Rand_RangeFloat(lbl_806D5230, lbl_806D51C4);
            GetSpawnPosition(&e->vel, 0.0f, 0.0f, lbl_806D51E8);
            Vec2_RotateX(&e->vel, &e->vel, lbl_806D521C * Rand_RangeFloat(lbl_806D5220, lbl_806D5224));
            Vec2_RotateY(&e->vel, &e->vel, lbl_806D521C * Rand_RangeFloat(lbl_806D5220, lbl_806D5224));
            e->flags[0] = 0;
            e->flags[1] = 2;
            e->flags[2] = 0;
            e->flags[3] = 1;
            e->driver = self->driver;
            switch (self->variant) {
            case 0:
                Vec3_Copy(&e->offset, (Vec *)(tbl + 0x664));
                break;
            case 1:
                Vec3_Copy(&e->offset, (Vec *)(tbl + 0x670));
                break;
            case 2:
                Vec3_Copy(&e->offset, (Vec *)(tbl + 0x67C));
                break;
            }
        }
        self->flags[0] = 1;
        self->timers[1] = 5;
    }
    DrawEffect_TickTimer(&self->timers[0]);
    DrawEffect_TickTimer(&self->timers[1]);
    DrawEffect_TickTimer(&self->timers[2]);
    DrawEffect_TickTimer(&self->timers[3]);
}
