#ifndef GAME_TYPES_OBJCOLLCHECKER_H
#define GAME_TYPES_OBJCOLLCHECKER_H

struct ObjCollChecker {
    unsigned char data[0x18];
    ObjCollChecker();  /* CollisionMgr_ctor */
    ~ObjCollChecker(); /* CollisionMgr_dtor */
};

#endif /* GAME_TYPES_OBJCOLLCHECKER_H */
