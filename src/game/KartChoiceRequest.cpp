#include "game/types/clFRnkDisp.h"
#include "game/KartChoiceOwnerPrivate.h"

extern "C" const float lbl_803DC318[2][2] = {
    {64.399994f, 372.8f},
    {64.399994f, 408.2f}
};

clFaceRank::clFaceRank(ChoiceRender *render_, int layer_)
    : hidden(0), render(render_), layer(layer_), x(0.0f), y(0.0f),
      variant(render_->variant), texture(0xc24), alias(-1), scale(1.0f) {
    unsigned char special = 0;
    if (g_gameMode == 2) special = 1;
    if (FaceEffect_GetRes(&alias, &resource, &texture, render_->variant, render_->character, special) == 1) {
        if (!special) texture = 0xc24;
        value = FaceEffect_IsEmblemId__Fi(resource);
    } else {
        resource = FaceEffect_GetNameRes(6, render_->character, 0);
        texture = FaceEffect_GetEmblemRes(render_->variant);
        if (!special) texture = 0xc24;
    }
    PreloadResource(resource);
    PreloadResource(0xc28);
    PreloadResource(texture);
    ResCtrl res;
    ResCtrl_Clear(&res);
    res.resId = alias;
    sprites[0] = SpriteHandle_CreateDefault(&res, layer);
    if (alias < 0) {
        ResCtrl_Clear(&res);
        res.resId = resource;
        sprites[1] = SpriteHandle_CreateDefault(&res, layer);
        ResCtrl_Clear(&res);
        res.resId = texture;
        sprites[2] = SpriteHandle_CreateDefault(&res, layer);
    } else {
        ResCtrl_Clear(&res);
        res.resId = texture;
        sprites[2] = SpriteHandle_CreateDefault(&res, layer);
        ResCtrl_Clear(&res);
        res.resId = resource;
        sprites[1] = SpriteHandle_CreateDefault(&res, layer);
    }
    ResCtrl_Clear(&res);
    res.resId = 0xc28;
    sprites[3] = SpriteHandle_CreateDefault(&res, layer);
    for (int i = 0; i < 4; ++i) {
        SpriteHandle_SetActiveFlag(sprites[i], 0);
        SpriteHandle_RecomputeCull(sprites[i]);
    }
}

clFaceRank::~clFaceRank() {
    for (int i = 0; i < 4; ++i) SpriteHandle_Destroy(sprites[i]);
}

extern "C" void ChoiceChild_Draw(clFaceRank *self) {
    if (self->hidden == 1) return;
    float sy;
    float sx;
    sx = self->scale * (1.4f * lbl_806D6DE4);
    sy = self->scale * (1.4f * lbl_806D6DE8);
    int active = 0;
    if (self->alias != -1) {
        SpriteHandle_SetPos(self->sprites[0], self->x, self->y);
        SpriteHandle_SetScale(self->sprites[0], sx, sy);
        SpriteHandle_SetCornerAlpha(self->sprites[0], 255);
        active = 1;
    }
    SpriteHandle_SetActiveFlag(self->sprites[0], active);
    SpriteHandle_RecomputeCull(self->sprites[0]);
    float width = 0.9644444f * self->scale;
    float scale = self->scale;
    SpriteHandle_SetPos(self->sprites[2], self->x, self->y);
    SpriteHandle_SetScale(self->sprites[2], width, 0.9761468f * scale);
    SpriteHandle_SetActiveFlag(self->sprites[2], 1);
    SpriteHandle_RecomputeCull(self->sprites[2]);
    int offset = 0;
    float size = self->scale;
    if (self->alias < 0) size *= 1.4f;
    else if (self->value == 0) offset = -10;
    SpriteHandle_SetPos(self->sprites[1], self->x, self->y + offset);
    SpriteHandle_SetScale(self->sprites[1], size, size);
    SpriteHandle_SetActiveFlag(self->sprites[1], 1);
    SpriteHandle_RecomputeCull(self->sprites[1]);
    active = 0;
    if (g_gameMode != 1 && self->render->unavailable == 0) {
        SpriteHandle_SetPos(self->sprites[3], self->x, self->y - 57.7f);
        SpriteHandle_SetScale(self->sprites[3], self->scale, self->scale);
        active = 1;
    }
    SpriteHandle_SetActiveFlag(self->sprites[3], active);
    SpriteHandle_RecomputeCull(self->sprites[3]);
}

clFRnkDisp::clFRnkDisp(int layer_)
    : layer(layer_), phase(-1), choice(1), child(0), other(0),
      fade(new clFloatCounter(0.0f)), scale(new clFloatCounter(0.0f)),
      render(0), state(0), selected(0), x(0.0f), y(0.0f),
      vx(0.0f), vy(0.0f) {
    PreloadResource(0xc2f);
    PreloadResource(0xc30);
    PreloadResource(0xc31);
    fade.p->Set(440.0f, 0.0f, 7);
    scale.p->Set(1.0f, 1.0f, 1);
    if (ServiceEnable_Get() && !ServiceValue_Get() && Sci2Card_IsCardInReader())
        choice = 0;
    void *car = GetPlayerCarObject();
    if (car) {
        render = CarObject_GetRenderObj(car);
        child = new clFaceRank(render, layer_);
        other = new ChoiceOther(render, layer_);
    }
}

clFRnkDisp::~clFRnkDisp() {
    if (other) { delete other; other = 0; }
    if (child) { delete child; child = 0; }
}

extern "C" clFRnkDisp *clFRnkDisp_Create(int layer) {
    return new clFRnkDisp(layer);
}

static inline void HideFaceRank(clFaceRank *child) {
    child->hidden = 1;
    for (int i = 0; i < 4; ++i) {
        SpriteHandle_SetActiveFlag(child->sprites[i], 0);
        SpriteHandle_RecomputeCull(child->sprites[i]);
    }
}
void clFRnkDisp::Update() {
    switch (this->phase) {
    case -1:
        if (g_countdownPhase <= 3) this->phase = 0;
        break;
    case 0:
        this->fade.p->Step();
        if (this->fade.p->Done()) {
            this->phase = 1;
            this->fade.p->Set(0.0f, 0.0f, 1);
        }
        break;
    case 1:
        if (g_countdownPhase <= 2) {
            this->scale.p->Set(1.0f, 1.2f, 4);
            this->phase = 2;
        }
        break;
    case 2:
        if (this->scale.p->Done() && 1.0f == this->scale.p->Value()) this->phase = 3;
        break;
    case 3: break;
    case 4: {
        HideFaceRank(this->child);
        this->phase = 5;
        this->x = lbl_803DC318[this->choice][0];
        this->y = lbl_803DC318[this->choice][1];
        this->selected = 0;
        this->state = 0;
        break;
    }
    case 5: return;
    default: return;
    }
    if (this->id > 0) {
        --this->id;
        if (this->id <= 0) {
            this->id = 0;
            this->phase = 4;
            this->fade.p->Set(0.0f, 440.0f, 7);
        }
    }
    float value = this->fade.p->Value();
    float x, y;
    y = lbl_803DC318[this->choice][1];
    x = lbl_803DC318[this->choice][0] - value;
    KartChoiceOwner_UpdateChoice((KartChoiceOwner *)this);
    if (this->state != 0) {
        value = this->fade.p->Value();
        y = this->y;
        x = this->x - value;
    }
    if (this->child) {
        clFaceRank *child = this->child;
        child->x = x;
        child->y = y;
        this->child->scale = this->scale.p->Value();
        ChoiceChild_Draw(this->child);
    }
    if (this->other) {
        ChoiceOther *other = this->other;
        other->x = x;
        other->y = y;
        this->other->scale = 1.4f;
        Update__12clFaceEffectFUc(this->other, 1);
    }
    this->scale.p->Step();
    if (this->scale.p->Done()) {
        value = this->scale.p->Value();
        if (1.2f == value)
            this->scale.p->Set(1.2f, 1.0f, 4);
        else if (1.0f == value)
            this->scale.p->Set(1.0f, 1.0f, 1);
    }
}

void clFRnkDisp::Draw() {
    if (this->phase < 5) {
        if (this->other) Dummy__12clFaceEffectFv(this->other, 1);
    }
}

void clFRnkDisp::Request() {
    if (this->phase < 4) this->phase = 4;
}
