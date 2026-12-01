/* clRecDisp: the race HUD's lap-time panel (total time and one line per lap)
 * and its digit panels. One TU from clRecDisp::Start (0x80246460) to
 * ~DigitListBase (0x80247B8C); the list template code and the static
 * initializer after it stay in their own units for now. Deferred inlining:
 * functions are defined in reverse address order. */
#define RACE_DIGITS_OUTLINE
#include "game/RaceDigitsMatchPrivate.h"
#include "game/RaceDigitGapPrivate.h"
#include "game/RaceDigitListPrivate.h"
#include "game/types/clCDispInterface.h"

class clRecDisp : public clCDispInterface {
public:
    int layer;
    void *sprites[4];
    int state, mode;
    float offset, scale;
    VHolder<FlowFaderF> slide;
    int field30;
    DigitList list;
    DigitOwner main, others[5];
    clRecDisp(int, int);
    virtual ~clRecDisp();
    virtual void Update();
    virtual void Draw();
    virtual void Start(int delay);
    void SetLapTime(int, float);
};

extern "C" {
float lbl_804EE8F0[3][10][2] = {
    { { 0.0f, 0.0f }, { 0.0f, 0.0f }, { 0.0f, 0.0f }, { 0.0f, 0.0f }, { 0.0f, 0.0f }, { 0.0f, 0.0f }, { 0.0f, 0.0f }, { 0.0f, 0.0f }, { 0.0f, 0.0f }, { 0.0f, 0.0f } },
    { { 0.0f, 0.0f }, { 0.0f, 0.0f }, { 0.0f, 0.0f }, { 0.0f, 0.0f }, { 0.0f, 0.0f }, { 0.0f, 0.0f }, { 0.0f, 0.0f }, { 0.0f, 0.0f }, { 0.0f, 0.0f }, { 0.0f, 0.0f } },
    { { 0.0f, 0.0f }, { 0.0f, 0.0f }, { 0.0f, 0.0f }, { 0.0f, 0.0f }, { 0.0f, 0.0f }, { 0.0f, 0.0f }, { 0.0f, 0.0f }, { 0.0f, 4.0f }, { 0.0f, 4.0f }, { 0.0f, 4.0f } }
};
DigitPosition lbl_804EE9E0[2][10] = {
    {
        { 32.0f, 116.0f },
        { 32.0f, 163.0f },
        { 32.0f, 190.0f },
        { 32.0f, 0.0f },
        { 32.0f, 0.0f },
        { 32.0f, 0.0f },
        { 32.0f, 0.0f },
        { 32.0f, 0.0f },
        { 32.0f, 0.0f },
        { 32.0f, 0.0f }
    },
    {
        { 30.0f, 60.0f },
        { 32.0f, 124.0f },
        { 32.0f, 151.0f },
        { 32.0f, 0.0f },
        { 32.0f, 0.0f },
        { 32.0f, 0.0f },
        { 32.0f, 0.0f },
        { 32.0f, 0.0f },
        { 32.0f, 0.0f },
        { 32.0f, 0.0f }
    }
};
const DigitPosition RaceDigitUpdate_rodata_803EF7C0[2][4] = {
    { { 62.0f, 146.0f }, { 62.0f, 99.0f }, { 80.0f, 155.0f }, { 80.0f, 107.0f } },
    { { 62.0f, 106.0f }, { 75.0f, 30.0f }, { 80.0f, 115.0f }, { 105.0f, 50.0f } }
};
const DigitMap RaceDigits_rodata_803EF800 = { { 0, 1, -1, 2, 3, -1, -1, 4, 5, 6 } };
int RaceDigits_data_806D0860[1] = { 0 };
}

DigitListBase::~DigitListBase() { Erase(DigitIter(End()->next),DigitIter(End())); }
DigitList::~DigitList() {}
DigitOwner::DigitOwner() : p(0) {}
DigitOwner::~DigitOwner() throw() { delete p; }

DigitPanel::DigitPanel(int layer_) : layer(layer_),state(-1),variant(0),
    slide(new FlowFaderF(0.0f)),reveal(new FlowFaderI) {
    offset=220.0f; scale=1.0f;
    number=0.0f; position.x=0.0f; position.y=0.0f;
    PreloadResource(0xB3B);
    tweens=new FlowFaderF[10];
    if(!IsRaceStarted()) {
        slide.p->Set(220.0f,0.0f,7);
        for(int i=0;i<10;i++) tweens[i].Set(220.0f,1.0f,7);
        reveal.p->Set(0,10,20);
    } else {
        state=4; offset=0.0f;
        slide.p->Set(0.0f,0.0f,1);
        for(int i=0;i<10;i++) tweens[i].Set(0.0f,0.0f,1);
        reveal.p->Set(0,10,20);
    }
    ResCtrl ctrl;
    fn_80121E10(&ctrl);
    ctrl.flag=0; ctrl.x=0.0f; ctrl.y=0.0f; ctrl.z=1.0f;
    ctrl.resId=0xB53;
    for(int i=0;i<10;i++) {
        sprites[i]=SpriteHandle_CreateDefault(&ctrl,layer);
        SpriteHandle_SetActiveFlag(sprites[i],0);
        SpriteHandle_RecomputeCull(sprites[i]);
    }
    SpriteHandle_SetActiveFlag(sprites[0],0);
}

void DigitPanel::Update() {
    switch(state) {
    case -1:
        if(g_countdownPhase<4) state=0;
        return;
    case 0:
        offset=slide.p->Value(); slide.p->Step(); reveal.p->Step();
        for(int i=0;i<reveal.p->Value();i++) tweens[i].Step();
        if(tweens[9].Done()) { state=1; offset=0.0f; }
        break;
    case 1:
        if(g_countdownPhase<=2) {
            state=2; slide.p->Set(1.0f,1.2f,4);
        }
        break;
    case 2:
        scale=slide.p->Value(); slide.p->Step();
        if(slide.p->Done()) {
            state=3; slide.p->Set(1.2f,1.0f,4); scale=1.2f;
        }
        break;
    case 3:
        scale=slide.p->Value(); slide.p->Step();
        if(slide.p->Done()) { state=4; scale=1.0f; }
        break;
    case 4: break;
    case 5:
        offset=slide.p->Value(); slide.p->Step(); reveal.p->Step();
        for(int i=9;i>=reveal.p->Value();i--) tweens[i].Step();
        if(tweens[0].Done()) {
            state=6; offset=220.0f;
            for(int i=0;i<4;i++) {
                SpriteHandle_SetActiveFlag(sprites[i],0);
                SpriteHandle_RecomputeCull(sprites[i]);
            }
            return;
        }
        break;
    default: return;
    }
    DigitMap map=RaceDigits_rodata_803EF800;
    int style=0;
    if(g_gameMode==1) {
        style=1;
        if(variant==1) style=2;
    }
    int resource;
    for(int i=1;i<10;i++) {
        float size=scale;
        if(style==2) {
            if(map.digits[i]>=0) resource=fn_8020A9EC(map.digits[i],number)+0xBE5;
            else resource=0xBEF;
            if(i>=5) size*=0.7f;
        } else {
            if(map.digits[i]>=0) resource=fn_8020A9EC(map.digits[i],number)+0xB53;
            else resource=0xB5D;
        }
        float value=tweens[i].Value();
        fn_8011F804(sprites[i],position.x+lbl_804EE8F0[style][i][0]-value,position.y+lbl_804EE8F0[style][i][1]);
        fn_8011F744(sprites[i],size,size);
        SpriteLayer_SetResource(sprites[i],resource);
        SpriteHandle_SetActiveFlag(sprites[i],1);
        SpriteHandle_RecomputeCull(sprites[i]);
    }
}

#pragma push
#pragma optimization_level 3
clRecDisp::clRecDisp(int mode_, int layer_) : layer(layer_),state(-1),mode(mode_),
    offset(220.0f),scale(1.0f),slide(new FlowFaderF(0.0f)),field30(0),main(0) {
    PreloadResource(0xB53); PreloadResource(0xBD3);
    if(g_gameMode==1) { PreloadResource(0xBE5); PreloadResource(0xBF1); }
    {
    ResCtrl a;
    a.resId=0xBD3;
    sprites[2]=SpriteHandle_CreateDefault(&a,layer);
    }
    {
    ResCtrl b;
    if(g_gameMode==1) { b.resId=0xBF1; sprites[3]=SpriteHandle_CreateDefault(&b,layer); }
    else { b.resId=0xBD3; sprites[3]=SpriteHandle_CreateDefault(&b,layer); }
    }
    {
    ResCtrl c;
    c.resId=0xB52;
    sprites[0]=SpriteHandle_CreateDefault(&c,layer);
    }
    {
    ResCtrl d;
    d.resId=g_gameMode==1?0xBF0:0xB51;
    sprites[1]=SpriteHandle_CreateDefault(&d,layer);
    }
    for(int i=0;i<4;i++) {
        SpriteHandle_SetActiveFlag(sprites[i],0);
        SpriteHandle_RecomputeCull(sprites[i]);
    }
    int variant=0;
    if(g_gameMode==1) variant++;
    main.Reset(new DigitPanel(layer));
    SetDigitPanelPosition(main.p,lbl_804EE9E0[variant][0]);
    main.p->variant=1;
    others[0].Reset(new DigitPanel(layer));
    SetDigitPanelPosition(others[0].p,lbl_804EE9E0[variant][1]);
    slide.p->Set(220.0f,0.0f,7);
}
#pragma pop

clRecDisp::~clRecDisp() {
    for (int i = 0; i < 4; ++i) SpriteHandle_Destroy(sprites[i]);
    DigitIter end(list.End());
    DigitIter begin(list.first);
    list.Erase(begin, end);
}

extern "C" clRecDisp *fn_80246B78(int mode, int layer) { return new clRecDisp(mode, layer); }

static inline float PositionX(const DigitPosition &src) { return src.x; }
static inline float PositionY(const DigitPosition &src) { return src.y; }
static inline void CopyPosition(DigitPanel *dst, const DigitPosition &src) {
    float x=PositionX(src);
    float y=PositionY(src);
    dst->position.x=x;
    dst->position.y=y;
}
void clRecDisp::SetLapTime(int lap,float input) {
    float value=input;
    LapNode *where;
    int result;
    if(lap>=g_totalLaps) return;
    if(value<0.0f) value=0.0f;
    if(value>599.999f) value=599.999f;
    if(field30==lap) {
        ((LapNode *)list.first)->value=value;
    } else {
        field30=lap;
        where=(LapNode *)list.first;
        fn_80247C3C(&result,&list,&where,&value);
        if(lap<5 && !others[lap].p) {
            others[lap].Reset(new DigitPanel(layer));
            int variant=0;
            if(g_gameMode==1) variant++;
            CopyPosition(others[lap].p, lbl_804EE9E0[variant][lap+1]);
        }
    }
}

static inline RaceDigitIterator LapBegin(DigitList *list) {
    return ((RaceDigitList *)list)->Begin();
}
static inline RaceDigitIterator LapEnd(DigitList *list) {
    return ((RaceDigitList *)list)->Finish();
}
static inline void LapNext(RaceDigitIterator &it) { it.node=it.node->next; }
static inline float LapValue(const RaceDigitIterator &it) { return it.node->value; }
static inline void BeginHidePanel(DigitPanel &panel) {
    if(panel.state<5) {
        panel.state=5;
        panel.slide.p->Set(lbl_806DBF28,lbl_806DBF34,7);
        for(int i=0;i<10;i++) panel.tweens[i].Set(lbl_806DBF28,lbl_806DBF34,7);
        panel.reveal.p->Set(10,0,20);
    }
}
static inline void ShowHudSprites(clRecDisp &hud, int variant) {
    for(int renderIndex=0;renderIndex<4;renderIndex++) {
        float x;
        float y;
        y=RaceDigitUpdate_rodata_803EF7C0[variant][renderIndex].y;
        x=RaceDigitUpdate_rodata_803EF7C0[variant][renderIndex].x-hud.offset;
        fn_8011F744(hud.sprites[renderIndex],hud.scale,hud.scale);
        SpriteHandle_SetActiveFlag(hud.sprites[renderIndex],1);
        fn_8011F804(hud.sprites[renderIndex],x,y);
    }
}
void clRecDisp::Update() {
    int cullIndex;
    switch(state) {
    case -1: if(g_countdownPhase<4) state=0; return;
    case 0:
        offset=slide.p->Value(); slide.p->Step();
        if(slide.p->Done()) { state=1; offset=0.0f; }
        break;
    case 1:
        if(g_countdownPhase<=2) { state=2; slide.p->Set(1.0f,1.2f,4); }
        break;
    case 2:
        scale=slide.p->Value(); slide.p->Step();
        if(slide.p->Done()) {
            state=3; slide.p->Set(1.2f,1.0f,4); scale=1.2f;
        }
        break;
    case 3:
        scale=slide.p->Value(); slide.p->Step();
        if(slide.p->Done()) { state=4; scale=1.0f; }
        break;
    case 4: break;
    case 5:
        offset=slide.p->Value(); slide.p->Step();
        if(slide.p->Done()) {
            state=6; offset=220.0f;
            for(int i=0;i<4;i++) { SpriteHandle_SetActiveFlag(sprites[i],0); SpriteHandle_RecomputeCull(sprites[i]); }
        }
        break;
    case 6: break;
    default: return;
    }
    if(id>0) {
        id--;
        if(id<=0) {
            id=0; state=5;
            slide.p->Set(0.0f,220.0f,7);
            if(main.p) BeginHidePanel(*main.p);
            for(int i=0;i<5;i++) if(others[i].p) BeginHidePanel(*others[i].p);
        }
    }
    int variant=0;
    if(g_gameMode==1) variant=1;
    if(state!=4) ShowHudSprites(*this,variant);
    for(cullIndex=0;cullIndex<4;cullIndex++) SpriteHandle_RecomputeCull(sprites[cullIndex]);
    RaceDigitIterator end=LapEnd(&list);
    RaceDigitIterator node=LapBegin(&list);
    if(main.p) {
        float total=0.0f;
        for(;node.node!=end.node;LapNext(node)) total+=LapValue(node);
        if(total<0.0f) total=0.0f;
        if(total>599.999f) total=599.999f;
        main.p->number=total;
        fn_80247258(main.p);
    }
    node=LapBegin(&list);
    for(int i=0;i<5;i++,LapNext(node)) {
        if(others[i].p) {
            float value=LapValue(node);
            if(value<0.0f) value=0.0f;
            if(value>599.999f) value=599.999f;
            others[i].p->number=value;
            fn_80247258(others[i].p);
        }
    }
}

void clRecDisp::Draw() { if (state == 6) return; }
void clRecDisp::Start(int delay) { if (state < 5) id = delay + 1; }
