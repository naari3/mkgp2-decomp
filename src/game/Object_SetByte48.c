#include "game/types/ObjectJObjView.h"

void Object_SetByte48(ObjectJObjView *object, unsigned char value)
{
    object->flag48 = value;
}
