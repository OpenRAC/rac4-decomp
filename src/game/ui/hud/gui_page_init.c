#include "common.h"
#include "names/game.h"

/* Allocates the instance table at *arg0 for index (below 5), clears its fields and runs the three init calls; returns 1, or 0 when index is out of range. */
extern void gui_page_set_resource(u8 **a0, s32 a1);
extern void gui_page_set_load_slot(u8 **a0, s32 a1);
extern s32 gui_page_get(s32 arg0);
extern void gui_page_reset(u8 **arg0);

/* Points the handle at page instance index (below 5), clears its timelines, root slots, screens
   and load settings and resets it; returns 0 for a larger index. */
s32 gui_page_init(u8 **page, u32 index) {
    s32 i;
    s32 t;
    s32 u;
    u8 *p;

    if (index < 5U) {
        *page = (u8 *)gui_page_get(index);
        i = 0;
        do {
            u = i * 4;
            i += 1;
            *(s32 *)(*page + u + 0x18) = 0;
        } while (i < 16);
        i = 0;
        do {
            *(s32 *)(*page + i * 4 + 0x58) = 0;
            i += 1;
        } while (i < 16);
        i = 0;
        do {
            t = i * 4;
            *(s32 *)(*page + t + 0xE4) = 0;
            *(s32 *)(*page + t + 0x124) = 0;
            *(s32 *)(*page + t + 0x164) = 0;
            *(u8 *)(*page + i + 0x1A4) = 0;
            p = *page + i;
            i += 1;
            *(u8 *)(p + 0x1B4) = 0;
        } while (i < 16);
        *(s32 *)(*page + 0x1C4) = 0;
        *(s32 *)(*page + 0x1C8) = 0;
        *(s32 *)(*page + 0x266C) = 0;
        *(s32 *)(*page + 0x1C8) = index;
        *(s32 *)(*page + 0x2670) = 0;
        gui_page_set_load_slot(page, 0);
        gui_page_set_resource(page, 0);
        gui_page_reset(page);
        return 1;
    }
    return 0;
}
