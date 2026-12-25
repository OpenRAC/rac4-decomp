/* cflags: @stackargs */
#include "common.h"
#include "stack_args.h"

typedef struct {
    u8 pad0[0x277];
    u8 f277;
} Panel;

typedef struct {
    u8 pad0[0xF0];
    Panel *panel;
} Menu;

extern void func_L00_007640B8(Panel *, s32 *, s32 *, s32, s32, s32, s32, s32, u8, u8, u8, u8);
extern void func_L00_007640F8(Panel *, f32, f32);
extern void func_L00_00719880(Menu *, s32, s32 (*)(void));

s32 func_L00_00719D58(Menu *menu, s32 *first, f32 x, s32 *second, f32 y, s32 start, s32 limit, s32 full, s32 step, s32 a, u8 b, u8 c, u8 d, u8 e, s32 (*done)(void)) STACK_ARGS;

/* Opens the menu's panel on two values at x, y, with done to be called at its end. Returns whether the panel's flag at 0x277 is
 * clear, or 0 when the menu has no panel. */
s32 func_L00_00719D58(Menu *menu, s32 *first, f32 x, s32 *second, f32 y, s32 start, s32 limit, s32 full, s32 step, s32 a, u8 b, u8 c, u8 d, u8 e, s32 (*done)(void)) {
    Panel *panel = menu->panel;

    if (panel != 0) {
        func_L00_007640B8(panel, first, second, start, limit, full, step, a, b, c, d, e);
        func_L00_007640F8(panel, x, y);
        func_L00_00719880(menu, 0x23, done);
        return panel->f277 == 0;
    }
    return 0;
}
