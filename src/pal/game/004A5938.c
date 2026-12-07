/* cflags: @divpad */
#include "common.h"

typedef struct {
    s32 flags;
    u8 pad04[0xE0];
    s32 fE4;
    s32 fE8;
} Type1;

extern s32 func_00505B20(void);
extern s32 func_00497768(s32 *pending, s32 *level, s32 max_level);
extern void func_0049DF30(s32 param_a, s32 param_b, s32 source);
extern f32 func_00475FF0(f32 value, f32 lower, f32 upper);
extern s32 func_00505410(u32 id, f32 amount);
extern void func_0049DFA8(s32 mode, s32 index);
extern void func_0049DFF8(s32 player, s32 index);

extern s32 D_0021EE54;
extern Type1 D_307B58[];

// In state 1, step the current slot's fE4/fE8 counter pair (level up to 25) with func_00497768;
// when the level leaves zero call func_0049DF30(slot, 0, 0xE000C). Pass level/25, remapped from
// [0.8, 1.0] by func_00475FF0, to func_00505410 for 0xE000C, set or clear the slot's marker, and
// clear bit 4 of the slot's flags when the level dropped to zero.
void func_004A5938(void) {
    s32 id;
    s32 result;
    f32 amount;

    if (D_0021EE54 == 1) {
        id = func_00505B20();
        result = func_00497768(&D_307B58[id].fE4, &D_307B58[id].fE8, 25);
        if (result == 1) {
            func_0049DF30(id, 0, 0xE000C);
        }
        amount = (f32)D_307B58[id].fE8 / 25.0f;
        func_00505410(0xE000C, func_00475FF0(amount, 0.8f, 1.0f));
        if (amount > 0.0f) {
            func_0049DFA8(id, 0);
        } else {
            func_0049DFF8(id, 0);
        }
        if (result == 2) {
            D_307B58[id].flags &= ~0x10;
        }
    }
}
