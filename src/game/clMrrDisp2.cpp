/* clMrrDisp2 (the rival mirror: faces, item panel, caution) and clMrrItem
 * (the item-use gauge), 0x80242DEC..0x80245700: one TU, they share one
 * float pool. -inline deferred emits the functions in reverse source order,
 * so clMrrItem (the later addresses) comes first. */
#include "game/clMrrDisp2.h"
#include "game/DegToRad.h"
#include "game/types/PathManager.h"
#include "game/types/clEnemyParam.h"
#include "game/types/PathCursor.h"
#include "game/types/KartDriver.h"
#include "game/types/clMrrItem.h"
#include "game/types/clCarObject.h"
#include "game/GameIds.h"
#include "game/types/clMrrFace.h"
#include "game/types/clCDispInterface.h"
#include "game/types/clMrrDisp2.h"
#include "game/FlowScene.h"
#include "game/types/clMrrCaution.h"
#include "game/MathInline.h"
#include "game/ColorPack.h"
#include "game/SpriteHandle.h"
#include "game/clGame.h"
#include "game/Debug.h"
#include "game/types/math_fns.h"
#include "game/KartItem.h"

#include "game/ResourceTable.h"
extern "C" {
extern const float g_itemPanelFacePartOffsets[12];
}
inline void SetMarkPos(clFaceEffect *m,float px,float py) { m->x=px; m->y=py; }
inline void DrawPanelMark(clMrrFace *self,unsigned char enabled,float x,float y,float scale) {
    SetMarkPos(self->mark,x,y);
    self->mark->scale=scale;
    self->mark->Update(enabled);
}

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
        size->Set(0.0f, MTXDegToRad(90.0f), 20);
        alpha->Set(0,255,10);
    }
};
extern "C" {
#include <dolphin/gx/GXEnum.h>
}
/* Advances a counter one frame, stopping at its duration. */
inline void MrrTweenTick(clCounterInterface *t) {
    t->frame++;
    short limit = t->duration;
    if (t->frame >= limit) {
        t->frame = limit;
    }
}
static unsigned int MaskColor(int value) {
    int mask = -256;
    return value | mask;
}
clMrrItemEffect::~clMrrItemEffect() {}

/* The explosion burst behind a used item: grows and turns in over 10
 * frames, then shrinks and fades over 10. It always returns 1, so the
 * caller never frees it (original_bugs.md). */
bool clMrrItemEffect::Draw(unsigned char draw) {
    bool result = 1;
    ResCtrl c;
    int layer = this->layer;
    float scale = this->scale * grow->Value();
    c.Clear();
    c.resId = RES_NAM_EXPLOSION;
    float x = this->x;
    float y = this->y;
    c.Show(x, y);
    c.SetScale(scale);
    c.rotation = size->Value();
    c.blendMode = GX_BM_BLEND;
    c.blendSrc = GX_BL_ONE;
    c.blendDst = GX_BL_ONE;
    unsigned int color = (unsigned char)alpha->Value();
    c.SetColor(Color_PackRGBA(color, color, color, 255));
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
 lastSelfUse(owner->itemStats->GetCountSelfUse()), category(USE_NONE),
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

/* When the driver uses an item, notes how (thrown, dropped, or used on
 * itself, the hammer counting as that) from the use counters, starts the
 * pop and the burst. */
void clMrrItem::Trigger() {
    if (state < STATE_GONE) {
        ItemUseStats *s = owner->itemStats;
        if (s->GetUsedItemId() > 0) {
            int thrown = s->GetCountThrown();
            int dropped = s->GetCountDropped();
            int hammer = s->GetCountHammer();
            int selfUse = s->GetCountSelfUse();
            if (thrown > lastThrown) {
                category = USE_THROWN;
                lastThrown = thrown;
            }
            if (dropped > lastDropped) {
                category = USE_DROPPED;
                lastDropped = dropped;
            }
            if (hammer > lastHammer) {
                category = USE_SELF;
                lastHammer = hammer;
            }
            if (selfUse > lastSelfUse) {
                category = USE_SELF;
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

/* Steps the counters and the icon's states: it pops in at 1.5 and settles,
 * on use pops again and then flies up (thrown), stays and pulses (self) or
 * drops down and fades (dropped). */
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
                case USE_THROWN:
                    zoom->Set(1.5f, 1.0f, 10);
                    size->Set(2.0f, 1.0f, 10);
                    offset->Set(0.0f, -59.0f, 10);
                    break;
                case USE_SELF:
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
                case USE_THROWN:
                    zoom->Set(1.0f, 1.2f, 10);
                    size->Set(1.0f, 1.2f, 10);
                    flash->Set(0, 255, 10);
                    offset->Set(-59.0f, -59.0f, 1);
                    state = STATE_PULSE;
                    break;
                case USE_SELF:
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
        if (state == STATE_POP && category == USE_DROPPED && v == 255) {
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
        case USE_THROWN:
            if (thrown < lastThrown) {
                lastThrown = thrown;
                changed = 1;
            }
            break;
        case USE_DROPPED:
        default:
            return;
        case USE_SELF:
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
            category = USE_GONE;
            zoom->Set(0.0f, 0.0f, 1);
            size->Set(0.0f, 0.0f, 1);
            flash->Set(0, 0, 1);
            state = STATE_GONE;
        }
    }
}

/* Checks for a use, draws the burst, the round frame and the item icon with
 * its flash, then updates. */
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
        r.resId = RES_CP_ROUND_FRAME;
        offset *= scale;
        r.Show(x, y + offset);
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
        r.Show(x, y + offset);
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

/* Starts a new item icon when the rival gets an item, drops it once the item
 * is gone, and draws it at x, y. */
inline void clMrrFace::DrawPanelItem(float x, float y, float scale) {
    unsigned char visible = active;
    int item = render->itemStats->GetEquippedItemId();
    if (item > -1) {
        if (this->item) {
            delete this->item;
        }
        this->item = new clMrrItem(render, item, layer);
    } else if (render->GetCurrentItemId() == -1) {
        delete this->item;
        this->item = 0;
    }
    if (this->item) {
        if (this->item->state == clMrrItem::STATE_GONE) {
            delete this->item;
            this->item = 0;
        } else {
            this->item->SetPos(x, y);
            this->item->scale = scale;
            this->item->Draw(visible);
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

/* Shows the caution mark while the face is at full size (scale 0.95..1). */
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

/* A rival's face in the mirror: the arrow, the NamCam photo or emblem, the
 * character, the caution mark (drawn twice, original_bugs.md), the face
 * mark and the item icon, all scaled with the face; nothing while the rival
 * is invisible. */
void clMrrFace::DrawItemPanel() {
    unsigned char saved = active;
    unsigned char visible = saved;
    float x = this->x, y = this->y, scale = this->scale;
    float itemX, px, itemY, py, size;
    if (render->itemBus->HasFlag(ITEMFX_INVISIBLE) == 1) {
        active = 0;
        visible = 0;
    }
    ResCtrl rc;
    int layer = this->layer;
    rc.Clear();
    rc.resId = RES_CP_MARK_DOWN;
    rc.Show(g_itemPanelFacePartOffsets[0] * scale + x, g_itemPanelFacePartOffsets[1] * scale + y);
    rc.SetScale(scale);
    if (visible) {
        rc.DrawOnce(layer);
    }
    if (photo != -1) {
        ResCtrl overlay;
        overlay.Clear();
        overlay.resId = photo;
        overlay.Show(g_itemPanelFacePartOffsets[2] * scale + x, g_itemPanelFacePartOffsets[3] * scale + y);
        overlay.SetScaleXY(scale * g_faceIconScaleX, scale * g_faceIconScaleY);
        if (visible) {
            overlay.DrawOnce(layer);
        }
    }
    if (texture != -1) {
        ResCtrl extra;
        extra.resId = texture;
        extra.Show(g_itemPanelFacePartOffsets[10] * scale + x, g_itemPanelFacePartOffsets[11] * scale + y);
        extra.SetScaleXY(320.0f / 450.0f * scale, 390.0f / 545.0f * scale);
        if (visible) {
            extra.DrawOnce(this->layer);
        }
    }
    px = g_itemPanelFacePartOffsets[4] * this->scale + x;
    py = g_itemPanelFacePartOffsets[5] * this->scale + y;
    if (photo < 0) {
        size = this->scale;
    } else if (flip == 0) {
        size = 320.0f / 450.0f * this->scale;
        py -= 10.0f * this->scale;
    } else {
        size = 320.0f / 450.0f * this->scale;
    }
    rc.Clear();
    rc.resId = resource;
    rc.Show(px, py);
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
    DrawPanelItem(itemX, itemY, scale);
    if (render->itemBus->HasFlag(ITEMFX_INVISIBLE) == 1) {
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

/* Loads the mirror's pictures and, outside time attack, the items of the
 * computer karts' five item lists for this round. */
extern "C" void clMrrDisp2_Load(void) {
    int round, cup, mode;
    int *items;
    PreloadResource(RES_CP_FACE_MARIO);
    PreloadResource(RES_CP_MARK_DOWN);
    PreloadResource(RES_CP_ROUND_FRAME);
    PreloadResource(RES_NAM_EXPLOSION);
    PreloadResource(RES_NAM_TARGET_ALERT);
    PreloadResource(RES_NAM_TARGET_FRAME_WHITE);
    if (g_gameMode != GAMEMODE_TA) {
        for (int i = 0; i < 5; ++i) {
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

/* Makes a face for every other kart on the path. */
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

static void SetPosition(clMrrFace *p, float x, float y) {
    p->x = x;
    p->y = y;
}

static float Complement(float value) {
    value = 1.0f - value;
    return value;
}

/* bias + factor * (1 - offset / range). */
static float ScaleFromOffset(float offset, float range, float factor, float bias) {
    range = offset / range;
    range = Complement(range);
    range = factor * range;
    range += bias;
    return range;
}

/* Places each rival's face: x by how far it is to the side of the course
 * from the player, size by how many waypoints it is behind (1..30 shown;
 * a kart a lap down counts a lap further), and sorts the faces farthest
 * first so the nearest draws on top. */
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
    float Length() const { float xx=x*x; float yy=y*y; float zz=z*z; float xy=xx+yy; return sqrtf(zz+xy); }
    float Dot(const RivalVector &v) const { float xx=x*v.x; float yy=y*v.y; float zz=z*v.z; float xy=xx+yy; return zz+xy; }
};
static void CopyVector(RivalVector *out, const RivalVector *v) {
    float z = v->z;
    float y = v->y;
    float x = v->x;
    out->x = x;
    out->y = y;
    out->z = z;
}
/* out -= direction * amount */
static void SubtractScaled(RivalVector *out, RivalVector *direction, float amount) {
    RivalVector scaled;
    CopyVector(&scaled, direction);
    scaled.Scale(amount);
    out->Sub(scaled);
}
/* The direction from b to a after turning by angle. */
static float RotatedAngle(float ax, float az, float bx, float bz, double angle) {
    float x = ax - bx;
    float z = az - bz;
    float s = sinf(angle);
    float c = cosf(angle);
    return atan2f(x * c - z * s, x * s + z * c);
}
/* The signed distance of position from the line through waypoints index
 * and index + 1 (negative on the left). */
float clMrrDisp2::CalcCenter(int index, const RivalPosition *position) {
    PathManager *path = GetPath();
    int next = (index + 1) % path->cursor.GetTotalCount();
    Waypoint *a = path->cursor.GetWaypointPtr(index);
    Waypoint *b = path->cursor.GetWaypointPtr(next);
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

/* Releases what clMrrDisp2_Load loaded, but the face picture. */
static void ReleaseRivalResources() {
    ReleaseResource(RES_CP_MARK_DOWN);
    ReleaseResource(RES_CP_ROUND_FRAME);
    ReleaseResource(RES_NAM_EXPLOSION);
    ReleaseResource(RES_NAM_TARGET_ALERT);
    ReleaseResource(RES_NAM_TARGET_FRAME_WHITE);
    if (g_gameMode != GAMEMODE_TA) {
        int *p;
        int mode, cup, round;
        for (int i = 0; i < 5; ++i) {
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

/* Slides in when the countdown starts, counts hideTimer down to slide out,
 * releases the pictures at the end, and draws the faces. */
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
        ReleaseRivalResources();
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

/* Calls each marker's face effect in the sorted order, but
 * clFaceEffect::Dummy is empty, so nothing is drawn here (Update sets the
 * markers' sprites up). */
void clMrrDisp2::Draw() {
    for (int i = 0; i < 8; ++i) {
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
