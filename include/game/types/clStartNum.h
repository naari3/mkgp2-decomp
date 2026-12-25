#ifndef GAME_TYPES_CLSTARTNUM_H
#define GAME_TYPES_CLSTARTNUM_H

struct clStartGo : clCTaskInterface {
    /* state: the "GO" popup's steps */
    enum State {
        STATE_ZOOM_IN = 0,
        STATE_FLASH = 1,
        STATE_ZOOM_OUT = 2,
        STATE_DONE = 3
    };
    int layer;
    int state;
    int sprites[2];
    std::auto_ptr<clIntCounter> scale;
    std::auto_ptr<clIntCounter> fade1;
    std::auto_ptr<clIntCounter> fade2;
    clStartGo(int layer_, int id_);
    ~clStartGo();
    void SetVisible(int i, int on) { SpriteHandle_SetActiveFlag(sprites[i], on); }
    void Finish() { delete this; }
    void Update();
    void Draw();
};

struct clStartNum : clCTaskInterface {
    /* state: a countdown number's steps: two halves slide together, flash,
     * then grow and fade */
    enum State {
        STATE_SLIDE_IN = 0,
        STATE_JOIN = 1,
        STATE_FLASH = 2,
        STATE_ZOOM_OUT = 3,
        STATE_DONE = 4
    };
    int layer;
    int state;
    int sprites[3];
    int kind;
    std::auto_ptr<clIntCounter> fade;
    std::auto_ptr<clIntCounter> scale;
    clStartNum(int kind_, int layer_, int id_)
        : clCTaskInterface(id_), layer(layer_), state(0), kind(kind_), fade(new clIntCounter),
          scale(new clIntCounter) {
        if (kind > 3 && kind < 1) {
            kind = 3;
        }
        fade->Set(0x190, 0, 10);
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
