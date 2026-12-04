#ifndef GAME_TYPES_ANIMROW_H
#define GAME_TYPES_ANIMROW_H

typedef struct AnimRow {
    void *descriptor;
    void **joint;
    void **material;
    void **shape;
} AnimRow;

/* The public symbol of a model archive: the rows of the file. */
typedef struct AnimRows {
    AnimRow **rows;
} AnimRows;

#endif /* GAME_TYPES_ANIMROW_H */
