/* SpritePairOwner (C view): alpha fade speed per tick. */
typedef struct Obj {
    unsigned char pad_0[0x1C];
    float speed;
} Obj;

extern const float lbl_806DB9E8;
extern const float lbl_806DB9EC;

void SpritePairOwner_FadeOut(Obj *obj) {
    obj->speed = lbl_806DB9E8;
}

void SpritePairOwner_FadeIn(Obj *obj) {
    obj->speed = lbl_806DB9EC;
}
