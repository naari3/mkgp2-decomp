#ifndef GAME_TYPES_RECT_H
#define GAME_TYPES_RECT_H

struct XZ;
struct Rect {
    float minX;
    float minZ;
    float maxX;
    float maxZ;
    unsigned char InRect(const XZ &point) const;
};

#endif /* GAME_TYPES_RECT_H */
