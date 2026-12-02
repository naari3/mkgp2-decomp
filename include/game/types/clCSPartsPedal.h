#ifndef GAME_TYPES_CLCSPARTSPEDAL_H
#define GAME_TYPES_CLCSPARTSPEDAL_H

class clCSPartsInerface {
public:
    void *obj;
    unsigned char finished;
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
    virtual void M2() {}
    virtual void Update() {}
    virtual void Animate() {}
    virtual void Draw() {}
protected:
    void DrawSprite(int id, float a) {
        Draw2D_SpriteRGBA(obj, x, y, 1.0f, 1.0f, 1.0f, a, id, 0);
    }
};

class clCSPartsPedal : public clCSPartsInerface {
public:
    clCSPartsPedal();
    virtual ~clCSPartsPedal();
    virtual void Update();
    virtual void Animate();
private:
    unsigned int flags;
    float timer;
    char pad20[0x44 - 0x20];
};

class clCSPartsHandle : public clCSPartsInerface {
public:
    clCSPartsHandle(int mode);
    virtual ~clCSPartsHandle() {}
    virtual void Update();
    virtual void Animate();
private:
    unsigned int flags;
    float timer;
    char pad20[0x84 - 0x20];
};

class clCSPartsPageChange : public clCSPartsInerface {
public:
    clCSPartsPageChange();
    virtual ~clCSPartsPageChange() {}
    virtual void Update();
    virtual void Animate();
private:
    unsigned int flags;
    float timer;
    char pad20[0x48 - 0x20];
};

#endif
