/* The point where the kart touched a wall. Included by car.cpp. It returns a
 * class with a destructor, so it is never expanded. */
inline Vec3c CarObject_GetWallPoint(KartMovement *car) { /* 0x80051DD0 size:0x1C */
    return car->wallPoint;
}
