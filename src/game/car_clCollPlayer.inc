/* clCollPlayer's functions (included by car.cpp before MainUpdate). The unit
 * is built with -sym on: they get the .text of this file, which the target
 * has behind car.cpp's own functions (docs/thread_tips.md, "car.cpp under
 * -sym on"). The `exceptions reset` ends car.cpp's `exceptions off` region.
 * The bitset is std::vector<bool>; its weak members (init, test_bit, set,
 * max_size and the destructor) are generated after RunCollisionSweep. The
 * inner iterator is declared in the loop: assigning list.begin() to an outer
 * one copies the list<T*> iterator through the stack. The vtable, the base
 * list and the RTTI of clCollPlayer come with the destructor. */
#pragma exceptions reset
void clCollPlayer::RunCollisionSweep() { /* 0x80051DEC size:0x36C RunCollisionSweep__12clCollPlayerFv */
    int i;
    int j;

    frame = frame + 1;
    if (frame < g_carObjectCount) {
        return;
    }
    frame = 0;
    std::vector<bool> done(list.size(), false);
    for (int k = 0; k < list.size(); k++) {
        done[k] = false;
    }
    std::list<clCarObject *>::iterator na = list.begin();
    std::list<clCarObject *>::iterator sent = list.end();
    i = 0;
    while (na != sent) {
        std::list<clCarObject *>::iterator nb = list.begin();
        if (!done[i]) {
            j = 0;
            CollisionObject objA(-1, 0);
            float mtxA[12];
            float scrA[4];
            float *mt = (*na)->movement.p->orientation[0];
            Mtx4x4_TransposeTo4x3(mt, mtxA);
            HSD_MtxGetRotation(mtxA, scrA);
            Vec3 halfA = sSweepHalfExtentA;
            halfA.x = lbl_806D27AC * scrA[0];
            halfA.y = lbl_806D27AC * scrA[1];
            halfA.z = lbl_806D27AC * scrA[2];
            Vec3 centerA = sSweepCentreA;
            centerA.x = mt[12];
            centerA.y = mt[13];
            centerA.z = mt[14];
            CollisionObject_SetBox(&objA, &centerA, &halfA, 8.0f, lbl_806D27B0, lbl_806D2714);
            while (nb != sent) {
                if (i != j && !done[j]) {
                    CollisionObject objB(-1, 0);
                    float mtxB[12];
                    float scrB[4];
                    mt = (*nb)->movement.p->orientation[0];
                    Mtx4x4_TransposeTo4x3(mt, mtxB);
                    HSD_MtxGetRotation(mtxB, scrB);
                    Vec3 halfB = sSweepHalfExtentB;
                    halfB.x = lbl_806D27AC * scrB[0];
                    halfB.y = lbl_806D27AC * scrB[1];
                    halfB.z = lbl_806D27AC * scrB[2];
                    Vec3 centerB = sSweepCentreB;
                    centerB.x = mt[12];
                    centerB.y = mt[13];
                    centerB.z = mt[14];
                    CollisionObject_SetBox(&objB, &centerB, &halfB, 8.0f, lbl_806D27B0, lbl_806D2714);
                    if (g_objCollChecker && CollisionTest_CalcPenetration(g_objCollChecker, &objA, &objB) > lbl_806D26EC) {
                        (*na)->Collide((*nb)->driver.p);
                        (*nb)->Collide((*na)->driver.p);
                        done[i] = true;
                        done[j] = true;
                        break;
                    }
                }
                ++nb;
                j++;
            }
        }
        ++na;
        i++;
    }
}
inline clCollPlayer::~clCollPlayer() {}
