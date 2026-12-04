/* Two entry points to ItemRes_LookupDatPathByKey: the item resource .dat
 * path for a key. */
extern const char *ItemRes_LookupDatPathByKey(int key);

const char *ItemRes_GetDatPathByKey(int key) {
    return ItemRes_LookupDatPathByKey(key);
}

const char *ItemRes_LookupByKey_Thunk(int key) {
    return ItemRes_LookupDatPathByKey(key);
}
