/* cflags: @divpad -mvu0-use-vf0-vf6 */
/* PAL near miss. BYTES 36/816 (10 words differ).
 * Check: python3 tools/check_func.py --version pal func_L01_0042B650 nonmatching/pal/shared/func_L01_0042B650.c --diff */
#include "common.h"
#include "vu0.h"

typedef struct {
    vu0_q q;
} Vector;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0x40 - 0x20];
    s32 ready;
} Vars;

typedef struct {
    u8 pad00[0xAC];
    Vars *vars;
} Moby;

extern f32 D_00222C8C;
extern s32 D_00223AD0;
extern vu0_q D_002302C0;

extern s32 func_00472E40(s32);
extern s32 func_00472E70(s32, s32);
extern f32 func_00472EB8(f32, f32);
extern f32 func_00472F10(f32, f32);
extern f32 func_00472F70(void);
extern u8 *func_00494C08(vu0_q *, vu0_q *, s32, s32, f32, f32, s32, s32, s32, s32, s32);
extern vu0_q func_004FF8C0(void *, f32, f32, f32);
extern void func_L01_0042B008(vu0_q *);
extern void func_L01_0042B1F8(Moby *);
extern void func_L01_0042B4E0(vu0_q *);

s32 D_L01_002212C8 = 3;

static __inline__ void set_x(vu0_q *v, vu0_q x) {
    __asm__("vaddx.x %0, $vf0, %1x" : "+j"(*v) : "j"(x));
}

static __inline__ void set_y(vu0_q *v, vu0_q x) {
    __asm__("vaddx.y %0, $vf0, %1x" : "+j"(*v) : "j"(x));
}

static __inline__ void set_z(vu0_q *v, vu0_q x) {
    __asm__("vaddx.z %0, $vf0, %1x" : "+j"(*v) : "j"(x));
}

/* Throws up dirt and a puff of dust round a point; fewer bits when the picture is late. */
void func_L01_0042B650(Moby *moby) {
    vu0_q saved[2];
    vu0_q point;
    Vector velocity;
    vu0_q position;
    vu0_q offset;
    vu0_q step;
    vu0_q base;
    f32 pitch, turn, size, x, y, z;
    s32 i;
    Vars *vars = moby->vars;
    s32 count = D_L01_002212C8;

    if (D_00222C8C > 0.7f && D_00222C8C < 0.85f) {
        count -= 1;
    } else if (D_00222C8C > 0.85f) {
        count -= 2;
    }
    for (i = 0; i < count; i++) {
        if (func_00472E40(4)) {
            func_L01_0042B008(&vars->position);
        } else if (vars->ready >= 0) {
            func_L01_0042B1F8(moby);
            vars->ready = -1;
        }
    }
    pitch = func_00472EB8(-0.959931076f, -1.39626336f);
    turn = func_00472F70();
    velocity.q = func_004FF8C0(&D_00223AD0, func_00472EB8(0.0f, 0.5f) * 0.020000001f, turn, pitch);
    position = vars->position;
    base = vu0_from_quad(position);
    offset = vu0_sub_xyz(D_002302C0, base);
    step = vu0_resize_open_in(offset, 0.15f, saved);
    position = vu0_add_xyz(base, step);
    size = func_00472EB8(30000.0f, 60000.0f);
    x = vec_x(position);
    x += func_00472F10(0.0f, 0.15f);
    set_x(&point, vu0_float_x(x));
    y = vec_y(position);
    y += func_00472F10(0.0f, 0.15f);
    set_y(&point, vu0_float_x(y));
    z = vec_z(position);
    z += func_00472F10(0.0f, 0.15f);
    set_z(&point, vu0_float_x(z));
    func_00494C08(&point, &velocity.q, 0x4F93E5FF, 0x102434EE, size, 0.0f, func_00472E70(8, 17), 1, -1, -1, 1);
    func_L01_0042B4E0(&vars->position);
}
