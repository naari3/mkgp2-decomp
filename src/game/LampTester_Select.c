typedef struct Obj {
    unsigned char pad_0[0x8];
    int f_8;
} Obj;

void LampTester_Select(Obj *obj, int value) {
    obj->f_8 = value;
}
