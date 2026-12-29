#ifndef GAME_TYPES_COURSEPROPRESOURCE_H
#define GAME_TYPES_COURSEPROPRESOURCE_H

/* The model and size of one kind of course prop (clKPChara's sKinds): model
 * file, culling radius, height and scale. */
typedef struct CoursePropResource CoursePropResource;
struct CoursePropResource {
    /* 0x000 */ const char *resource;
    /* 0x004 */ float radius;
    /* 0x008 */ float height;
    /* 0x00C */ float scale;
};

#endif /* GAME_TYPES_COURSEPROPRESOURCE_H */
