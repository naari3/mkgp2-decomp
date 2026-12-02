#ifndef GAME_TYPES_NSMENUUTIL_H
#define GAME_TYPES_NSMENUUTIL_H
/* nsMenuUtil menu rows as RankPanel_80144430.cpp sees them. The inline
 * ~clMenuNode and clSpriteNode::Draw are this header's .text under -sym on
 * (0x80145DB0, 0x80145E14). The other users (clFlowBtPlease, clFlowCard,
 * clFlowGpPlease, clCSSceneAccoladeTA, csSceneCoinMilage) still carry their
 * own copies of these classes. */
extern "C" void Sprite_Destroy(void *s, int flag);
extern "C" void SpriteHandle_DrawOnce(struct ResCtrl *ctrl, int layer);
struct ResCtrl {
    int resId;
    int pad_4;
    int mode;
    int pad_c;
    unsigned char flag;
    char pad11[3];
    float x, y, z, width, height, field28, scaleX, scaleY;
    unsigned int colors[4];
    bool flipX;
    bool flipY;
    char pad46[2];
    int tail[4];
    ResCtrl();
    ~ResCtrl() {}
    void Show(float px, float py, float pz) {
        flag = 1;
        x = px;
        y = py;
        z = pz;
    }
    void SetColor(unsigned int c) {
        colors[0] = c;
        colors[1] = c;
        colors[2] = c;
        colors[3] = c;
    }
};
struct SpriteObj {
    char pad0[4];
    int mode;
    char pad8[4];
    float x, y, scaleX, scaleY, f1C, alpha;
};
struct Tween {
    unsigned char on;
    char pad1[3];
    float from, to, speed, t, value;
    Tween();
    float Get() { return value; }
    void Start(float a, float b, float s) {
        from = a;
        to = b;
        speed = s;
        t = 0.0f;
        value = a;
        on = 1;
    }
    void Update() {
        if (on == 1) {
            value = from * (1.0f - t) + to * t;
            t += speed;
            if (t > 1.0f) {
                t = 1.0f;
            }
        }
    }
};
namespace nsMenuUtil {
class clMenuNode {
public:
    clMenuNode(SpriteObj *s, int d) : sprite(s), delay(d) {
        active = 0;
        flag85 = 0;
        for (int i = 0; i < 5; i++)
            tw[i].on = 0;
    }
    virtual ~clMenuNode() { Sprite_Destroy(sprite, 1); }
    virtual void Update();
    virtual void Draw();
    SpriteObj *sprite;
    int delay;
    Tween tw[5];
    unsigned char active;
    unsigned char flag85;
    unsigned char pad86[2]; /* tail padding, named so a derived class cannot use it */
};

/* one resource label */
class clSpriteNode : public clMenuNode {
public:
    clSpriteNode(float x, float y, short id, int layer_, int delay = 0, unsigned char flip_ = 0)
        : clMenuNode(0, delay), resId(id), layer(layer_), flip(flip_) {
        tw[3].Start(x, x, 1.0f);
        tw[4].Start(y, y, 1.0f);
    }
    virtual ~clSpriteNode();
    virtual void Draw()
    {
        ResCtrl rc;
        rc.resId = resId;
        rc.Show(tw[3].Get(), tw[4].Get(), 1.0f);
        if (tw[0].on == 1) {
            rc.SetColor(0xFFFFFF00 | ((int)(255.0f * tw[0].Get()) & 0xFF));
        }
        float sx = 1.0f;
        float sy = 1.0f;
        if (tw[1].on == 1) {
            sx = tw[1].Get();
        }
        if (tw[2].on == 1) {
            sy = tw[2].Get();
        }
        rc.scaleX = sx;
        rc.scaleY = sy;
        if (flip) {
            rc.tail[0] = 1;
            rc.tail[1] = 4;
            rc.tail[2] = 1;
        }
        SpriteHandle_DrawOnce(&rc, layer);
    }
    short resId;
    char pad8A[2];
    int layer;
    unsigned char flip;
};
}
#endif
