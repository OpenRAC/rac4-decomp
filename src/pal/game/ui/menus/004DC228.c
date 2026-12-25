/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"

typedef struct State {
    char _p0[0x13A0];
    s32 f13A0;
    u8 f13A4;
    u8 f13A5;
    char _p13A6[2];
    f32 f13A8;
    s32 f13AC;
    s32 f13B0;
} State;
typedef struct Object {
    char _p0[0x10];
    vu0_q f10;
    char _p20[3];
    u8 f23;
} Object;

extern State D_00321B98;
extern s32 D_00221C78;
extern const char *func_0045E850(s32);
extern Object *func_0046E100(s32);
extern s32 func_004A2798(s32 *, s32);
extern s32 gui_element_set_text(s32, const char *);

static __inline__ vu0_q sub_y(vu0_q v, vu0_q y) {
    __asm__("vsubx.y %0, %0, %1x" : "+j"(v) : "j"(y));
    return v;
}

/* Moves the two character models one step of the swap between the players, up or down, sets the
   matching hint, swaps their alpha half way and ends the swap on the last step. */
void func_004DC228(void) {
    State *state = &D_00321B98;
    Object *first = func_0046E100(0);
    Object *second = func_0046E100(1);

    if (first == 0 || second == 0) {
        return;
    }
    if (state->f13A0 != 0) {
        first->f10 = sub_y(first->f10, vu0_load_x(state->f13A8));
        second->f10 = sub_y(second->f10, vu0_load_x(state->f13A8));
        gui_element_set_text(func_004A2798(&D_00221C78, 0x18), func_0045E850(0x301B));
    } else {
        first->f10 = vu0_add_y(first->f10, vu0_load_x(state->f13A8));
        second->f10 = vu0_add_y(second->f10, vu0_load_x(state->f13A8));
        gui_element_set_text(func_004A2798(&D_00221C78, 0x18), func_0045E850(0x301A));
    }
    if (state->f13B0 == state->f13AC / 2) {
        if (state->f13A0 != 0) {
            first->f23 = 0;
            second->f23 = 0x80;
        } else {
            first->f23 = 0x80;
            second->f23 = 0;
        }
    }
    state->f13B0++;
    if (state->f13B0 == state->f13AC) {
        state->f13B0 = 0;
        state->f13A4 = 0;
        state->f13A5 = 1;
    }
}
