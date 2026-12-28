#ifndef GAME_TYPES_CLMAPEFFECT_H
#define GAME_TYPES_CLMAPEFFECT_H

/* Base of the course map effects. The linker keeps the first copy of the
 * three functions and the table, CourseEnvironment.cpp's. */
struct clMapEffect {
    virtual ~clMapEffect() {}
    virtual void Update() {}
    virtual void Draw(int mask) {}

    clMapEffect() {}
};

#endif /* GAME_TYPES_CLMAPEFFECT_H */
