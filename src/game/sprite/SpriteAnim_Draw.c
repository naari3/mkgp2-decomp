#include "game/SpriteAnimTraversal_private.h"

static inline float SpriteAnim_Cos(float angle) {
    return (float)cos(angle);
}

static inline float SpriteAnim_Sin(float angle) {
    return (float)sin(angle);
}

static inline void SpriteAnim_Rotate(float *matrix, float angle) {
    float transform[6];
    float c = SpriteAnim_Cos(angle);
    float sn = SpriteAnim_Sin(angle);
    transform[0] = c; transform[1] = sn; transform[2] = 0.0f;
    transform[3] = -sn; transform[4] = c; transform[5] = 0.0f;
    SpriteAnim_Concat(matrix, matrix, transform);
}

static inline void SpriteAnim_Scale(float *matrix, float sx, float sy) {
    float scale[6];
    scale[0] = sx; scale[1] = 0.0f; scale[2] = 0.0f;
    scale[3] = 0.0f; scale[4] = sy; scale[5] = 0.0f;
    SpriteAnim_Concat(matrix, matrix, scale);
}

int SpriteAnim_Draw(SpriteAnim *s) {
    float matrix[6];
    float transform[6];
    float x;
    if (s->data == 0) {
        return 0;
    }
    matrix[0] = 1.0f; matrix[1] = 0.0f; matrix[2] = 0.0f;
    matrix[3] = 0.0f; matrix[4] = 1.0f; matrix[5] = 0.0f;
    x = s->x;
    transform[0] = 1.0f; transform[1] = 0.0f; transform[2] = x;
    transform[3] = 0.0f; transform[4] = 1.0f; transform[5] = s->y;
    SpriteAnim_Concat(matrix, matrix, transform);
    SpriteAnim_Rotate(matrix, s->rotation);
    SpriteAnim_Scale(matrix, s->scaleX, s->scaleY);
    SpriteAnim_DrawFrames(s, s->data->frames, matrix, 0, 0, 0, 0, s->alpha);
    return 1;
}
