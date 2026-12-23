#ifndef GAME_TYPES_PHYSICSVEC_H
#define GAME_TYPES_PHYSICSVEC_H

/* The two vector types of the enemy-run code (clEnemyRunInterface.cpp):
 * a plain one and one with the empty constructor and destructor the
 * compiler emits (Vec3c_Dtor). C++ only. */
struct PhysicsPlainVec {
    float x, y, z;
    void set(float a, float b, float c) { x = a; y = b; z = c; }
};
struct PhysicsCollisionVec {
    float x, y, z;
    PhysicsCollisionVec() {}
    PhysicsCollisionVec(const PhysicsCollisionVec &v) : x(v.x), y(v.y), z(v.z) {}
    ~PhysicsCollisionVec() {}
    void set(float a, float b, float c) { x = a; y = b; z = c; }
};

#endif /* GAME_TYPES_PHYSICSVEC_H */
