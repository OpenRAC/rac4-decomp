#include "common.h"

extern u8 D_306DC0[];
extern u8 D_003D8E68[];

typedef struct {
    u8 pad0[0xC];
    void (*func)(s32);
} Type1;

/* If the player's menu is open, calls the handler at 0xC of its current page. */
void func_0049B078(s32 player) {
    s32 offset;
    u8 *menu;
    s32 page;
    Type1 *entry;
    void (*func_ptr)(s32);

    offset = player * 0x3C;
    menu = D_306DC0 + offset;

    if (*menu != 0) {
        page = *(s32 *)(menu + 4);
        entry = (Type1 *)(D_003D8E68 + (page << 4));
        func_ptr = entry->func;
        if (func_ptr != NULL) {
            func_ptr(player);
        }
    }
}
