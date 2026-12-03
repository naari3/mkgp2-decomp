#ifndef GAME_TYPES_CLSTARTNUM_H
#define GAME_TYPES_CLSTARTNUM_H

struct clStartGo : clCTaskInterface {
    int layer;
    int state;
    int sprites[2];
    VHolder<clIntCounter> scale;
    VHolder<clIntCounter> fade1;
    VHolder<clIntCounter> fade2;
    clStartGo(int layer_, int id_);
    ~clStartGo();
    void Finish() { delete this; }
    void Update();
    void Draw();
};

struct clStartNum : clCTaskInterface {
    int layer;
    int state;
    int sprites[3];
    int kind;
    VHolder<clIntCounter> fade;
    VHolder<clIntCounter> scale;
    clStartNum(int kind_, int layer_, int id_)
        : clCTaskInterface(id_), layer(layer_), state(0), kind(kind_), fade(new clIntCounter),
          scale(new clIntCounter) {
        if (kind > 3 && kind < 1) {
            kind = 3;
        }
        TweenI_Set(fade.p, 0x190, 0, 10);
        {
            ResCtrl rc;
            rc.resId = kind + 0x13A2;
            sprites[0] = SpriteHandle_CreateDefault(&rc, layer);
            sprites[1] = SpriteHandle_CreateDefault(&rc, layer);
            rc.mode = 3;
            sprites[2] = SpriteHandle_CreateDefault(&rc, layer);
            SpriteHandle_SetActiveFlag(sprites[2], 0);
        }
    }
    ~clStartNum();
    void Finish() { delete this; }
    void Update();
    void Draw();
};

#endif
