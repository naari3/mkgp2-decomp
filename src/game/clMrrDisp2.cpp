/* clMrrDisp2 (the rival mirror: faces, item panel, caution) and clMrrItem
 * (the item-use gauge), 0x80242DEC..0x80245700: one TU, they share one
 * float pool. -inline deferred emits the functions in reverse source order,
 * so clMrrItem (the later addresses) comes first. */
#include "game/types/PathManager.h"
#include "game/types/clEnemyParam.h"
#include "game/types/PathCursor.h"
#include "game/types/KartDriver.h"
#include "game/types/clMrrItem.h"
#include "game/types/clCarObject.h"
#include "game/GameIds.h"
#include "game/types/clMrrFace.h"
#include "game/types/VObject.h"
#include "game/types/clCDispInterface.h"
#include "game/types/clMrrDisp2.h"
#include "game/ItemPanelDrawPrivate.h"
#include "game/FlowScene.h"
#include "game/types/clMrrCaution.h"
#include "game/MathInline.h"

/* The burst marker a clMrrItem spawns; only this file builds one. */
struct clMrrItemEffect {
    virtual ~clMrrItemEffect();
    int layer;
    float x,y,scale;
    bool Draw(unsigned char);
    void SetPosition(float px, float py) { x=px; y=py; }
    std::auto_ptr<clFloatCounter> grow, size;
    std::auto_ptr<clIntCounter> alpha;
    clMrrItemEffect(int l) : layer(l), x(0.0f), y(0.0f), scale(1.0f),
        grow(new clFloatCounter), size(new clFloatCounter), alpha(new clIntCounter) {
        grow->Set(0.0f, 1.0f, 10);
        size->Set(0.0f, 1.5707964f, 20);
        alpha->Set(0,255,10);
    }
};
extern "C" {
#include "game/SpriteHandle.h"
#include <dolphin/gx/GXEnum.h>
}
inline void MrrTweenTick(clCounterInterface *t) {
    t->frame++;
    short limit = t->duration;
    if (t->frame >= limit) {
        t->frame = limit;
    }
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
    float scale = this->scale * grow->Value();
    c.Clear();
    c.resId = RES_NAM_EXPLOSION;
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
    c.rotation = size->Value();
    c.blendMode = GX_BM_BLEND;
    c.blendSrc = GX_BL_ONE;
    c.blendDst = GX_BL_ONE;
    unsigned int color = (unsigned char)alpha->Value();
    c.SetColor((color << 24) | (color << 16) | (color << 8) | 255);
    if (draw) {
        c.DrawOnce(layer);
    }
    MrrTweenTick(grow.get());
    MrrTweenTick(size.get());
    MrrTweenTick(alpha.get());
    if (grow->frame >= grow->duration) {
        if (1.0f == grow->Value()) {
            grow->Set(1.0f, 0.0f, 10);
            alpha->Set(255, 0, 10);
        } else {
            result = 1;
        }
    }
    return result;
}

clMrrItem::clMrrItem(KartDriver *o, int id, int l)
 : owner(o), layer(l), state(STATE_APPEAR), item(Item_GetResourceId(id)),
 lastThrown(owner->itemStats->GetCountThrown()),
 lastDropped(owner->itemStats->GetCountDropped()),
 lastHammer(owner->itemStats->GetCountHammer()),
 lastSelfUse(owner->itemStats->GetCountSelfUse()), category(0),
 x(0.0f), y(0.0f), scale(1.0f), zoom(new clFloatCounter),
 alpha(new clIntCounter), size(new clFloatCounter), color(new clIntCounter),
 flash(new clIntCounter), offset(new clFloatCounter), burst(0) {
 zoom->Set(0.0f, 1.5f,8);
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
    if (state < STATE_GONE) {
        ItemUseStats *s = owner->itemStats;
        if (s->GetUsedItemId() > 0) {
            int thrown = s->GetCountThrown();
            int dropped = s->GetCountDropped();
            int hammer = s->GetCountHammer();
            int selfUse = s->GetCountSelfUse();
            if (thrown > lastThrown) {
                category = 1;
                lastThrown = thrown;
            }
            if (dropped > lastDropped) {
                category = 2;
                lastDropped = dropped;
            }
            if (hammer > lastHammer) {
                category = 3;
                lastHammer = hammer;
            }
            if (selfUse > lastSelfUse) {
                category = 3;
                lastSelfUse = selfUse;
            }
            zoom->Set(1.0f, 1.5f, 10);
            alpha->Set(255, 255, 1);
            size->Set(1.0f, 2.0f, 10);
            color->Set(255, 255, 1);
            if (!burst) {
                burst = new clMrrItemEffect(layer);
            }
            state = STATE_POP;
        }
    }
}

void clMrrItem::Update() {
    zoom->Step();
    alpha->Step();
    size->Step();
    color->Step();
    flash->Step();
    offset->Step();
    if (zoom->Done()) {
        float v = zoom->Value();
        switch (state) {
        case STATE_APPEAR: {
            if (1.5f == v) {
                zoom->Set(1.5f, 1.0f, 8);
                size->Set(1.5f, 1.0f, 8);
            } else {
                zoom->Set(1.0f, 1.0f, 1);
                size->Set(1.0f, 1.0f, 1);
                state = STATE_IDLE;
            }
            break;
        }
        case STATE_POP: {
            if (1.5f == v) {
                switch (category) {
                case 1:
                    zoom->Set(1.5f, 1.0f, 10);
                    size->Set(2.0f, 1.0f, 10);
                    offset->Set(0.0f, -59.0f, 10);
                    break;
                case 3:
                    zoom->Set(1.5f, 1.0f, 10);
                    size->Set(2.0f, 1.0f, 10);
                    break;
                default:
                    zoom->Set(1.5f, 1.0f, 10);
                    size->Set(2.0f, 1.0f, 10);
                    alpha->Set(255, 255, 17);
                    offset->Set(0.0f, 32.0f, 10);
                    break;
                }
            } else {
                switch (category) {
                case 1:
                    zoom->Set(1.0f, 1.2f, 10);
                    size->Set(1.0f, 1.2f, 10);
                    flash->Set(0, 255, 10);
                    offset->Set(-59.0f, -59.0f, 1);
                    state = STATE_PULSE;
                    break;
                case 3:
                    zoom->Set(1.0f, 1.2f, 10);
                    size->Set(1.0f, 1.2f, 10);
                    flash->Set(0, 255, 10);
                    state = STATE_PULSE;
                    break;
                default:
                    zoom->Set(1.0f, 1.0f, 1);
                    size->Set(1.0f, 1.0f, 1);
                    alpha->Set(0, 0, 1);
                    offset->Set(32.0f, 32.0f, 1);
                    state = STATE_GONE;
                    break;
                }
            }
            break;
        }
        case STATE_UNUSED4:
        case STATE_GONE:
            break;
        case STATE_PULSE:
            if (1.2f == v) {
                zoom->Set(1.2f, 1.0f, 10);
                size->Set(1.2f, 1.0f, 10);
                flash->Set(255, 0, 10);
            } else {
                zoom->Set(1.0f, 1.2f, 10);
                size->Set(1.0f, 1.2f, 10);
                flash->Set(0, 255, 10);
            }
            break;
        }
    }
    if (alpha->Done()) {
        int v = alpha->Value();
        if (state == STATE_POP && category == 2 && v == 255) {
            alpha->Set(255, 0, 3);
        }
    }
}

/* Takes the item off the screen once the driver has used one. */
inline void clMrrItem::CheckUsed() {
    if (state == STATE_POP || state == STATE_PULSE) {
        ItemUseStats *stats = owner->itemStats;
        unsigned char changed = 0;
        int thrown = stats->GetCountThrown();
        int hammer = stats->GetCountHammer();
        int selfUse = stats->GetCountSelfUse();
        switch (category) {
        case 1:
            if (thrown < lastThrown) {
                lastThrown = thrown;
                changed = 1;
            }
            break;
        case 2:
        default:
            return;
        case 3:
            if (hammer < lastHammer) {
                changed = 1;
                lastHammer = hammer;
            }
            if (selfUse < lastSelfUse) {
                changed = 1;
                lastSelfUse = selfUse;
            }
            break;
        }
        if (changed) {
            category = 4;
            zoom->Set(0.0f, 0.0f, 1);
            this->size->Set(0.0f, 0.0f, 1);
            flash->Set(0, 0, 1);
            state = STATE_GONE;
        }
    }
}

void clMrrItem::Draw(unsigned char visible) {
    Trigger();
    CheckUsed();
    ResCtrl r;
    int layer = this->layer;
    float scale = this->scale;
    float offset = this->offset->Value();
    if (burst) {
        burst->SetPosition(x, offset * scale + y);
        burst->scale = scale;
        if (!burst->Draw(visible)) {
            delete burst;
            burst = 0;
        }
    }
    {
        float size = scale * zoom->Value();
        r.Clear();
        r.resId = 0xc2d;
        offset = offset * scale;
        r.Show(x, y + offset, 1.0f);
        r.SetScale(size);
        r.SetColor(MaskColor(alpha->Value()));
        if (visible) {
            r.DrawOnce(layer);
        }
    }
    {
        float size = scale * this->size->Value();
        r.Clear();
        r.resId = item;
        r.Show(x, y + offset, 1.0f);
        r.SetScale(size);
        r.SetColor(MaskColor(color->Value()));
        if (visible) {
            r.DrawOnce(layer);
        }
        r.mode = RESCTRL_TEV_TINT;
        r.SetColor(MaskColor(flash->Value()));
        if (visible) {
            r.DrawOnce(layer);
        }
    }
    Update();
}

extern "C" {
#include "game/clGame.h"

}

extern "C" {
#include "game/Debug.h"
#include "game/types/math_fns.h"
}

static inline void DrawPanelItem(clMrrFace *self, float x, float y, float scale) {
    unsigned char visible = self->active;
    int item = self->render->itemStats->GetEquippedItemId();
    if (item > -1) {
        if (self->item) {
            delete self->item;
        }
        self->item = new clMrrItem(self->render, item, self->layer);
    } else if (self->render->GetCurrentItemId() == -1) {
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

void clMrrFace::DrawCaution(float x, float y, float scale) {
    unsigned char visible = active;
    if (scale <= 1.0f && scale >= 0.95f) {
        if (!caution) {
            caution = new clMrrCaution((int)render, layer);
        }
    } else {
        if (caution) {
            delete caution;
            caution = 0;
        }
    }
    if (caution) {
        caution->SetPosition(x, y);
        caution->scale = scale;
        caution->Draw(visible);
    }
}

void clMrrFace::DrawItemPanel() {
    unsigned char saved = active;
    unsigned char visible = saved;
    float x = this->x, y = this->y, scale = this->scale;
    float itemX, px, itemY, py, size;
    if (PanelSuppressed(render) == 1) {
        active = 0;
        visible = 0;
    }
    ResCtrl rc;
    int layer = this->layer;
    rc.Clear();
    rc.resId = RES_CP_MARK_DOWN;
    rc.Show(g_itemPanelFacePartOffsets[0] * scale + x, g_itemPanelFacePartOffsets[1] * scale + y, 1.0f);
    rc.SetScale(scale);
    if (visible) {
        rc.DrawOnce(layer);
    }
    if (photo != -1) {
        ResCtrl overlay;
        overlay.Clear();
        overlay.resId = photo;
        overlay.Show(g_itemPanelFacePartOffsets[2] * scale + x, g_itemPanelFacePartOffsets[3] * scale + y, 1.0f);
        overlay.SetScaleXY(scale * g_faceIconScaleX, scale * g_faceIconScaleY);
        if (visible) {
            overlay.DrawOnce(layer);
        }
    }
    if (texture != -1) {
        ResCtrl extra;
        extra.resId = texture;
        extra.Show(g_itemPanelFacePartOffsets[10] * scale + x, g_itemPanelFacePartOffsets[11] * scale + y, 1.0f);
        extra.SetScaleXY(0.7111111f * scale, 0.7155963f * scale);
        if (visible) {
            extra.DrawOnce(this->layer);
        }
    }
    px = g_itemPanelFacePartOffsets[4] * this->scale + x;
    py = g_itemPanelFacePartOffsets[5] * this->scale + y;
    if (photo < 0) {
        size = this->scale;
    } else if (flip == 0) {
        size = 0.7111111f * this->scale;
        py -= 10.0f * this->scale;
    } else {
        size = 0.7111111f * this->scale;
    }
    rc.Clear();
    rc.resId = resource;
    rc.Show(px, py, 1.0f);
    rc.SetScale(size);
    if (visible) {
        rc.DrawOnce(this->layer);
    }
    DrawCaution(g_itemPanelFacePartOffsets[4] * scale + x, g_itemPanelFacePartOffsets[5] * scale + y,
                          scale);
    DrawCaution(g_itemPanelFacePartOffsets[4] * scale + x, g_itemPanelFacePartOffsets[5] * scale + y,
                          scale);
    float mx = g_itemPanelFacePartOffsets[6] * scale + x;
    float my = g_itemPanelFacePartOffsets[7] * scale + y;
    if (mark) {
        DrawPanelMark(this, active, mx, my, scale);
    }
    itemX = g_itemPanelFacePartOffsets[8] * scale + x;
    itemY = g_itemPanelFacePartOffsets[9] * scale + y;
    DrawPanelItem(this, itemX, itemY, scale);
    if (PanelSuppressed(render) == 1) {
        active = saved;
    }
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
    PreloadResource(RES_CP_FACE_MARIO);
    PreloadResource(RES_CP_MARK_DOWN);
    PreloadResource(0xC2D);
    PreloadResource(RES_NAM_EXPLOSION);
    PreloadResource(RES_NAM_TARGET_ALERT);
    PreloadResource(0x1CD6);
    if (g_gameMode != GAMEMODE_TA) {
        for (i = 0; i < 5; ++i) {
            round = g_roundIndex;
            cup = g_cupId;
            mode = g_gameMode;
            items = GetEnemyParam()->GetItemList(mode, cup, round, i);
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
            if (!entry || entry->node == -1) {
                continue;
            }
            kart = entry->kart;
            if (!kart) {
                continue;
            }
            int slot = kart->slot;
            if (slot == GetDisplayBufferIndex()) {
                continue;
            }
            karts[i] = kart;
            if (kart->chara > -1 && kart->chara < CHARA_COUNT) {
                markers[i] = new clMrrFace(kart, layer);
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
    float slide = this->slide->Value();
    clCarObject *player = GetPlayerCarObject();
    if (player) {
        RivalPosition position;
        float *matrix = player->GetTransformMatrix();
        position.x = matrix[12];
        position.y = matrix[13];
        position.z = matrix[14];
        PathManager *path = this->path;
        int total = path->cursor.GetTotalCount();
        int nearest = path->cursor.FindNearest(0, position.x, position.y, position.z, 800.0f);
        float playerDistance = CalcCenter(nearest, &position);
        int delta[8];
        float y = 465.0f + slide;
        for (int i = 0; i < 8; ++i) {
            unsigned char active = 0;
            if (karts[i]) {
                RivalPosition other;
                float (*m)[4] = karts[i]->GetKartRootMtx();
                other.x = m[0][3];
                other.y = m[1][3];
                other.z = m[2][3];
                int otherNearest = path->cursor.FindNearest(0, other.x, other.y, other.z, 800.0f);
                float otherDistance = CalcCenter(otherNearest, &other);
                delta[i] = nearest - otherNearest;
                while (delta[i] >= total) {
                    delta[i] -= total;
                }
                while (delta[i] <= -total) {
                    delta[i] += total;
                }
                /* 0x23C (KartDriver::rank) compared as a lap count */
                if (player->GetDriver()->rank < karts[i]->rank && delta[i] < 0) {
                    delta[i] += total;
                }
                float ratio = (120.0f - (otherDistance - playerDistance)) / 120.0f;
                float scale = ScaleFromOffset((float)(delta[i] - 1), 29.0f, 0.6f, 0.4f);
                float x = 261.0f * ratio;
                x += 46.0f;
                markers[i]->scale = scale;
                if (delta[i] <= 30 && delta[i] >= 1 && x >= 46.0f && x <= 568.0f && karts[i]->visible != 0) {
                    active = 1;
                }
                SetPosition(markers[i], x, y);
                if (!this->active) {
                    active = 0;
                }
                markers[i]->active = active;
            } else {
                delta[i] = 5000;
            }
        }
        order[0] = 0;
        order[1] = 1;
        order[2] = 2;
        order[3] = 3;
        order[4] = 4;
        order[5] = 5;
        order[6] = 6;
        order[7] = 7;
        int a, b;
        for (int i = 0; i < 7; ++i) {
            for (int j = i; j < 8; ++j) {
                a = order[i];
                b = order[j];
                if (delta[a] < delta[b]) {
                    order[i] = b;
                    order[j] = a;
                }
            }
        }
    }
}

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
    int total = path->cursor.GetTotalCount();
    /* `long`: the advanced index becomes its own temp numbered above `position`
       (regalloc_patterns 95); with `int` it stays the parameter and r28/r29 swap. */
    long i = index;
    long old = i;
    i = (i + 1) % total;
    Waypoint *a = path->cursor.GetWaypointPtr(old);
    Waypoint *b = path->cursor.GetWaypointPtr(i);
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
    if (side < 0.0f) {
        distance = -distance;
    }
    return distance;
}

static inline void LoadRivalResources() {
    ReleaseResource(RES_CP_MARK_DOWN);
    ReleaseResource(0xc2d);
    ReleaseResource(RES_NAM_EXPLOSION);
    ReleaseResource(0x1cd4);
    ReleaseResource(0x1cd6);
    if (g_gameMode != GAMEMODE_TA) {
        int *p;
        int mode, cup, round, i;
        for (i = 0; i < 5; ++i) {
            round = g_roundIndex;
            cup = g_cupId;
            mode = g_gameMode;
            p = GetEnemyParam()->GetItemList(mode, cup, round, i);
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
            state = STATE_SLIDE_IN;
            slide->Set(220.0f, 0.0f, 7);
        }
        break;
    case STATE_SLIDE_IN:
        if (slide->Done()) {
            state = STATE_SHOWN;
        }
        break;
    case STATE_SHOWN:
        break;
    case STATE_SLIDE_OUT:
        state = STATE_RELEASE;
        break;
    case STATE_RELEASE:
        LoadRivalResources();
        return;
    default:
        return;
    }
    if (hideTimer >= 0) {
        --hideTimer;
        if (hideTimer == 0) {
            state = STATE_SLIDE_OUT;
            slide->Set(0.0f, 220.0f, 7);
        }
    }
    UpdateFaces();
    for (int i = 0; i < 8; ++i) {
        clMrrFace *p = markers[order[i]];
        if (p) {
            p->DrawItemPanel();
        }
    }
    slide->Step();
}

void clMrrDisp2::Draw() {
    int i;
    for (i = 0; i < 8; ++i) {
        clMrrFace *face = markers[order[i]];
        if (face) {
            clFaceEffect *display = face->mark;
            unsigned char enabled = face->active;
            if (display) {
                display->Dummy(enabled);
            }
        }
    }
}

void clMrrDisp2::Start(int) {
    if (state < STATE_SLIDE_OUT) {
        state = STATE_SLIDE_OUT;
    }
}
