#include "game/types/clModelGroup.h"

void clModelGroup::Append(clModelGroup *node) {
    if (next) {
        next->Append(node);
    } else {
        next = node;
    }
}
