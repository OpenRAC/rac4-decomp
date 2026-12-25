/* cflags: @divpad -mvu0-use-vf0-vf5 */
/* PAL near miss. MATCH, only with a changed local copy of a vu0.h helper.
 * Check: python3 tools/check_func.py --version pal func_L01_004838C8 nonmatching/pal/shared/func_L01_004838C8.c --diff */
#include "common.h"
#include "vu0.h"

#define vu0_w_bits_q(word)                                \
    __extension__({                                       \
        vu0_q zw_;                                        \
        s32 bits_;                                        \
        __asm__("li %0, %2\n\tdsll32 %1, %0, 0"           \
                : "=r"(bits_), "=r"(zw_) : "i"(word));    \
        pcpyld_asm(zw_, 0);                               \
    })
typedef struct {
    u8 pad00[0x60];
    vu0_q place;
} Vars;

typedef struct {
    u8 pad00[0xAC];
    Vars *vars;
} Moby;

extern f32 func_00454140(f32);
extern f32 func_00454158(f32);
extern s32 func_00454480(s32, s32, f32);
extern s32 func_00472E40(s32);
extern f32 func_00472EB8(f32, f32);
extern f32 func_00472F70(void);
extern u8 *func_004936E0(vu0_q *, vu0_q *, f32, f32, s32);
extern void func_00493BD0(vu0_q *, s32, s32, f32, f32);

static __inline__ void set_x_of(vu0_q *v, f32 x) {
    *v = vu0_set_x(*v, vu0_float_x(x));
}

static __inline__ void set_y_of(vu0_q *v, f32 y) {
    *v = vu0_set_y(*v, vu0_float_x(y));
}

static __inline__ void set_z_of(vu0_q *v, f32 z) {
    *v = vu0_set_z(*v, vu0_float_x(z));
}



static __inline__ void add_to(vu0_q *r, const vu0_q *a, const vu0_q *b) {
    *r = vu0_add_xyz(*a, *b);
}

static __inline__ void set_w_to(vu0_q *v, const vu0_q *w) {
    *v = vu0_set_w(*v, *w);
}

/* Lets a spark rise from a random spot around an object's place, now and then with a glow. */
void func_L01_004838C8(Moby *moby) {
    vu0_q pos, vel, none;
    Vars *vars = moby->vars;
    f32 angle, reach, height, size, pace, power, side, low;


    u8 *spark;

    low = -0.3f;
    side = 0.3f;
    angle = func_00472F70();
    reach = func_00472EB8(0.0f, 3.5f);
    set_x_of(&pos, func_00454140(angle) * reach);
    set_y_of(&pos, func_00454158(angle) * reach);
    pos = vu0_set_z(pos, vu0_const_x(0));
    none = vu0_w_bits_q(0);
    set_w_to(&pos, &none);
    add_to(&pos, &vars->place, &pos);

    set_x_of(&vel, func_00472EB8(low, side));
    set_y_of(&vel, func_00472EB8(low, side));
    set_z_of(&vel, func_00472EB8(0.6f, 1.2f));
    set_w_to(&vel, &none);
    height = ((f32 *)&vars->place)[2] + 1.2f;
    pace = func_00472EB8(0.004f, 0.012000001f);
    vel = vu0_resize_own_ones(&vel, pace);
    size = func_00472EB8(0.1f, 0.15f);
    if (func_00472E40(20) == 0) {
        func_00493BD0(&pos, 0, 0x88206880, size * 0.01f, 210.00002f);
    }
    power = size * 210000.0f;
    spark = func_004936E0(&pos, &vel, power, height, func_00454480(0x88203050, 0x882098A0, func_00472EB8(0.0f, 1.0f)));
    if (spark != 0) {
        spark[3] = 0x44;
    }
}
