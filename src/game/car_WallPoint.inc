/* The point where the kart touched a wall. Included by car.cpp. It returns a
 * class with a destructor, so it is never expanded. */
inline Vec3c CarObject_GetWallPoint(KartMovement *car) {
    return car->wallPoint;
}
