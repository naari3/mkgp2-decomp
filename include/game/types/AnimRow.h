#ifndef GAME_TYPES_ANIMROW_H
#define GAME_TYPES_ANIMROW_H

struct AnimRow {
    void *descriptor;
    void **joint;
    void **material;
    void **shape;
};

/* The public symbol of a model archive: the rows of the file. */
struct AnimRows {
    AnimRow **rows;
};

#endif /* GAME_TYPES_ANIMROW_H */
