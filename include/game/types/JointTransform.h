#ifndef GAME_TYPES_JOINTTRANSFORM_H
#define GAME_TYPES_JOINTTRANSFORM_H

/* The SRT block of an HSD_JObj starting at its rotate field, followed by
 * its cached matrix. */
typedef struct JointTransform {
    float rotation[4];
    float scale[3];
    float translation[3];
    float matrix[3][4];
} JointTransform;

#endif /* GAME_TYPES_JOINTTRANSFORM_H */
