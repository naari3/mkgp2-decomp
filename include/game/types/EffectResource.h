#ifndef GAME_TYPES_EFFECTRESOURCE_H
#define GAME_TYPES_EFFECTRESOURCE_H

/* The resource an EffectState holds; only the virtual slots are known. */
class EffectResource {
public:
    virtual void v0();
    virtual void Release();
    virtual void Update();
};

#endif /* GAME_TYPES_EFFECTRESOURCE_H */
