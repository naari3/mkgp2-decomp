#include "game/ItemClassTable.h"

ItemClassRow *GetItemDataEntry_Bounded(int id)
{
    return ItemClass_LookupBounded(id);
}
