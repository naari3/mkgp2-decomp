#ifndef GAME_TYPES_CLSHADOW_H
#define GAME_TYPES_CLSHADOW_H

/* The course shadow (RTTI clShadow : clCallback, 0x2C bytes): an HSD shadow
 * rendered from a light. Its methods are in Camera_Create.cpp; the games
 * create one per race and delete it through the virtual destructor. */
struct HSD_LObj;

struct clShadow {
    virtual ~clShadow();
    virtual void Exec();
    unsigned char data[0x28];
    clShadow(float far, float near, int width, int height, HSD_LObj *lobj);
};

#endif /* GAME_TYPES_CLSHADOW_H */
