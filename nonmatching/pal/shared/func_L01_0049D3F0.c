/* cflags: @divpad -mvu0-use-vf0-vf7 */
/* PAL near miss. BYTES 79/896 (21 words differ).
 * Check: python3 tools/check_func.py --version pal func_L01_0049D3F0 nonmatching/pal/shared/func_L01_0049D3F0.c --diff */
#include "common.h"
#include "vu0.h"

struct Moby;

typedef struct {
    struct Moby *target;
    s32 index;
    s32 count;
    u8 padC[4];
    vu0_q dir;
    vu0_q trail[30];
} Vars;

typedef struct Moby {
    vu0_q sphere;          /* in 1/1024 */
    vu0_q pos;             /* 0x10 */
    u8 state;              /* 0x20 */
    u8 pad21[0xAC - 0x21];
    Vars *vars;            /* 0xAC */
    u8 padB0[0x30];
    vu0_q front;           /* 0xE0 */
    f32 fF0;
    f32 fF4;
    f32 roll;              /* 0xF8 */
} Moby;

/* The trail's points as the disc addresses them: the shot's data moved on by one point each, the point at 0x20. */
typedef struct {
    u8 pad0[0x20];
    vu0_q point;
} Trail;

#define TRAIL(vars, i) (((Trail *)((u8 *)(vars) + (i) * 0x10))->point)

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

extern s32 D_00223220;
extern s32 D_L01_00222B9C[2];

extern f32 func_00472F70(void);
extern vu0_q func_004FF948(void *, f32, f32);
extern s32 func_L00_0060C1A0(vu0_q *, vu0_q *, vu0_q *, u32, u32, s32, s32, s32, s32);
extern f32 func_00454328(f32, f32);
extern Moby *func_L01_0049D770(Moby *);
extern void func_L01_0049D948(Moby *, Moby *);
extern void func_L01_0049DA68(Moby *);
extern void func_0046C6B0(Moby *);
extern void func_00476080(f32 *, f32, f32);
extern void func_00449A28(void *, void (*)(Moby *), Moby *);

static __inline__ void set_w(vu0_q *v, vu0_q w) {
    *v = vu0_set_w(*v, w);
}

/* The quadword (0, 0, 0, w) from the bits of w. */
static __inline__ vu0_q w_word(s32 w) {
    u64 zw;
    s32 a;

    __asm__("dsll32 %1, %2, 0" : "=&r"(a), "=r"(zw) : "r"(w));
    return vu0_upper(zw);
}

/* The length of a vector. */
static __inline__ f32 length(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(vu0_square(v), vu0_ones()), saved));
}

/* The length of a vector on the ground. */
static __inline__ f32 length_xy(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_square(v)), saved));
}

static __inline__ s32 is_farther_xy(vu0_q a, vu0_q b, f32 reach) {
    return reach < length_xy(vu0_sub_xyz(a, b));
}

/* v with a given length. */
static __inline__ vu0_q resized(const vu0_q *v, f32 length) {
    vu0_q saved[2];

    return vu0_resize_copy_apart_in(*v, length, saved);
}

/* A shot that seeks its target: flies on toward it, strikes it, and draws its fading trail. */
void func_L01_0049D3F0(Moby *moby) {
    Vars *vars = moby->vars;
    vu0_q slow;
    vu0_q position;
    vu0_q velocity;
    vu0_q way;
    f32 distance;
    s32 i;

    if (vars->target == 0) {
        moby->state = 1;
    }
    if (moby->state == 0) {
        vu0_q offset;

        offset = func_004FF948(&D_00223220, 1.0f, func_00472F70());
        position = vu0_add_xyz(moby->pos, offset);
        velocity = vu0_zero();
        set_w(&velocity, vu0_w_bits(0x3DCCCCCD));
        slow = resized(&moby->front, 0.10000001f);
        set_w(&slow, vu0_w_bits(0x3DCCCCCD));
        func_L00_0060C1A0(&position, &velocity, &slow, 0xFF2040FF, 0xFF2040FF, 0x11, 0x11, 0x11, -1);
        way = vu0_sub_xyz(vu0_scale_xyz(vars->target->sphere, vu0_const_x(0x3A800000)), moby->pos);
        distance = length(way);
        vars->dir = vu0_scale_xyz(way, vu0_float_x(0.6f / distance));
        moby->pos = vu0_add_xyz(moby->pos, vars->dir);
        moby->roll = func_00454328(moby->roll, 0.244346097f);
        if ((u8)is_farther_xy(moby->pos, vars->target->pos, distance)) {
            func_L01_0049D948(moby, vars->target);
            vars->target = func_L01_0049D770(moby);
        }
        vars->index = (vars->index + 1) % 30;
        vars->count = MAX(MIN(vars->count + 1, 30), 1);
        TRAIL(vars, vars->index) = moby->pos;
        set_w(&TRAIL(vars, vars->index), vu0_w_bits(0));
    } else {
        func_0046C6B0(moby);
        return;
    }
    for (i = 0; i < 30; i++) {
        f32 left = ((f32 *)&TRAIL(vars, i))[3];

        if (left > 0.0f) {
            f32 fade = left;

            func_00476080(&fade, 0.0f, 0.0588235296f);
            set_w(&TRAIL(vars, i), w_word(*(s32 *)&fade));
        }
    }
    func_00449A28(&D_L01_00222B9C, func_L01_0049DA68, moby);
}
