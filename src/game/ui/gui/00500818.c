#include "common.h"
#include "names/game.h"

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 (*f10)(s32, s32);
} Type_00501338;

extern void *gui_sweep_init(Type_00501338 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 (*arg4)(s32, s32));
extern s32 gui_element_free_if_unused(s32, s32);

extern Type_00501338 D_00335D50[];
extern Type_00501338 D_00335D68[];
extern Type_00501338 D_00335D80[];
extern Type_00501338 D_00335D98[];
extern Type_00501338 D_00335DB0[];
extern s32 D_003DD808[];

s32 D_0022201C = 0;
s32 D_00222020 = 0;
s32 D_00222024 = 0;
s32 D_00222028 = 0;
s32 D_0022202C = 0;

/* Returns the element sweep of page index arg0, setting up the five sweeps over slots 0 to 0x3FF
   on first use. */
s32 func_00500818(s32 page_index) {
    if (D_0022201C == 0) {
        gui_sweep_init(D_00335D50, 0, 0x3FF, 0, gui_element_free_if_unused);
        D_0022201C = 1;
    }
    if (D_00222020 == 0) {
        gui_sweep_init(D_00335D68, 0, 0x3FF, 1, gui_element_free_if_unused);
        D_00222020 = 1;
    }
    if (D_00222024 == 0) {
        gui_sweep_init(D_00335D80, 0, 0x3FF, 2, gui_element_free_if_unused);
        D_00222024 = 1;
    }
    if (D_00222028 == 0) {
        gui_sweep_init(D_00335D98, 0, 0x3FF, 3, gui_element_free_if_unused);
        D_00222028 = 1;
    }
    if (D_0022202C == 0) {
        gui_sweep_init(D_00335DB0, 0, 0x3FF, 4, gui_element_free_if_unused);
        D_0022202C = 1;
    }
    return D_003DD808[page_index];
}
