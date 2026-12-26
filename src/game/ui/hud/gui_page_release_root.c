/* cflags: -mvu0-use-vf0-vf2 -O2 -G8 -fopt-stack -mno-check-zero-division */
#include "common.h"
#include "names/game.h"
extern s32 gui_object_release();
extern s32 gui_page_index();
extern s32 gui_page_element_sweep(s32);
extern s32 gui_sweep_all();
/* Releases the element in root slot `slot`, then sweeps the page's element tables to free elements
   no longer referenced; returns 0 for a slot of 35 or more. */
s32 gui_page_release_root(s32 *page, u32 slot) {
    s32 *q;
    s32 i;
    if (slot < 0x23) {
        q = (s32 *)((u8 *)(slot * 4) + *page);
        q += 0x16;
        if (*q) gui_object_release(*q);
        *q = 0;
        for (i = 15; i >= 0; i--) {
            gui_sweep_all(gui_page_element_sweep(gui_page_index(page)));
        }
        return 1;
    }
    return 0;
}
