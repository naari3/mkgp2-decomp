#include "game/DrawEffectAccess.h"
#include "game/types/DrawEffect.h"

extern const float lbl_806D565C; /* 0.0 */
extern const float lbl_806D5660; /* deg->rad */
extern const float lbl_806D5674; /* 1.5 */
extern const float lbl_806D56A4; /* 0.5 */
extern const float lbl_806D56AC; /* 20.0 */
extern const float lbl_806D56CC; /* 2.0 */
extern const float lbl_806D56D4; /* -20.0 */
extern const float lbl_806D56D8; /* 5.0 */
extern const float lbl_806D56E8; /* -60.0 */
extern const float lbl_806D56EC; /* -30.0 */
extern const float lbl_806D56F0; /* pi/4 */

extern void DrawEffect_SparkDescend_Update(unsigned char *self);
extern void DrawEffect_SmokePuff_Update(unsigned char *self);

void DrawEffect_Splatter_Update(DrawEffect *self)
{
    DrawEffect *e;
    float base = lbl_806D565C;
    float yaw;
    int i;

    for (i = 0; i < 8; i++) {
        e = (DrawEffect *)DrawEffect_SpawnDirect(DrawEffect_SparkDescend_Update);
        if (e != 0) {
            yaw = lbl_806D5660 * Rand_RangeFloat(lbl_806D56D4, lbl_806D56AC) + base;
            GetSpawnPosition(&e->pos, 0.0f, 0.0f, Rand_RangeFloat(lbl_806D56CC, lbl_806D56D8));
            Vec2_RotateY(&e->pos, &e->pos, yaw);
            Vec3_Add_DestFirst(&e->pos, &self->pos, &e->pos);
            GetSpawnPosition(&e->vel, 0.0f, 0.0f, Rand_RangeFloat(lbl_806D56A4, lbl_806D5674));
            Vec2_RotateX(&e->vel, &e->vel, lbl_806D5660 * Rand_RangeFloat(lbl_806D56E8, lbl_806D56EC));
            Vec2_RotateY(&e->vel, &e->vel, yaw);
        }
        base += lbl_806D56F0;
    }
    e = (DrawEffect *)DrawEffect_SpawnDirect(DrawEffect_SmokePuff_Update);
    if (e != 0) {
        Vec3_Copy(&e->pos, &self->pos);
    }
    DrawEffect_Free(self);
}
