#ifndef GAME_TYPES_ITEMBENDPARAM_H
#define GAME_TYPES_ITEMBENDPARAM_H

/* How one Kannsyaku Dama piece flies off (g_kannsyakuDamaPieceBends):
 * radians, by piece variant. */
typedef struct ItemBendParam {
    float pitch;  /* Item_BendVelocityByGroundProbe's pitch */
    float yaw;    /* then turns the velocity about Y */
    float unused; /* 0 in every row, not read */
} ItemBendParam;

#endif /* GAME_TYPES_ITEMBENDPARAM_H */
