#include "game/types/clMrrFace.h"

extern "C" {
extern void PreloadResource(int);
extern void *GetEnemyParam(void);
extern int *AI_GetItemList(void *, int, int, int, int);
extern int fn_8023DBEC(int);
extern int g_gameMode, g_cupId, g_roundIndex;

}

#include "game/types/VObject.h"
#define CLCDISPINTERFACE_WEAK_TABLE
#include "game/types/clCDispInterface.h"

extern "C" {
extern const float lbl_806DBE64, lbl_806DBE60;
extern const double lbl_806DBE68;
void DebugPrintf(const char *, ...);
double sin(double);
double cos(double);
double atan2(double, double);
void Dummy__12clFaceEffectFv(void *, unsigned char);
}

/* Rival faces above the course bar ("clMrrDisp2::calcCenter error."). */
class clMrrDisp2 : public clCDispInterface {
public:
    int layer;
    int state;
    unsigned char active;
    VHolder<clFloatCounter> fade;
    RivalPath *path;
    int order[8];
    RivalRender *karts[8];
    clMrrFace *markers[8];
    clMrrDisp2(int layer_) : layer(layer_), state(-1), active(1),
        fade(new clFloatCounter(lbl_806DBE64)), path(0) {
        for (int i=0; i<8; ++i) {
            order[i]=i; karts[i]=0; markers[i]=0;
        }
        fade.p->Set(lbl_806DBE60, lbl_806DBE60, 1);
    }
    virtual ~clMrrDisp2();
    virtual void Update();
    virtual void Draw();
    virtual void Start(int delay);
};

extern "C" {
void clMrrDisp2_UpdateFaces(clMrrDisp2 *);
float clMrrDisp2_CalcCenter(clMrrDisp2 *, int, const RivalPosition *);
}


#include "game/ItemPanelDrawPrivate.h"
static inline void DrawPanelItem(ItemPanel *self,float x,float y,float scale) {
    unsigned char visible=self->enabled;
    int item=ItemUseStats_GetItemIdIfFlag15(self->kart->stats);
    if (item>-1) {
        if (self->item) delete self->item;
        self->item=new PanelItem(self->kart,item,self->layer);
    } else if (KartMovement_GetCurrentItemId(self->kart)==-1) {
        delete self->item; self->item=0;
    }
    if (self->item) {
        if (self->item->state==5) { delete self->item; self->item=0; }
        else {
            self->item->SetPos(x,y);
            self->item->scale=scale;
            Draw__9clMrrItemFUc(self->item,visible);
        }
    }
}

/* Offsets of the face parts, scaled with the face. */
extern "C" const float ItemPanelDraw_rodata_803EF5B0[12] = {
    0.0f, 0.0f, 0.0f, -49.0f, 0.0f, -49.0f, 0.0f, -49.0f,
    27.0f, -24.0f, 0.0f, -49.0f
};

#include "game/FlowScene.h"
extern "C" void SpriteHandle_DrawOnce(ResCtrl *, int);
#include "game/types/clMrrCaution.h"
struct PulseOwner {
    void *vt;
    int kart, layer;
    unsigned char visible, pad[0x23];
    clMrrCaution *pulse;
};
extern "C" const float lbl_806DBEBC;

clMrrCaution::~clMrrCaution() {}

clMrrFace::~clMrrFace() {
    if (field38) { delete (VObject *)field38; field38 = 0; }
    if (other) { delete (VObject *)other; other = 0; }
    if (field34) { delete (VObject *)field34; field34 = 0; }
    if (field30) { delete (VObject *)field30; field30 = 0; }
}

extern "C" void ItemPanel_DrawCaution(ItemPanel *owner, float x, float y, float scale) {
    PulseOwner *self = (PulseOwner *)owner;
    unsigned char visible = self->visible;
    if (scale <= 1.0f && scale >= lbl_806DBEBC) {
        if (!self->pulse) self->pulse = new clMrrCaution(self->kart,self->layer);
    } else {
        if (self->pulse) { delete (VObject *)self->pulse; self->pulse = 0; }
    }
    if (self->pulse) {
        self->pulse->SetPosition(x,y);
        self->pulse->scale=scale;
        self->pulse->Draw(visible);
    }
}

#pragma push
#pragma opt_lifetimes off
extern "C" void ItemPanel_Draw(ItemPanel *self) {
    unsigned char saved=self->enabled;
    unsigned char visible=saved;
    float x=self->x, y=self->y, scale=self->scale;
    if (PanelSuppressed(self->kart)==1) { self->enabled=0; visible=0; }
    ResCtrl rc;
    int layer=self->layer;
    ResCtrl_Clear(&rc);
    rc.resId=0xC2E;
    rc.Show(ItemPanelDraw_rodata_803EF5B0[0]*scale+x,ItemPanelDraw_rodata_803EF5B0[1]*scale+y,lbl_806DBE90);
    rc.SetScale(scale);
    if (visible) SpriteHandle_DrawOnce(&rc,layer);
    if (self->overlay!=-1) {
        ResCtrl overlay;
        ResCtrl_Clear(&overlay);
        overlay.resId=self->overlay;
        overlay.Show(ItemPanelDraw_rodata_803EF5B0[2]*scale+x,ItemPanelDraw_rodata_803EF5B0[3]*scale+y,lbl_806DBE90);
        overlay.SetScaleXY(scale*lbl_806D6DE4,scale*lbl_806D6DE8);
        if (visible) SpriteHandle_DrawOnce(&overlay,layer);
    }
    if (self->extra!=-1) {
        ResCtrl extra;
        extra.resId=self->extra;
        extra.Show(ItemPanelDraw_rodata_803EF5B0[10]*scale+x,ItemPanelDraw_rodata_803EF5B0[11]*scale+y,lbl_806DBE90);
        extra.SetScaleXY(lbl_806DBEB0*scale,lbl_806DBEB4*scale);
        if (visible) SpriteHandle_DrawOnce(&extra,self->layer);
    }
    float px=ItemPanelDraw_rodata_803EF5B0[4]*self->scale+x;
    float py=ItemPanelDraw_rodata_803EF5B0[5]*self->scale+y;
    float size;
    if (self->overlay<0) size=self->scale;
    else if (self->variant==0) {
        size=lbl_806DBEB0*self->scale;
        py-=lbl_806DBEB8*self->scale;
    } else size=lbl_806DBEB0*self->scale;
    ResCtrl_Clear(&rc);
    rc.resId=self->icon;
    rc.Show(px,py,lbl_806DBE90);
    rc.SetScale(size);
    if (visible) SpriteHandle_DrawOnce(&rc,self->layer);
    ItemPanel_DrawCaution(self,ItemPanelDraw_rodata_803EF5B0[4]*scale+x,ItemPanelDraw_rodata_803EF5B0[5]*scale+y,scale);
    ItemPanel_DrawCaution(self,ItemPanelDraw_rodata_803EF5B0[4]*scale+x,ItemPanelDraw_rodata_803EF5B0[5]*scale+y,scale);
    float mx=ItemPanelDraw_rodata_803EF5B0[6]*scale+x;
    float my=ItemPanelDraw_rodata_803EF5B0[7]*scale+y;
    if (self->mark) {
        DrawPanelMark(self,self->enabled,mx,my,scale);
    }
    x=ItemPanelDraw_rodata_803EF5B0[8]*scale+x;
    px=ItemPanelDraw_rodata_803EF5B0[9]*scale+y;
    DrawPanelItem(self,x,px,scale);
    if (PanelSuppressed(self->kart)==1) self->enabled=saved;
}
#pragma pop

clMrrDisp2::~clMrrDisp2() {
    for (int i=7; i>=0; --i) {
        if (markers[i]) { delete markers[i]; markers[i]=0; }
        karts[i]=0;
    }
}

extern "C" clMrrDisp2 *clMrrDisp2_Create(int layer) { return new clMrrDisp2(layer); }

extern "C" void clMrrDisp2_Load(void) {
    int round, cup, mode;
    int *items;
    int i;
    PreloadResource(0xC49);
    PreloadResource(0xC2E);
    PreloadResource(0xC2D);
    PreloadResource(0x1CD3);
    PreloadResource(0x1CD4);
    PreloadResource(0x1CD6);
    if (g_gameMode != 1) {
        for (i = 0; i < 5; ++i) {
            round = g_roundIndex;
            cup = g_cupId;
            mode = g_gameMode;
            items = AI_GetItemList(GetEnemyParam(), mode, cup, round, i);
            while (*items != -1) {
                PreloadResource(fn_8023DBEC(*items));
                ++items;
            }
        }
    }
}

extern "C" void clMrrDisp2_SetPath(clMrrDisp2 *self, RivalPath *path) {
    if (path) {
        self->path = path;
        RivalRender *kart;
        for (int i = 0; i < 8; ++i) {
            RivalPathEntry *entry = PathManager_GetEntrySubStruct(path, i);
            if (!entry || entry->id == -1) continue;
            kart = entry->kart;
            if (!kart) continue;
            int slot = kart->slot;
            if (slot == GetDisplayBufferIndex()) continue;
            self->karts[i] = kart;
            if (kart->character > -1 && kart->character < 13) {
                self->markers[i] = new clMrrFace(kart, self->layer);
            }
        }
    }
}

#pragma push
static inline void SetPosition(clMrrFace *p, float x, float y) { p->x = x; p->y = y; }

static inline float AddOffset(float value, float offset) {
    value = value + offset;
    return value;
}
#pragma pop

static inline float Complement(float value) {
    value = 1.0f - value;
    return value;
}

static inline float ScaleFromOffset(float offset, float range, float factor, float bias) {
    range = offset / range;
    range = Complement(range);
    range = factor * range;
    range = range + bias;
    return range;
}

extern "C" void clMrrDisp2_UpdateFaces(clMrrDisp2 *self) {
    float value;
    float offset;
    float fade = Tween_GetValue(self->fade.p);
    void *player = GetPlayerCarObject();
    if (player) {
        RivalPosition position;
        float *matrix = CarObject_GetTransformMatrix(player);
        position.x = matrix[12];
        position.y = matrix[13];
        position.z = matrix[14];
        RivalPath *path = self->path;
        int total = Path_GetTotalCount(path);
        int nearest = Waypoint_FindNearest(path, 0, position.x, position.y, position.z, lbl_806DBE80);
        float playerDistance = clMrrDisp2_CalcCenter(self, nearest, &position);
        int delta[8];
        float y = lbl_806DBE84 + fade;
        for (int i = 0; i < 8; ++i) {
            unsigned char active = 0;
            if (self->karts[i]) {
                RivalPosition other;
                float *m = KartDriver_GetKartRootMtx(self->karts[i]);
                other.x = m[3];
                other.y = m[7];
                other.z = m[11];
                int otherNearest = Waypoint_FindNearest(path, 0, other.x, other.y, other.z, lbl_806DBE80);
                float otherDistance = clMrrDisp2_CalcCenter(self, otherNearest, &other);
                delta[i] = nearest - otherNearest;
                while (delta[i] >= total) delta[i] -= total;
                while (delta[i] <= -total) delta[i] += total;
                if (CarObject_GetRenderObj(player)->lap < self->karts[i]->lap && delta[i] < 0) delta[i] += total;
                float ratio = (120.0f - (otherDistance - playerDistance)) / 120.0f;
                float x = 261.0f * ratio;
                float scale = ScaleFromOffset((float)(delta[i] - 1), 29.0f, 0.6f, 0.4f);
                /* fakematch (leversweep inline-to-named-locals): natural code is
                 * x = AddOffset(x, 46.0f); function-scope value/offset are named
                 * locals, numbered below the frontend temps (regalloc_patterns 38). */
                value = x;
                offset = 46.0f;
                value = value + offset;
                x = value;
                self->markers[i]->scale = scale;
                if (delta[i] <= 30 && delta[i] >= 1 && x >= 46.0f && x <= 568.0f && self->karts[i]->active != 0) active = 1;
                SetPosition(self->markers[i], x, y);
                if (!self->active) active = 0;
                self->markers[i]->active = active;
            } else {
                delta[i] = 5000;
            }
        }
        self->order[0] = 0;
        self->order[1] = 1;
        self->order[2] = 2;
        self->order[3] = 3;
        self->order[4] = 4;
        self->order[5] = 5;
        self->order[6] = 6;
        self->order[7] = 7;
        int a, b;
        for (int i = 0; i < 7; ++i) {
            for (int j = i; j < 8; ++j) {
                a = self->order[i];
                b = self->order[j];
                if (delta[a] < delta[b]) {
                    self->order[i] = b;
                    self->order[j] = a;
                }
            }
        }
    }
}

static inline float Root(float x) {
    if (x > 0.0f) {
        double guess = __frsqrte(x);
        guess = 0.5 * guess * (3.0 - guess * guess * x);
        guess = 0.5 * guess * (3.0 - guess * guess * x);
        guess = 0.5 * guess * (3.0 - guess * guess * x);
        volatile float result = (float)(x * guess);
        x = result;
    }
    return x;
}
struct RivalVector {
    float x,y,z;
    RivalVector(float a, float b, float c) : x(a), y(b), z(c) {}
    RivalVector(const RivalVector &v) : x(v.x), y(v.y), z(v.z) {}
    /* fakematch (projection copy): keeping the inputs live through the copy
     * gives GC/1.3.2 the target load order and FPRs for the scaled vector.
     * natural: copy end, then scale its components in place. */
    RivalVector(float a, float b, float c, float scale) : x(a), y(b), z(c) {
        x = a * scale;
        y = b * scale;
        z = c * scale;
    }
    ~RivalVector() {}
    void Sub(const RivalVector &v) { x -= v.x; y -= v.y; z -= v.z; }
    float Length() const { float xx=x*x; float yy=y*y; float zz=z*z; float xy=xx+yy; return Root(zz+xy); }
    float Dot(const RivalVector &v) const { float xx=x*v.x; float yy=y*v.y; float zz=z*v.z; float xy=xx+yy; return zz+xy; }
};
static inline float AngleSin(double angle) { return (float)sin(angle); }
static inline float AngleCos(double angle) { return (float)cos(angle); }
static inline float RotatedAngle(float ax, float az, float bx, float bz, double angle) {
    float x = ax - bx;
    float z = az - bz;
    float s = AngleSin(angle);
    float c = AngleCos(angle);
    return (float)atan2(x*c-z*s, x*s+z*c);
}
static inline RivalPath *PathOf(clMrrDisp2 *self) { return self->path; }
#pragma push
extern "C" float clMrrDisp2_CalcCenter(clMrrDisp2 *self, int index, const RivalPosition *position) {
    RivalPath *path = PathOf(self);
    int total = Path_GetTotalCount(path);
    /* `long`: the advanced index becomes its own temp numbered above `position`
       (regalloc_patterns 95); with `int` it stays the parameter and r28/r29 swap. */
    long i = index;
    long old = i;
    i = (i + 1) % total;
    RivalWaypoint *a = Path_GetWaypointPtr(path, old);
    RivalWaypoint *b = Path_GetWaypointPtr(path, i);
    if (!a || !b) {
        DebugPrintf("clMrrDisp2::calcCenter error.\n");
        return 0.0f;
    }
    float angle = RotatedAngle(a->x, a->z, b->x, b->z, lbl_806DBE68);
    float side = RotatedAngle(a->x, a->z, position->x, position->z, angle);
    RivalVector end(b->x, b->y, b->z);
    RivalVector start(a->x, a->y, a->z);
    RivalVector point(position->x, position->y, position->z);
    end.Sub(start);
    point.Sub(start);
    RivalVector offset(point);
    float amount = point.Dot(end) / (end.Length() * end.Length());
    RivalVector projection(end.x, end.y, end.z, amount);
    offset.Sub(projection);
    float distance = offset.Length();
    if (side < 0.0f) distance = -distance;
    return distance;
}
#pragma pop

static inline void LoadRivalResources() {
    ReleaseResource(0xc2e);
    ReleaseResource(0xc2d);
    ReleaseResource(0x1cd3);
    ReleaseResource(0x1cd4);
    ReleaseResource(0x1cd6);
    if (g_gameMode != 1) {
        int *p;
        int mode, cup, round, i;
        for (i = 0; i < 5; ++i) {
            round = g_roundIndex;
            cup = g_cupId;
            mode = g_gameMode;
            p = AI_GetItemList(GetEnemyParam(), mode, cup, round, i);
            while (*p != -1) {
                ReleaseResource(fn_8023DBEC(*p));
                ++p;
            }
        }
    }
}

void clMrrDisp2::Update() {
    switch (state) {
    case -1:
        if (g_countdownPhase < 4) {
            state = 0;
            Tween_Set(fade.p, 7, lbl_806DBE60, lbl_806DBE64);
        }
        break;
    case 0:
        if (fade.p->Done()) state = 1;
        break;
    case 1:
        break;
    case 2:
        state = 3;
        break;
    case 3:
        LoadRivalResources();
        return;
    default:
        return;
    }
    if (id >= 0) {
        --id;
        if (id == 0) {
            state = 2;
            Tween_Set(fade.p, 7, lbl_806DBE64, lbl_806DBE60);
        }
    }
    clMrrDisp2_UpdateFaces(this);
    for (int i = 0; i < 8; ++i) {
        clMrrFace *p = markers[order[i]];
        if (p) ItemPanel_Draw((ItemPanel *)p);
    }
    fade.p->Step();
}

void clMrrDisp2::Draw() {
    int i;
    for (i = 0; i < 8; ++i) {
        clMrrFace *face = markers[order[i]];
        if (face) {
            void *display = face->other;
            unsigned char enabled = face->active;
            if (display) Dummy__12clFaceEffectFv(display, enabled);
        }
    }
}

void clMrrDisp2::Start(int) {
    if (state < 2) state = 2;
}
