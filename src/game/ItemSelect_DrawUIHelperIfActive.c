typedef struct ItemSelect {
    unsigned char _pad[0x78];
    void *ui_helper;
} ItemSelect;

extern void ItemSelectChildSprite_Draw(void *);

void ItemSelect_DrawUIHelperIfActive(ItemSelect *item_select)
{
    if (item_select->ui_helper != 0) {
        ItemSelectChildSprite_Draw(item_select->ui_helper);
    }
}
