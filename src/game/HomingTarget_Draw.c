typedef struct Obj {
    int f_0;
} Obj;

extern void HomingTargetRef_Draw(int);

void HomingTarget_Draw(void *p0) {
    HomingTargetRef_Draw(((Obj *)p0)->f_0);
}
