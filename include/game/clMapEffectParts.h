#ifndef GAME_CLMAPEFFECTPARTS_H
#define GAME_CLMAPEFFECTPARTS_H

/* Base of the course map effects. Update (the key function) and Draw are in
 * game/clMapEffectParts_impl.h, Unk14 in CourseMarker.cpp. */
class clMapEffectParts {
public:
    clMapEffectParts() {}
    virtual ~clMapEffectParts() {}
    virtual void Update();
    virtual void Draw();
    virtual void Unk14();
};

#endif /* GAME_CLMAPEFFECTPARTS_H */
