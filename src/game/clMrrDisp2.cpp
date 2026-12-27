/* clMrrDisp2 (the rival mirror: faces, item panel, caution) and clMrrItem
 * (the item-use gauge), 0x80242DEC..0x80245700: one TU, they share one
 * float pool. -inline deferred emits the functions in reverse source order,
 * so clMrrItem (the later addresses) comes first. */
#include "game/types/PathManager.h"
#include "game/types/clMrrItem.h"
#include "game/types/clCarObject.h"
#include "game/GameIds.h"

/* The burst marker a clMrrItem spawns; only this file builds one. */
struct clMrrItemEffect {
    virtual ~clMrrItemEffect();
    int layer;
    float x,y,scale;
    bool Draw(unsigned char);
    void SetPosition(float px, float py) { x=px; y=py; }
    std::auto_ptr<clFloatCounter> fade, size;
    std::auto_ptr<clIntCounter> alpha;
    clMrrItemEffect(int l) : layer(l), x(0.0f), y(0.0f), scale(1.0f),
        fade(new clFloatCounter(0.0f)), size(new clFloatCounter(0.0f)), alpha(new clIntCounter) {
        fade->Set(0.0f, 1.0f, 10);
        size->Set(0.0f, 1.5707964f, 20);
        alpha->Set(0,255,10);
    }
};
extern "C" {
#include "game/SpriteHandle.h"
}
inline void MrrTweenTick(clCounterInterface *t) {
    t->frame++;
    short limit = t->duration;
    if (t->frame >= limit) t->frame = limit;
}
static inline unsigned int MaskColor(int value) {
    int mask = -256;
    return value | mask;
}
clMrrItemEffect::~clMrrItemEffect() {}

bool clMrrItemEffect::Draw(unsigned char draw) {
    bool result = 1;
    ResCtrl c;
    int layer = this->layer;
    float scale = this->scale * this->fade->Value();
    ResCtrl_Clear(&c);
    c.resId = 0x1CD3;
    float x = this->x;
    float y = this->y;
    /* Written out, not c.Show(x,y,1.0f): the function then has 33 statements
     * and automatic inlining (limit 30) leaves it out of line, as in the
     * target. */
    c.flag = 1;
    c.x = x;
    c.y = y;
    c.z = 1.0f;
    c.SetScale(scale);
    c.rotation = this->size->Value();
    c.blendMode = 1;
    c.blendSrc = 1;
    c.blendDst = 1;
    unsigned int color = (unsigned char)this->alpha->Value();
    c.SetColor((color << 24) | (color << 16) | (color << 8) | 255);
    if (draw) SpriteHandle_DrawOnce(&c, layer);
    MrrTweenTick(this->fade.get());
    MrrTweenTick(this->size.get());
    MrrTweenTick(this->alpha.get());
    if (this->fade->frame >= this->fade->duration) {
        if (1.0f == this->fade->Value()) {
            this->fade->Set(1.0f, 0.0f, 10);
            this->alpha->Set(255, 0, 10);
        } else
            result = 1;
    }
    return result;
}

clMrrItem::clMrrItem(KartDriver *o, int id, int l)
 : owner(o), layer(l), state(STATE_APPEAR), item(Item_GetResourceId(id)),
 cat568(ItemUseStats_GetCountCat5_6_8(owner->itemStats)),
 cat79(ItemUseStats_GetCountCat7_9(owner->itemStats)),
 bananas(ItemUseStats_GetCountBanana(owner->itemStats)),
 shells(ItemUseStats_GetCountShell(owner->itemStats)), category(0),
 x(0.0f), y(0.0f), scale(1.0f), fade(new clFloatCounter(0.0f)),
 alpha(new clIntCounter), size(new clFloatCounter(0.0f)), color(new clIntCounter),
 flash(new clIntCounter), offset(new clFloatCounter(0.0f)), burst(0) {
 fade->Set(0.0f, 1.5f,8);
 alpha->Set(255,255,8);
 size->Set(0.0f,1.5f,8);
 color->Set(255,255,8);
 flash->Set(0,0,1);
 offset->Set(0.0f,0.0f,1);
}

clMrrItem::~clMrrItem() {
    delete burst;
    burst = 0;
}

void clMrrItem::Trigger() {
    if (this->state < STATE_GONE) {
        ItemUseStats *s = this->owner->itemStats;
        if (ItemUseStats_GetUsedItemId(s) > 0) {
            int a = ItemUseStats_GetCountCat5_6_8(s);
            int b = ItemUseStats_GetCountCat7_9(s);
            int c = ItemUseStats_GetCountBanana(s);
            int d = ItemUseStats_GetCountShell(s);
            if (a > this->cat568) {
                this->category = 1;
                this->cat568 = a;
            }
            if (b > this->cat79) {
                this->category = 2;
                this->cat79 = b;
            }
            if (c > this->bananas) {
                this->category = 3;
                this->bananas = c;
            }
            if (d > this->shells) {
                this->category = 3;
                this->shells = d;
            }
            this->fade->Set(1.0f, 1.5f, 10);
            this->alpha->Set(255, 255, 1);
            this->size->Set(1.0f, 2.0f, 10);
            this->color->Set(255, 255, 1);
            if (!this->burst) this->burst = new clMrrItemEffect(this->layer);
            this->state = STATE_POP;
        }
    }
}

void clMrrItem::Update() {
    this->fade->Step();
    this->alpha->Step();
    this->size->Step();
    this->color->Step();
    this->flash->Step();
    this->offset->Step();
    if (this->fade->Done()) {
        float v = this->fade->Value();
        switch (this->state) {
        case STATE_APPEAR: {
            if (1.5f == v) {
                this->fade->Set(1.5f, 1.0f, 8);
                this->size->Set(1.5f, 1.0f, 8);
            } else {
                this->fade->Set(1.0f, 1.0f, 1);
                this->size->Set(1.0f, 1.0f, 1);
                this->state = STATE_IDLE;
            }
            break;
        }
        case STATE_POP: {
            if (1.5f == v) {
                switch (this->category) {
                case 1:
                    this->fade->Set(1.5f, 1.0f, 10);
                    this->size->Set(2.0f, 1.0f, 10);
                    this->offset->Set(0.0f, (-59.0f), 10);
                    break;
                case 3:
                    this->fade->Set(1.5f, 1.0f, 10);
                    this->size->Set(2.0f, 1.0f, 10);
                    break;
                default:
                    this->fade->Set(1.5f, 1.0f, 10);
                    this->size->Set(2.0f, 1.0f, 10);
                    this->alpha->Set(255, 255, 17);
                    this->offset->Set(0.0f, 32.0f, 10);
                    break;
                }
            } else {
                switch (this->category) {
                case 1:
                    this->fade->Set(1.0f, 1.2f, 10);
                    this->size->Set(1.0f, 1.2f, 10);
                    this->flash->Set(0, 255, 10);
                    this->offset->Set((-59.0f), (-59.0f), 1);
                    this->state = STATE_PULSE;
                    break;
                case 3:
                    this->fade->Set(1.0f, 1.2f, 10);
                    this->size->Set(1.0f, 1.2f, 10);
                    this->flash->Set(0, 255, 10);
                    this->state = STATE_PULSE;
                    break;
                default:
                    this->fade->Set(1.0f, 1.0f, 1);
                    this->size->Set(1.0f, 1.0f, 1);
                    this->alpha->Set(0, 0, 1);
                    this->offset->Set(32.0f, 32.0f, 1);
                    this->state = STATE_GONE;
                    break;
                }
            }
            break;
        }
        case STATE_UNUSED4:
        case STATE_GONE: break;
        case STATE_PULSE:
            if (1.2f == v) {
                this->fade->Set(1.2f, 1.0f, 10);
                this->size->Set(1.2f, 1.0f, 10);
                this->flash->Set(255, 0, 10);
            } else {
                this->fade->Set(1.0f, 1.2f, 10);
                this->size->Set(1.0f, 1.2f, 10);
                this->flash->Set(0, 255, 10);
            }
            break;
        }
    }
    if (this->alpha->Done()) {
        int v = this->alpha->Value();
        if (this->state == STATE_POP && this->category == 2 && v == 255) this->alpha->Set(255, 0, 3);
    }
}

void clMrrItem::Draw(unsigned char visible) {
    Trigger();
    if (this->state == STATE_POP || this->state == STATE_PULSE) {
        unsigned char changed = 0;
        ItemUseStats *stats = this->owner->itemStats;
        int count = ItemUseStats_GetCountCat5_6_8(stats);
        int banana = ItemUseStats_GetCountBanana(stats);
        int shell = ItemUseStats_GetCountShell(stats);
        switch (this->category) {
        case 1:
            if (count < this->cat568) {
                this->cat568 = count;
                changed = 1;
            }
            break;
        case 2:
        default: goto draw;
        case 3:
            if (banana < this->bananas) {
                changed = 1;
                this->bananas = banana;
            }
            if (shell < this->shells) {
                changed = 1;
                this->shells = shell;
            }
            break;
        }
        if (changed) {
            this->category = 4;
            this->fade->Set(0.0f, 0.0f, 1);
            this->size->Set(0.0f, 0.0f, 1);
            this->flash->Set(0, 0, 1);
            this->state = STATE_GONE;
        }
    }
draw:
    ResCtrl r;
    int layer = this->layer;
    float scale = this->scale;
    float offset = this->offset->Value();
    if (this->burst) {
        this->burst->SetPosition(this->x, offset * scale + this->y);
        this->burst->scale = scale;
        if (!this->burst->Draw(visible)) {
            delete this->burst;
            this->burst = 0;
        }
    }
    {
        float size = scale * this->fade->Value();
        ResCtrl_Clear(&r);
        r.resId = 0xc2d;
        offset = offset * scale;
        r.Show(this->x, this->y + offset, 1.0f);
        r.SetScale(size);
        r.SetColor(MaskColor(this->alpha->Value()));
        if (visible) SpriteHandle_DrawOnce(&r, layer);
    }
    {
        float size = scale * this->size->Value();
        ResCtrl_Clear(&r);
        r.resId = this->item;
        r.Show(this->x, this->y + offset, 1.0f);
        r.SetScale(size);
        r.SetColor(MaskColor(this->color->Value()));
        if (visible) SpriteHandle_DrawOnce(&r, layer);
        r.mode = 3;
        r.SetColor(MaskColor(this->flash->Value()));
        if (visible) SpriteHandle_DrawOnce(&r, layer);
    }
    Update();
}

/* ---- clMrrDisp2 ---- */
#include "game/types/clMrrFace.h"

extern "C" {
#include "game/clGame.h"

}

#include "game/types/VObject.h"
#define CLCDISPINTERFACE_WEAK_TABLE
#include "game/types/clCDispInterface.h"

extern "C" {
#include "game/Debug.h"
#include "game/types/math_fns.h"
}

#include "game/types/clMrrDisp2.h"

extern "C" {


}

#include "game/ItemPanelDrawPrivate.h"
static inline void DrawPanelItem(clMrrFace *self, float x, float y, float scale) {
    unsigned char visible = self->active;
    int item = ItemUseStats_GetEquippedItemId(self->render->itemStats);
    if (item > -1) {
        if (self->item) delete self->item;
        self->item = new clMrrItem(self->render, item, self->layer);
    } else if (KartMovement_GetCurrentItemId(self->render) == -1) {
        delete self->item;
        self->item = 0;
    }
    if (self->item) {
        if (self->item->state == clMrrItem::STATE_GONE) {
            delete self->item;
            self->item = 0;
        } else {
            self->item->SetPos(x, y);
            self->item->scale = scale;
            self->item->Draw(visible);
        }
    }
}

/* Offsets of the face parts, scaled with the face. */
extern "C" const float g_itemPanelFacePartOffsets[12] = {
    0.0f, 0.0f, 0.0f, -49.0f, 0.0f, -49.0f, 0.0f, -49.0f,
    27.0f, -24.0f, 0.0f, -49.0f
};

#include "game/FlowScene.h"
#include "game/types/clMrrCaution.h"

clMrrCaution::~clMrrCaution() {}

clMrrFace::~clMrrFace() {
    if (item) {
        delete item;
        item = 0;
    }
    if (mark) {
        delete mark;
        mark = 0;
    }
    if (unusedObject) {
        delete unusedObject;
        unusedObject = 0;
    }
    if (caution) {
        delete caution;
        caution = 0;
    }
}

extern "C" void ItemPanel_DrawCaution(clMrrFace *owner, float x, float y, float scale) {
    clMrrFace *self = owner;
    unsigned char visible = self->active;
    if (scale <= 1.0f && scale >= 0.95f) {
        if (!self->caution) self->caution = new clMrrCaution((int)self->render, self->layer);
    } else {
        if (self->caution) {
            delete self->caution;
            self->caution = 0;
        }
    }
    if (self->caution) {
        self->caution->SetPosition(x, y);
        self->caution->scale = scale;
        self->caution->Draw(visible);
    }
}

extern "C" void ItemPanel_Draw(clMrrFace *self) {
    unsigned char saved = self->active;
    unsigned char visible = saved;
    float x = self->x, y = self->y, scale = self->scale;
    float itemX, px, itemY, py, size;
    if (PanelSuppressed(self->render) == 1) {
        self->active = 0;
        visible = 0;
    }
    ResCtrl rc;
    int layer = self->layer;
    ResCtrl_Clear(&rc);
    rc.resId = 0xC2E;
    rc.Show(g_itemPanelFacePartOffsets[0] * scale + x, g_itemPanelFacePartOffsets[1] * scale + y, 1.0f);
    rc.SetScale(scale);
    if (visible) SpriteHandle_DrawOnce(&rc, layer);
    if (self->alias != -1) {
        ResCtrl overlay;
        ResCtrl_Clear(&overlay);
        overlay.resId = self->alias;
        overlay.Show(g_itemPanelFacePartOffsets[2] * scale + x, g_itemPanelFacePartOffsets[3] * scale + y, 1.0f);
        overlay.SetScaleXY(scale * g_faceIconScaleX, scale * g_faceIconScaleY);
        if (visible) SpriteHandle_DrawOnce(&overlay, layer);
    }
    if (self->texture != -1) {
        ResCtrl extra;
        extra.resId = self->texture;
        extra.Show(g_itemPanelFacePartOffsets[10] * scale + x, g_itemPanelFacePartOffsets[11] * scale + y, 1.0f);
        extra.SetScaleXY(0.7111111f * scale, 0.7155963f * scale);
        if (visible) SpriteHandle_DrawOnce(&extra, self->layer);
    }
    px = g_itemPanelFacePartOffsets[4] * self->scale + x;
    py = g_itemPanelFacePartOffsets[5] * self->scale + y;
    if (self->alias < 0)
        size = self->scale;
    else if (self->flip == 0) {
        size = 0.7111111f * self->scale;
        py -= 10.0f * self->scale;
    } else
        size = 0.7111111f * self->scale;
    ResCtrl_Clear(&rc);
    rc.resId = self->resource;
    rc.Show(px, py, 1.0f);
    rc.SetScale(size);
    if (visible) SpriteHandle_DrawOnce(&rc, self->layer);
    ItemPanel_DrawCaution(self, g_itemPanelFacePartOffsets[4] * scale + x, g_itemPanelFacePartOffsets[5] * scale + y,
                          scale);
    ItemPanel_DrawCaution(self, g_itemPanelFacePartOffsets[4] * scale + x, g_itemPanelFacePartOffsets[5] * scale + y,
                          scale);
    float mx = g_itemPanelFacePartOffsets[6] * scale + x;
    float my = g_itemPanelFacePartOffsets[7] * scale + y;
    if (self->mark) {
        DrawPanelMark(self, self->active, mx, my, scale);
    }
    itemX = g_itemPanelFacePartOffsets[8] * scale + x;
    itemY = g_itemPanelFacePartOffsets[9] * scale + y;
    DrawPanelItem(self, itemX, itemY, scale);
    if (PanelSuppressed(self->render) == 1) self->active = saved;
}

clMrrDisp2::~clMrrDisp2() {
    for (int i = 7; i >= 0; --i) {
        if (markers[i]) {
            delete markers[i];
            markers[i] = 0;
        }
        karts[i] = 0;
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
    if (g_gameMode != GAMEMODE_TA) {
        for (i = 0; i < 5; ++i) {
            round = g_roundIndex;
            cup = g_cupId;
            mode = g_gameMode;
            items = AI_GetItemList(GetEnemyParam(), mode, cup, round, i);
            while (*items != -1) {
                PreloadResource(Item_GetResourceId(*items));
                ++items;
            }
        }
    }
}

void clMrrDisp2::SetPath(PathManager *path) {
    if (path) {
        this->path = path;
        KartDriver *kart;
        for (int i = 0; i < 8; ++i) {
            PathEntry *entry = path->GetEntry(i);
            if (!entry || entry->node == -1) continue;
            kart = entry->kart;
            if (!kart) continue;
            int slot = kart->slot;
            if (slot == GetDisplayBufferIndex()) continue;
            this->karts[i] = kart;
            if (kart->chara > -1 && kart->chara < CHARA_COUNT) {
                this->markers[i] = new clMrrFace(kart, this->layer);
            }
        }
    }
}

static inline void SetPosition(clMrrFace *p, float x, float y) {
    p->x = x;
    p->y = y;
}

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

void clMrrDisp2::UpdateFaces() {
    float fade = Tween_GetValue(this->fade.get());
    clCarObject *player = GetPlayerCarObject();
    if (player) {
        RivalPosition position;
        float *matrix = player->GetTransformMatrix();
        position.x = matrix[12];
        position.y = matrix[13];
        position.z = matrix[14];
        PathManager *path = this->path;
        int total = Path_GetTotalCount(path);
        int nearest = Waypoint_FindNearest(path, 0, position.x, position.y, position.z, 800.0f);
        float playerDistance = CalcCenter(nearest, &position);
        int delta[8];
        float y = 465.0f + fade;
        for (int i = 0; i < 8; ++i) {
            unsigned char active = 0;
            if (this->karts[i]) {
                RivalPosition other;
                float *m = KartDriver_GetKartRootMtx(this->karts[i]);
                other.x = m[3];
                other.y = m[7];
                other.z = m[11];
                int otherNearest = Waypoint_FindNearest(path, 0, other.x, other.y, other.z, 800.0f);
                float otherDistance = CalcCenter(otherNearest, &other);
                delta[i] = nearest - otherNearest;
                while (delta[i] >= total) delta[i] -= total;
                while (delta[i] <= -total) delta[i] += total;
                /* 0x23C (KartDriver::rank) compared as a lap count */
                if (player->GetDriver()->rank < this->karts[i]->rank && delta[i] < 0) delta[i] += total;
                float ratio = (120.0f - (otherDistance - playerDistance)) / 120.0f;
                float scale = ScaleFromOffset((float)(delta[i] - 1), 29.0f, 0.6f, 0.4f);
                float x = 261.0f * ratio;
                x += 46.0f;
                this->markers[i]->scale = scale;
                if (delta[i] <= 30 && delta[i] >= 1 && x >= 46.0f && x <= 568.0f && this->karts[i]->visible != 0)
                    active = 1;
                SetPosition(this->markers[i], x, y);
                if (!this->active) active = 0;
                this->markers[i]->active = active;
            } else {
                delta[i] = 5000;
            }
        }
        this->order[0] = 0;
        this->order[1] = 1;
        this->order[2] = 2;
        this->order[3] = 3;
        this->order[4] = 4;
        this->order[5] = 5;
        this->order[6] = 6;
        this->order[7] = 7;
        int a, b;
        for (int i = 0; i < 7; ++i) {
            for (int j = i; j < 8; ++j) {
                a = this->order[i];
                b = this->order[j];
                if (delta[a] < delta[b]) {
                    this->order[i] = b;
                    this->order[j] = a;
                }
            }
        }
    }
}

#include "game/MathInline.h"
struct RivalVector {
    float x,y,z;
    RivalVector(float a, float b, float c) : x(a), y(b), z(c) {}
    RivalVector(const RivalVector &v) : x(v.x), y(v.y), z(v.z) {}
    RivalVector() {}
    ~RivalVector() {}
    void Sub(const RivalVector &v) { x -= v.x; y -= v.y; z -= v.z; }
    void Scale(float s) { x *= s; y *= s; z *= s; }
    float Length() const { float xx=x*x; float yy=y*y; float zz=z*z; float xy=xx+yy; return MathInline_sqrtf(zz+xy); }
    float Dot(const RivalVector &v) const { float xx=x*v.x; float yy=y*v.y; float zz=z*v.z; float xy=xx+yy; return zz+xy; }
};
static inline void CopyVector(RivalVector *out, const RivalVector *v) {
    float z = v->z;
    float y = v->y;
    float x = v->x;
    out->x = x;
    out->y = y;
    out->z = z;
}
/* out -= direction * amount */
static inline void SubtractScaled(RivalVector *out, RivalVector *direction, float amount) {
    RivalVector scaled;
    CopyVector(&scaled, direction);
    scaled.Scale(amount);
    out->Sub(scaled);
}
static inline float AngleSin(double angle) { return (float)sin(angle); }
static inline float AngleCos(double angle) { return (float)cos(angle); }
static inline float RotatedAngle(float ax, float az, float bx, float bz, double angle) {
    float x = ax - bx;
    float z = az - bz;
    float s = AngleSin(angle);
    float c = AngleCos(angle);
    return (float)atan2(x * c - z * s, x * s + z * c);
}
static inline PathManager *PathOf(clMrrDisp2 *self) { return self->path; }
float clMrrDisp2::CalcCenter(int index, const RivalPosition *position) {
    PathManager *path = PathOf(this);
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
    float angle = RotatedAngle(a->x, a->z, b->x, b->z, 0.0);
    float side = RotatedAngle(a->x, a->z, position->x, position->z, angle);
    RivalVector end(b->x, b->y, b->z);
    RivalVector start(a->x, a->y, a->z);
    RivalVector point(position->x, position->y, position->z);
    end.Sub(start);
    point.Sub(start);
    RivalVector offset(point);
    float amount = point.Dot(end) / (end.Length() * end.Length());
    SubtractScaled(&offset, &end, amount);
    float distance = offset.Length();
    if (side < 0.0f) distance = -distance;
    return distance;
}

static inline void LoadRivalResources() {
    ReleaseResource(0xc2e);
    ReleaseResource(0xc2d);
    ReleaseResource(0x1cd3);
    ReleaseResource(0x1cd4);
    ReleaseResource(0x1cd6);
    if (g_gameMode != GAMEMODE_TA) {
        int *p;
        int mode, cup, round, i;
        for (i = 0; i < 5; ++i) {
            round = g_roundIndex;
            cup = g_cupId;
            mode = g_gameMode;
            p = AI_GetItemList(GetEnemyParam(), mode, cup, round, i);
            while (*p != -1) {
                ReleaseResource(Item_GetResourceId(*p));
                ++p;
            }
        }
    }
}

void clMrrDisp2::Update() {
    switch (state) {
    case STATE_WAIT:
        if (g_countdownPhase < 4) {
            state = STATE_FADE_IN;
            Tween_Set(fade.get(), 7, 220.0f, 0.0f);
        }
        break;
    case STATE_FADE_IN:
        if (fade->Done()) state = STATE_SHOWN;
        break;
    case STATE_SHOWN: break;
    case STATE_FADE_OUT: state = STATE_RELEASE; break;
    case STATE_RELEASE: LoadRivalResources(); return;
    default: return;
    }
    if (id >= 0) {
        --id;
        if (id == 0) {
            state = STATE_FADE_OUT;
            Tween_Set(fade.get(), 7, 0.0f, 220.0f);
        }
    }
    UpdateFaces();
    for (int i = 0; i < 8; ++i) {
        clMrrFace *p = markers[order[i]];
        if (p) ItemPanel_Draw(p);
    }
    fade->Step();
}

void clMrrDisp2::Draw() {
    int i;
    for (i = 0; i < 8; ++i) {
        clMrrFace *face = markers[order[i]];
        if (face) {
            clFaceEffect *display = face->mark;
            unsigned char enabled = face->active;
            if (display) display->Dummy(enabled);
        }
    }
}

void clMrrDisp2::Start(int) {
    if (state < STATE_FADE_OUT) state = STATE_FADE_OUT;
}
