/* __sinit for this unit's static lists: LList[8] (g_spriteLists), the 16-list
 * holder (g_spriteListHolder) and the 600 resource slots (g_spriteResSlots), with their
 * destructor-chain records. Written out by hand like the other generated
 * helpers here (LListArray8_Destroy, LListImpArray16_Destroy). */
extern "C" void __sinit_SpriteHandle_cpp(void) {
    __construct_array(g_spriteLists, (void *)LList_Init, (void *)LList_Delete, 0xC, 8);
    __register_global_object(0, (void *)LListArray8_Destroy, g_spriteListsDtorRecord);
    __construct_array(g_spriteListHolder, (void *)LListImp_Init, (void *)LListImp_Delete, 0xC, 0x10);
    __register_global_object(g_spriteListHolder, (void *)LListImpArray16_Destroy, g_spriteListHolderDtorRecord);
    __construct_array(g_spriteResSlots, (void *)ResourceSlot_Clear, 0, 0x1C, 0x258);
}
