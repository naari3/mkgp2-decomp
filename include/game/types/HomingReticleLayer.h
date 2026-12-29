#ifndef GAME_TYPES_HOMINGRETICLELAYER_H
#define GAME_TYPES_HOMINGRETICLELAYER_H

/* Merged from 2 per-TU views by tools/struct_merge.py: members are
 * the ones some TU accesses; the size is the largest any view declared. */
/* One drawn layer of a HomingReticle: on, size, rotation and colour. */
typedef struct HomingReticleLayer HomingReticleLayer;
struct HomingReticleLayer {
    /* 0x000 */ unsigned char on;
    /* 0x001 */ unsigned char pad_001[0x3];
    /* 0x004 */ float sx;
    /* 0x008 */ float sy;
    /* 0x00C */ float rot;
    /* 0x010 */ float color[4];
    /* defined in HomingMarker.cpp, the only user */
    inline void ApproachSize(float size, float t);
    inline void SetColor(const float *rgba);
    inline void SetScalar(const float &scale, float rotation, float red, float green, float blue, float alpha);
    inline void Set(float scale, float rotation, const float *rgb, float alpha);
    inline void SetRGBA(float scale, float rotation, const float *rgba);
    inline void Fade(float scale, float rotation, const float *rgb, float t);
    inline void SetInterpolated(float scale, float rotation, const float *a, const float *b, float t, float alpha);
    inline void Blend(float scale, float rotation, const float *rgb, float alpha, float t);
};

#endif /* GAME_TYPES_HOMINGRETICLELAYER_H */
