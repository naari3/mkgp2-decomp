/* Dust burst: four independent resource slots share a curve table. */
#include "game/DrawEffectAccess.h"
#include "game/types/DrawEffect.h"
#include "game/types/CameraView.h"
/* Time, scale and alpha triples share one array so the shifted interval
 * view can index all three without crossing a subarray boundary. */
#include "game/types/DustCurve.h"

extern DustCurve Effect_DustBurst4_Update_data_8041A398[4];
extern CameraView lbl_805DF3D0;
extern const float lbl_806D5400, lbl_806D540C, lbl_806D5424, lbl_806D549C, lbl_806D54A0;
extern void DrawEffect_NoopUpdate(DrawEffect *self);
static inline void VfxSlot_SetPositionFromVec_ByValue(void *slot, Vec pos) { VfxSlot_SetPositionFromVec(slot, &pos); }

static inline void ApplyDustStage(DrawEffect **slot, const float *row, float phase) {
    if (row[0] <= phase && phase < row[1]) {
        float ratio = phase - row[0];
        ratio *= lbl_806D5424 / (row[1] - row[0]);
        (*slot)->scale = ratio * (row[4] - row[3]) + row[3];
        (*slot)->slot.alpha = ratio * (row[7] - row[6]) + row[6];
        (*slot)->scale *= lbl_806D54A0;
    }
}

static inline void UpdateChild(DrawEffect *self, DrawEffectLinks *group, Vec *delta, int i,
                               const DustCurve *curve, const Vec *globalPosition) {
    if (group->children[i]) {
        if (curve->values[0] <= group->param[0] && group->param[0] < curve->values[2]) {
            int stage;
            for (stage = 0; stage < 2; ++stage) {
                ApplyDustStage(&group->children[i], curve->values + stage, group->param[0]);
            }
        } else {
            group->children[i]->scale = lbl_806D5400;
            group->children[i]->slot.alpha = lbl_806D5400;
        }
        if (i == 3) {
            float magnitude;
            Vec3_Subtract_DestFirst(delta, globalPosition, &self->pos);
            magnitude = Vec3_Magnitude_Wrapper(delta);
            if (magnitude != lbl_806D5400) {
                Vec3_Scale(lbl_806D5424 / magnitude, delta, delta);
                Vec3_Add_DestFirst(&group->children[i]->pos, &self->pos, delta);
            }
        }
        VfxSlot_SetPositionFromVec_ByValue(&group->children[i]->slot, group->children[i]->pos);
        VfxSlot_SetScaleUniform(group->children[i]->scale, &group->children[i]->slot);
    }
}

void Effect_DustBurst4_Update(DrawEffect *self) {
    Vec delta;
    int i;
    DrawEffectLinks *group = (DrawEffectLinks *)&self->target;
    switch (self->state) {
    case 0: {
        for (i=0; i<4; ++i) {
            group->children[i] = DrawEffect_SpawnDirect(DrawEffect_NoopUpdate);
            if (group->children[i]) {
                switch (i) {
                case 0: VfxSlot_BindResourceEx(&group->children[i]->slot,0x69,0); break;
                case 1: VfxSlot_BindResourceEx(&group->children[i]->slot,0x6B,0); break;
                case 2: VfxSlot_BindResourceEx(&group->children[i]->slot,0x6A,0); break;
                case 3: VfxSlot_BindResourceEx(&group->children[i]->slot,0x6C,0); break;
                }
                Vec3_Copy(&group->children[i]->pos, &self->pos);
            }
        }
        group->param[0]=lbl_806D5400;
        ++self->state;
        break;
    }
    case 1: break;
    }
    group->param[0] += lbl_806D540C;
    if (lbl_806D549C <= group->param[0]) {
        i=0;
        for (; i<4; ++i) {
            DrawEffect_Free(group->children[i]);
            group->children[i]=0;
        }
        DrawEffect_Free(self);
        return;
    }
    for (i = 0; i < 4; ++i) {
        UpdateChild(self, group, &delta, i, &Effect_DustBurst4_Update_data_8041A398[i],
                    &lbl_805DF3D0.eye);
    }
}
