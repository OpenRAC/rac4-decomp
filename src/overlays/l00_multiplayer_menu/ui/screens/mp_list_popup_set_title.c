#include "common.h"
#include "names/levels.h"
/* Sets the text of the list popup's first item. */
void mp_list_popup_set_title(void *menu, s32 text) {
    void *item;
    void *title_item;

    item = (*(void **)((u8 *)(menu) + 0xB0));
    (*(s32 (**)(void *))((u8 *)((*(void **)((u8 *)(item) + 0x58))) + 0x28))(item);
    title_item = (*(void **)((u8 *)(menu) + 0xB0));
    (*(s32 (**)(void *, s32))((u8 *)((*(void **)((u8 *)(title_item) + 0x58))) + 0xE8))(title_item, text);
}
