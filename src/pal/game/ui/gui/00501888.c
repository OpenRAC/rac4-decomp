#include "common.h"
#include "names/pal/game.h"
typedef struct Pool Pool;
typedef s32 (*Resolver)(s32 context, s32 index);
extern Pool *gui_sweep_init(Pool *pool, s32 first, s32 last, s32 context, Resolver resolver);
extern s32 gui_element_free_if_unused(s32 context, s32 index);
extern u8 D_00335D50[], D_00335D68[], D_00335D80[], D_00335D98[], D_00335DB0[];
extern u8 D_003DD848[];
s32 D_0022211C = 0;
s32 D_00222120 = 0;
s32 D_00222124 = 0;
s32 D_00222128 = 0;
s32 D_0022212C = 0;
/* Returns the element sweep of page index arg0, setting up the five sweeps over slots 0 to 0x3FF
   on first use. */
Pool *func_00501888(s32 category)
{
    if (!D_0022211C) {
        gui_sweep_init((Pool *)D_00335D50, 0, 0x3FF, 0, gui_element_free_if_unused);
        D_0022211C = 1;
    }
    if (!D_00222120) {
        gui_sweep_init((Pool *)D_00335D68, 0, 0x3FF, 1, gui_element_free_if_unused);
        D_00222120 = 1;
    }
    if (!D_00222124) {
        gui_sweep_init((Pool *)D_00335D80, 0, 0x3FF, 2, gui_element_free_if_unused);
        D_00222124 = 1;
    }
    if (!D_00222128) {
        gui_sweep_init((Pool *)D_00335D98, 0, 0x3FF, 3, gui_element_free_if_unused);
        D_00222128 = 1;
    }
    if (!D_0022212C) {
        gui_sweep_init((Pool *)D_00335DB0, 0, 0x3FF, 4, gui_element_free_if_unused);
        D_0022212C = 1;
    }
    return *(Pool **)((u32)D_003DD848 + ((u32)category << 2));
}
