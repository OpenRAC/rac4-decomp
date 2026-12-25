/* cflags: @divpad -mvu0-use-vf0-vf9 */
#include "common.h"
#include "vu0.h"

typedef struct {
    s32 a[4];
} Colors;

typedef struct {
    vu0_q velocity;
    f32 x10;
    f32 x14;
    s16 x18;
    s16 x1A;
    f32 x1C;
    s32 x20;
    s32 x24;
    u16 x28;
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x31 - 0x20];
    u8 x31;
    u8 pad32[0x67 - 0x32];
    u8 x67;
    u8 pad68[0x70 - 0x68];
    f32 x70;
    u8 pad74[0xAC - 0x74];
    Vars *vars;
    u8 padB0[0xF0 - 0xB0];
    f32 xF0;
    f32 xF4;
} Moby;

extern Colors D_L01_00220D60;
extern vu0_q D_00239880;
extern s32 func_00472E40(s32);
extern f32 func_00472EB8(f32, f32);
extern s32 func_00476DF8(s32, s32);
extern s32 func_00492678(vu0_q *, vu0_q *, s32, s32, s32, s32, s32, s32);
extern f32 func_00454328(f32, f32);
extern s32 func_004416B0(vu0_q *, vu0_q *, s32, Moby *, s32);
extern vu0_q func_004FF150__pal(vu0_q, vu0_q);
extern vu0_q func_L01_005A3878(Moby *, vu0_q, f32);
extern s32 func_L00_00698B90(vu0_q, f32);
extern void func_0046C6B0(Moby *);
extern s32 func_00453D20(s16 *);

static __inline__ void vec_add(vu0_q *out, const vu0_q *a, const vu0_q *b) {
    *out = vu0_add_xyz(*a, *b);
}

static __inline__ vu0_q add_to(vu0_q b, vu0_q a) {
    return vu0_add_xyz(a, b);
}

static __inline__ f32 length_of(vu0_q v) {
    vu0_q saved[2];
    return vu0_read_x(vu0_sqrt(vu0_sum_xyz(vu0_mul(v, v), vu0_ones()), saved));
}

/* Updates a flying debris piece: it may leave smoke, tumbles, moves (bouncing off the world when set
   to), falls, shrinks over the last quarter of its life and is removed when it expires or leaves
   the world. */
void func_L01_003DB000(Moby *moby) {
    Vars *vars = moby->vars;
    s32 may_smoke = 1;
    s32 fade_frames;

    if (vars->x20 != 0) {
        if (func_00472E40(2)) {
            may_smoke = 0;
        }
    }
    if ((moby->x67 & 1) && may_smoke) {
        Colors colors = D_L01_00220D60;
        vu0_q direction;
        f32 x = func_00472EB8(-1.0f, 1.0f);
        f32 y = func_00472EB8(-1.0f, 1.0f);
        f32 z = func_00472EB8(-1.0f, 1.0f);

        direction = vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z));
        direction = vu0_resize_copy(direction, 0.020000001f);
        if (moby->x67 & 0xFE) {
            s32 start = func_00476DF8(colors.a[func_00472E40(4)], moby->x67 >> 1);
            s32 end = func_00476DF8(0x4FFF, moby->x67 >> 1);
            func_00492678(&moby->position, &direction, start, end, 37, 50, 120, 1);
            vars->x28++;
        } else {
            func_00492678(&moby->position, &direction, colors.a[func_00472E40(4)], 0x4FFF, 37, 50, 120, 1);
            vars->x28++;
        }
    }
    moby->xF0 = func_00454328(moby->xF0, vars->x10);
    moby->xF4 = func_00454328(moby->xF4, vars->x14);
    if (vars->x24 != 0) {
        vu0_q old = moby->position;
        vec_add(&moby->position, &moby->position, &vars->velocity);
        if (func_004416B0(&old, &moby->position, 0x1000, moby, 0)) {
            vars->velocity = func_004FF150__pal(vars->velocity, D_00239880);
            vars->velocity = vu0_resize_at(&vars->velocity, length_of(vars->velocity) * 0.76f);
        }
    } else {
        moby->position = add_to(vars->velocity, moby->position);
    }
    vars->velocity = func_L01_005A3878(moby, vars->velocity, 0.00584f);
    if (func_L00_00698B90(moby->position, 0.0f)) {
        func_0046C6B0(moby);
        return;
    }
    fade_frames = vars->x1A / 4;
    if (vars->x18 < fade_frames) {
        moby->x70 = vars->x1C * (f32)vars->x18 / (f32)fade_frames;
    }
    if (func_00453D20(&vars->x18) || moby->x31 == 0) {
        func_0046C6B0(moby);
    }
}
