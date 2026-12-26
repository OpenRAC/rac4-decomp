#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 (*free_callback)(s32, s32);
} GuiSweep;

extern void *gui_sweep_init(GuiSweep *arg0, s32 arg1, s32 arg2, s32 arg3, s32 (*arg4)(s32, s32));
extern s32 gui_element_free_if_unused(s32, s32);

extern GuiSweep gui_element_sweep_first[];
extern GuiSweep gui_element_sweep_second[];
extern GuiSweep gui_element_sweep_third[];
extern GuiSweep gui_element_sweep_fourth[];
extern GuiSweep gui_element_sweep_fifth[];
extern s32 gui_page_element_sweeps[];

s32 gui_element_sweep_first_initialized = 0;
s32 gui_element_sweep_second_initialized = 0;
s32 gui_element_sweep_third_initialized = 0;
s32 gui_element_sweep_fourth_initialized = 0;
s32 gui_element_sweep_fifth_initialized = 0;

/* Returns the element sweep of page index arg0, setting up the five sweeps over slots 0 to 0x3FF
   on first use. */
s32 gui_page_element_sweep(s32 page_index) {
    if (gui_element_sweep_first_initialized == 0) {
        gui_sweep_init(gui_element_sweep_first, 0, 0x3FF, 0, gui_element_free_if_unused);
        gui_element_sweep_first_initialized = 1;
    }
    if (gui_element_sweep_second_initialized == 0) {
        gui_sweep_init(gui_element_sweep_second, 0, 0x3FF, 1, gui_element_free_if_unused);
        gui_element_sweep_second_initialized = 1;
    }
    if (gui_element_sweep_third_initialized == 0) {
        gui_sweep_init(gui_element_sweep_third, 0, 0x3FF, 2, gui_element_free_if_unused);
        gui_element_sweep_third_initialized = 1;
    }
    if (gui_element_sweep_fourth_initialized == 0) {
        gui_sweep_init(gui_element_sweep_fourth, 0, 0x3FF, 3, gui_element_free_if_unused);
        gui_element_sweep_fourth_initialized = 1;
    }
    if (gui_element_sweep_fifth_initialized == 0) {
        gui_sweep_init(gui_element_sweep_fifth, 0, 0x3FF, 4, gui_element_free_if_unused);
        gui_element_sweep_fifth_initialized = 1;
    }
    return gui_page_element_sweeps[page_index];
}
