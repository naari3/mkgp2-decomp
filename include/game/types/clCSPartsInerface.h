#ifndef GAME_TYPES_CLCSPARTSINERFACE_H
#define GAME_TYPES_CLCSPARTSINERFACE_H

#include "game/misc3d/Draw2D.h"

/*
 * clCSPartsInerface (sic, the RTTI name): the base of the result-screen
 * parts (trophy, yes/no window, message window, ranking panel, pedal
 * prompts...). 0x18 bytes.
 *
 * Slots: dtor, Start (begin the in-animation), Close (begin the
 * out-animation), Update, Draw (called from the owning scene's Update, it
 * queues the 2D sprites) and Render (called from the scene's Draw).
 *
 * The base slots do nothing; the linker keeps clCSPartsPedal.cpp's copies.
 */
struct clCSPartsInerface {
    int obj;                 /* sprite layer (SetLayer) */
    unsigned char finished;  /* set by the part when its animation is over */
    float x, y;
    float alpha;

    clCSPartsInerface() {
        obj = 0;
        finished = 0;
        x = 0.0f;
        y = 0.0f;
        alpha = 1.0f;
    }
    virtual ~clCSPartsInerface() {}
    virtual void Start() {}
    virtual void Close() {}
    virtual void Update() {}
    virtual void Draw() {}
    virtual void Render() {}
    void SetPos(float px, float py) { x = px; y = py; }
    /* Layers 0..7 only; others are ignored. */
    void SetLayer(int l) {
        if (l >= 0 && l < 8) {
            obj = l;
        }
    }
    /* Sprite id at the part's place on its layer, white at alpha. */
    void DrawSprite(int id, float alpha) {
        Draw2D_SpriteRGBA(obj, x, y, 1.0f, 1.0f, 1.0f, alpha, id);
    }
};

#endif /* GAME_TYPES_CLCSPARTSINERFACE_H */
