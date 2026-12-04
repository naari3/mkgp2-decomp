#ifndef GAME_TYPES_CLMAPEFFECT_H
#define GAME_TYPES_CLMAPEFFECT_H

/* Base of the course map effects. Update and Draw are empty and defined
 * in game/CourseEnvironment.cpp (game/clMapEffect.h), which also holds the
 * table and the destructor; the derived effects inline the destructor. */
struct clMapEffect {
    virtual ~clMapEffect();
    virtual void Update();
    virtual void Draw(int mask);

    clMapEffect() {}
};

#ifndef CLMAPEFFECT_OWNER
inline clMapEffect::~clMapEffect() {}
#endif

#endif /* GAME_TYPES_CLMAPEFFECT_H */
