/* Boomerang_ReturnAndAcquireTargetTick (0x800FEE8C): boomerang homing
 * state machine. State 1 picks the nearest racer within 300 units, state 2
 * turns toward it (5 deg/frame) until within 100 units or 30 frames, then
 * swings back (10 deg/frame) until the tracker reports the return. */
#include "game/types/BoomerangWork.h"
#include "game/types/ItemObject.h"
#include "game/types/RaceContextSlot.h"

extern const float lbl_806D6478; /* 0.0 */
extern const float lbl_806D647C; /* 300.0 */
extern const float lbl_806D6480; /* 5 deg */
extern const float lbl_806D6484; /* 100.0 */
extern const float lbl_806D6488; /* 10 deg */
extern RaceContextSlot *GetRaceContextPtr(void);
extern RaceContextSlot *RaceContextSlot_GetIfAlive(RaceContextSlot *ctx, int idx);
extern void SpriteSlot_SetAnimFrameAndApplyScale(SpriteSlot *slot, signed char anim, float frame);
extern float Mtx44_GetYawOfPosZ(float m[4][4]);
extern float Vec3_HorizontalYawTo(const Vec *from, const Vec *to);
extern float Vec3_HorizontalDistance(const Vec *a, const Vec *b);
extern float AngleStepTowards_Shortest(float cur, float target, float step);
extern void ItemTracker_SetTrackPhase(ItemObject *item, int phase);
extern void SoundMgr_PlaySE_Positional(unsigned int se, Vec pos, int ch);
extern void Mtx44_GetTranslation_ColMajor(Vec *out, float m[4][4]);
extern void *KartDriver_GetKartRootMtx(KartDriver *kart);
extern void Mtx_TransposeToMtx44(float dst[4][4], float src[3][4]);
extern void Mtx44_GetTranslation_RowMajor(Vec *out, float mtx[3][4]);
extern float BuildOrientationFromYaw(float yaw);

void Boomerang_ReturnAndAcquireTargetTick(ItemObject *item, BoomerangWork *work)
{
    ItemObject *hand = work->sub;
    float bestDist;

    if (hand == 0) {
        return;
    }
    switch (hand->boomerangReturn.state) {
    case 0:
        SpriteSlot_SetAnimFrameAndApplyScale(&hand->sprite, 1, lbl_806D6478);
        hand->boomerangReturn.state++;
        hand->boomerangReturn.step = 0;
    case 1: {
        int i;

        switch (hand->boomerangReturn.step) {
        case 0:
            hand->common.target = 0;
            hand->boomerangReturn.step++;
        case 1:
            for (i = 0; i < 0x80; i++) {
                RaceContextSlot *slot = RaceContextSlot_GetIfAlive(GetRaceContextPtr(), i);
                if (slot != 0 && (slot->type == 0 || (unsigned int)(slot->type - 1) <= 2 || slot->type == 6)) {
                    float m[4][4];
                    Vec pos;
                    float yaw;
                    float dist;
                    KartDriver *kart = slot->ownerKart;

                    Mtx_TransposeToMtx44(m, KartDriver_GetKartRootMtx(kart));
                    Mtx44_GetTranslation_ColMajor(&pos, m);
                    yaw = Mtx44_GetYawOfPosZ(m);
                    BuildOrientationFromYaw(Vec3_HorizontalYawTo(&pos, &hand->position) - yaw);
                    dist = Vec3_HorizontalDistance(&hand->position, &pos);
                    if (dist < lbl_806D647C && (hand->common.target == 0 || dist < bestDist)) {
                        hand->common.target = kart;
                        bestDist = dist;
                    }
                }
            }
            if (hand->common.target != 0) {
                hand->boomerangReturn.state++;
                hand->boomerangReturn.step = 0;
            }
            break;
        }
        break;
    }
    case 2: {
        Vec target;
        float dist;
        float yaw;

        Mtx44_GetTranslation_RowMajor(&target, KartDriver_GetKartRootMtx(hand->common.target));
        dist = Vec3_HorizontalDistance(&hand->position, &target);
        yaw = Vec3_HorizontalYawTo(&hand->position, &target);
        switch (hand->boomerangReturn.step) {
        case 0:
            hand->common.timers[0] = 30;
            hand->boomerangReturn.step++;
        case 1:
            hand->rotation.y = AngleStepTowards_Shortest(hand->rotation.y, yaw, lbl_806D6480);
            if (dist < lbl_806D6484) {
                SpriteSlot_SetAnimFrameAndApplyScale(&hand->sprite, 2, lbl_806D6478);
                ItemTracker_SetTrackPhase(hand, 1);
                SoundMgr_PlaySE_Positional(0xAF, item->position, 0);
                hand->boomerangReturn.step++;
            } else if (lbl_806D647C < dist || hand->common.timers[0] == 0) {
                hand->boomerangReturn.state = 1;
                hand->boomerangReturn.step = 0;
            }
            break;
        case 2:
            hand->rotation.y = AngleStepTowards_Shortest(hand->rotation.y, yaw, lbl_806D6488);
            if (hand->sprite.state == 1) {
                ItemTracker_SetTrackPhase(hand, 0);
                hand->boomerangReturn.state = 0;
            }
            break;
        }
        break;
    }
    }
}
