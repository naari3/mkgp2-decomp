/*
 * KartMovement struct (game/KartMovement.c family).
 *
 * Total size 0x324 (804 B). Most fields are still unidentified;
 * this header only names the offsets that current matching TUs touch
 * and keeps the rest as `_padXX` byte gaps so the overall layout
 * stays size-accurate.
 *
 * Field offsets verified against KartMovement_SetPosition @ 0x8019A4A0
 * store sequence (stfs 0x40, 0x44, 0x48 -> posXYZ;
 * stfs 0x4C, 0x50, 0x54 -> prevPos; stfs 0x88, 0x8C, 0x90 ->
 * orientation row 3, the translation). Plate comment from Ghidra (see decompile output)
 * names the same offsets.
 *
 * +0x40  Vec3  posXYZ           (current position)
 * +0x4C  Vec3  prevPos          (previous position; used for
 *                                interpolation glitch suppression)
 * +0x88  orientation[3]       (orientation matrix translation)
 *
 * Other names referenced from existing TUs (kept as comments only,
 * not added to the struct yet because their semantics are still
 * being audited):
 *   +0x240 remainingLaps (KartMovement_SetRemainingLaps)
 *   +0x338 velocity Vec3 (KartMovement_GetVelocityMagnitude)
 */

#ifndef GAME_KARTMOVEMENT_H
#define GAME_KARTMOVEMENT_H

#include "game/types/Vec3.h"

/* The movement parameter block config points at (one per kart class).
 * PhysicsStep divides the kart's speed by 0x88 and the drive speed by 0x8C
 * to get the wheel spin angles, so they are the wheel radii;
 * KartMovement_GetWheelDrop subtracts them from the wheel heights. */
typedef struct KartMoveParams {
    /* +0x000 */ unsigned char _pad00[0x88];
    /* +0x088 */ float frontWheelRadius;
    /* +0x08C */ float rearWheelRadius;
} KartMoveParams;

#ifdef __cplusplus
struct KartAudioChannel;
struct CarElem {
    CarElem();
    ~CarElem();
    char pad[0xc];
};
#endif
typedef struct KartMovement {
    /* +0x000 */ void *owner;
    /* +0x004 */ KartMoveParams *config;
    /* +0x008 */ unsigned char _pad08[0x21 - 0x8];
    /* +0x021 */ unsigned char reverse;
    /* +0x022 */ unsigned char _pad22[0x30 - 0x22];
    /* +0x030 */ unsigned char reverseSteer; /* KartMovement_SetReverse writes it with reverse */
    /* +0x031 */ unsigned char _pad31[0x40 - 0x31];
    /* +0x040 */ Vec3 posXYZ;
    /* +0x04C */ Vec3 prevPos;
    /* +0x058 */ float orientation[4][4]; /* row 3 is the translation */
    /* +0x098 */ float previous[4][4];
    /* +0x0D8 */ float matrixD8[4][4];
    /* +0x118 */ unsigned char _pad118[0x244 - 0x118];
    /* +0x244 */ unsigned char gate244;
    /* +0x245 */ unsigned char _pad245[0x258 - 0x245];
#ifdef __cplusplus
    /* +0x258 */ CarElem elems[4]; /* the only members with a destructor */
#else
    /* +0x258 */ unsigned char elems[4][0xC];
#endif
    /* +0x288 */ float wheelValues[4]; /* wheel heights */
    /* +0x298 */ unsigned char _pad298[0x2BD - 0x298];
    /* +0x2BD */ unsigned char airborne;
    /* +0x2BE */ unsigned char _pad2BE[0x2D4 - 0x2BE];
    /* +0x2D4 */ float steer2d4;
    /* +0x2D8 */ unsigned char _pad2D8[0x324 - 0x2D8];
#ifdef __cplusplus
    /* clCGameDN's jump-distance mode simulates on a copy (JumpDistanceMode_CopyKartMovement). */
    KartMovement(const KartMovement &src);
    /* KartMovement_Init (car.cpp creates one per kart). */
    KartMovement(int, void *, struct KartAudioChannel *, float, float, float);
    ~KartMovement();
#endif
} KartMovement;

#endif /* GAME_KARTMOVEMENT_H */
