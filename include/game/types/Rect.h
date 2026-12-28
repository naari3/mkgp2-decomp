#ifndef GAME_TYPES_RECT_H
#define GAME_TYPES_RECT_H

struct XZ;
typedef struct Rect {
    float minX;
    float minZ;
    float maxX;
    float maxZ;
    unsigned char InRect(const XZ &p) const;
} Rect;

#endif /* GAME_TYPES_RECT_H */
