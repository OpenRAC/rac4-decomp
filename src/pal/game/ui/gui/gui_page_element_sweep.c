#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
typedef struct Pool Pool;
typedef s32 (*Resolver)(s32 context, s32 index);
extern Pool *gui_sweep_init(Pool *pool, s32 first, s32 last, s32 context, Resolver resolver);
extern s32 gui_element_free_if_unused(s32 context, s32 index);
extern u8 gui_element_sweep_first[], gui_element_sweep_second[], gui_element_sweep_third[], gui_element_sweep_fourth[], gui_element_sweep_fifth[];
extern u8 gui_page_element_sweeps[];
s32 gui_element_sweep_first_initialized = 0;
s32 gui_element_sweep_second_initialized = 0;
s32 gui_element_sweep_third_initialized = 0;
s32 gui_element_sweep_fourth_initialized = 0;
s32 gui_element_sweep_fifth_initialized = 0;
/* Returns the element sweep of page index arg0, setting up the five sweeps over slots 0 to 0x3FF
   on first use. */
Pool *gui_page_element_sweep(s32 category)
{
    if (!gui_element_sweep_first_initialized) {
        gui_sweep_init((Pool *)gui_element_sweep_first, 0, 0x3FF, 0, gui_element_free_if_unused);
        gui_element_sweep_first_initialized = 1;
    }
    if (!gui_element_sweep_second_initialized) {
        gui_sweep_init((Pool *)gui_element_sweep_second, 0, 0x3FF, 1, gui_element_free_if_unused);
        gui_element_sweep_second_initialized = 1;
    }
    if (!gui_element_sweep_third_initialized) {
        gui_sweep_init((Pool *)gui_element_sweep_third, 0, 0x3FF, 2, gui_element_free_if_unused);
        gui_element_sweep_third_initialized = 1;
    }
    if (!gui_element_sweep_fourth_initialized) {
        gui_sweep_init((Pool *)gui_element_sweep_fourth, 0, 0x3FF, 3, gui_element_free_if_unused);
        gui_element_sweep_fourth_initialized = 1;
    }
    if (!gui_element_sweep_fifth_initialized) {
        gui_sweep_init((Pool *)gui_element_sweep_fifth, 0, 0x3FF, 4, gui_element_free_if_unused);
        gui_element_sweep_fifth_initialized = 1;
    }
    return *(Pool **)((u32)gui_page_element_sweeps + ((u32)category << 2));
}
