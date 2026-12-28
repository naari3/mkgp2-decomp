/* clCollPlayer's functions (included by car.cpp before MainUpdate). The unit
 * is built with -sym on: they get the .text of this file, which the target
 * has behind car.cpp's own functions (docs/thread_tips.md, "car.cpp under
 * -sym on"). RunCollisionSweep is inline and generated behind MainUpdate.
 * The bitset is std::vector<bool>; its weak members (init, test_bit, set,
 * max_size and the destructor) are generated after RunCollisionSweep. The
 * inner iterator is declared in the loop: assigning list.begin() to an outer
 * one copies the list<T*> iterator through the stack. The vtable, the base
 * list and the RTTI of clCollPlayer come with the destructor. */
inline void clCollPlayer::RunCollisionSweep() { /* 0x80051DEC size:0x36C RunCollisionSweep__12clCollPlayerFv */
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
            float mtxA[3][4];
            float scrA[4];
            float *mt = (*na)->movement->orientation.m[0];
            Mtx4x4_TransposeTo4x3(mt, mtxA[0]);
            HSD_MtxGetRotation(mtxA, scrA);
            Vec halfA = sSweepHalfExtentA;
            halfA.x = 0.017453292f * scrA[0];
            halfA.y = 0.017453292f * scrA[1];
            halfA.z = 0.017453292f * scrA[2];
            Vec centerA = sSweepCentreA;
            centerA.x = mt[12];
            centerA.y = mt[13];
            centerA.z = mt[14];
            objA.SetBox(&centerA, &halfA, 8.0f, 15.0f, 10.0f);
            while (nb != sent) {
                if (i != j && !done[j]) {
                    CollisionObject objB(-1, 0);
                    float mtxB[3][4];
                    float scrB[4];
                    mt = (*nb)->movement->orientation.m[0];
                    Mtx4x4_TransposeTo4x3(mt, mtxB[0]);
                    HSD_MtxGetRotation(mtxB, scrB);
                    Vec halfB = sSweepHalfExtentB;
                    halfB.x = 0.017453292f * scrB[0];
                    halfB.y = 0.017453292f * scrB[1];
                    halfB.z = 0.017453292f * scrB[2];
                    Vec centerB = sSweepCentreB;
                    centerB.x = mt[12];
                    centerB.y = mt[13];
                    centerB.z = mt[14];
                    objB.SetBox(&centerB, &halfB, 8.0f, 15.0f, 10.0f);
                    if (g_objCollChecker && g_objCollChecker->CalcPenetration(&objA, &objB) > 0.0f) {
                        (*na)->Collide((*nb)->driver.get());
                        (*nb)->Collide((*na)->driver.get());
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
