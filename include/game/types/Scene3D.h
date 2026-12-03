#ifndef GAME_TYPES_SCENE3D_H
#define GAME_TYPES_SCENE3D_H

/* A course or ceremony scene loaded from a model file (0x3084 bytes;
 * the constructor is Scene3D_Init). Ready() is 1 once it can be drawn,
 * Render() draws it. */
struct Scene3D {
    Scene3D(const char *modelName);
    virtual ~Scene3D();
    virtual unsigned char Ready();
    virtual void Render();
    char data[0x3080];
};

#endif /* GAME_TYPES_SCENE3D_H */
