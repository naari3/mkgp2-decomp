#ifndef GAME_CLMAPEFFECT_H
#define GAME_CLMAPEFFECT_H

/* Base of the course map effects. Its two empty methods are the key
 * functions, so the __vt__9clCGameKP, the RTTI and the inline destructor
 * (0x800488F4) are emitted where this header is included. */
class clMapEffect {
public:
    virtual ~clMapEffect();
    virtual void Update();
    virtual void Draw();
};

void clMapEffect::Draw() {}

void clMapEffect::Update() {}

clMapEffect::~clMapEffect() {}

#endif /* GAME_CLMAPEFFECT_H */
