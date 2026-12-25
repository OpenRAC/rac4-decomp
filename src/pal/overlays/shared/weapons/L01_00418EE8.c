/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"

typedef struct {
    vu0_q f0, f10, f20;
} Axes;
typedef struct {
    vu0_q velocity;
    f32 f10;
    s16 f14;
    u8 f16;
    u8 f17;
    f32 f18;
    f32 f1C;
    u8 pad20[2];
    u8 f22;
    u8 pad23;
    s32 f24;
    s32 f28;
    u8 pad2C[4];
    s16 f30;
    u8 f32;
    u8 f33;
    u8 pad34[8];
    f32 f3C;
    u8 pad40[0x10];
    vu0_q target;
    vu0_q up;
    s32 f70, f74, f78, f7C;
} Vars;
typedef struct {
    u8 pad0[0x24];
    f32 f24;
} Class;
typedef struct Moby Moby;
struct Moby {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[3];
    u8 f23;
    Class *f24;
    u8 pad28[8];
    u8 f30;
    u8 pad31;
    s16 f32;
    u16 f34;
    u8 pad36[0x2A];
    s32 color;
    u8 pad64[0xC];
    f32 f70;
    u8 pad74[0x24];
    s32 f98;
    u8 pad9C[0x10];
    Vars *vars;
    u8 padB0[8];
    Moby *fB8;
    u8 padBC[2];
    u8 fBE;
    u8 padBF;
    Axes axes;
};
typedef struct {
    u8 pad0[0x20];
    Axes view;
    u8 pad50[0x2A8];
    s16 f2F8;
    u8 pad2FA[0x23EA];
    s32 f26E4;
    u8 pad26E8[0x808];
    Moby *f2EF0;
    u8 pad2EF4[0x1C];
    u8 f2F10;
    u8 pad2F11[3];
    s32 f2F14;
} Hero;
typedef struct {
    void (*f0)(s32);
} Hook;

typedef struct {
    s32 value;
} Setting;
extern Setting D_0021EE54;
extern vu0_q D_00239860;
extern const s32 D_L01_003B1DD0[];
extern Moby *func_0046C1F0(s32, s32);
extern void func_00474368(void *, s32, s32);
extern s32 func_L01_00418E40(Hero *);
extern s16 func_005492C0(s32, s32);
extern Hook *func_0046DD08(s32, s32, s32);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, void *, s32);
extern f32 func_00472F70(void);
extern f32 func_00472F10(f32, f32);
extern void func_004EB3C0(Hero *, vu0_q *, vu0_q *);

/* The distance between two points; ones is (1, 1, 1, 1). */
static __inline__ f32 distance(vu0_q a, vu0_q b, vu0_q ones) {
    vu0_q saved[2];

    a = vu0_sub_xyz(a, b);
    a = vu0_mul(a, a);
    return vu0_read_x(vu0_sqrt_in_slot(vu0_sum_slot_xyz(a, ones, saved), saved));
}

/* vu0_normalize_in with slots of its own. */
static __inline__ void normalize(vu0_q *unit) {
    vu0_q saved[2];

    vu0_normalize_in(unit, saved);
}

/* The sum of a point and a vector in memory; a vector in memory times a factor. */
static __inline__ vu0_q add_to(vu0_q point, const vu0_q *v) {
    return vu0_add_xyz(point, *v);
}
static __inline__ vu0_q scaled(const vu0_q *v, vu0_q factor) {
    return vu0_scale_xyz(*v, factor);
}

/* Whether there is a hero whose field at 0x2F8 is set. */
static __inline__ s32 is_set(Hero **hero) {
    return *hero != 0 && (*hero)->f2F8 != 0;
}

/* Finds the axes a hero looks along. */
static __inline__ void find_view(Axes **view, Hero *hero) {
    *view = &hero->view;
}

/* Give the second and the third axis a length. */
static __inline__ void set_width(Axes *axes, f32 length) {
    axes->f10 = vu0_resize_copy(axes->f10, length);
}
static __inline__ void set_height(Axes *axes, f32 length) {
    axes->f20 = vu0_resize_copy(axes->f20, length);
}

/* Creates a shot that flies from one point to another: its axes, colour, speed and spin, the point it will hit, and the bits of its team.
 * Returns the new object, or 0 without one. */
Moby *func_L01_00418EE8(s32 unused, Hero *hero, vu0_q from, vu0_q to, s32 flag) {
    vu0_q ahead, back;
    vu0_q way;
    Moby *moby = func_0046C1F0(0x10A9, 0x80);
    Vars *vars;
    Axes *view;
    Hook *hook;
    f32 range;
    f32 time;
    s32 kind;

    if (moby == 0) {
        return 0;
    }
    vars = moby->vars;
    moby->f30 = moby->f32 = 0xFF;
    if (flag) {
        func_00474368(moby, 1, -1);
    } else {
        func_00474368(moby, 0, -1);
    }
    moby->fB8 = hero->f2EF0;
    vars->f18 = 0.2f;
    vars->f1C = 0.01f;
    moby->axes = hero->f2EF0->axes;
    set_width(&moby->axes, vars->f18);
    set_height(&moby->axes, vars->f1C);
    kind = func_L01_00418E40(hero);
    find_view(&view, hero);
    range = 1.6f;
    vars->f33 = kind;
    vars->f16 = hero->f2F10;
    vars->f17 = func_005492C0(hero->f26E4, 8);
    moby->position = from;
    moby->color = D_L01_003B1DD0[kind];
    ahead = add_to(to, &view->f20);
    back = vu0_sub_xyz(to, scaled(&view->f20, vu0_const_x(0x40400000)));
    if (D_0021EE54.value == 1) {
        range = 1.2f;
    }
    hook = func_0046DD08(0x260A, 0, 4);
    if (hook) {
        hook->f0(0);
    }
    if (coll_test_line(&ahead, &back, 0x82, 0, 0)) {
        vars->target = vu0_add_xyz(D_00239860, vu0_scale_xyz(view->f20, vu0_float_x(range)));
    } else {
        vars->target = to;
    }
    if (hook) {
        hook->f0(1);
    }
    time = distance(to, from, vu0_ones()) / 17.0f;
    way = vu0_sub_xyz(to, from);
    normalize(&way);
    vars->velocity = vu0_scale_xyz(way, vu0_float_x(time));
    vars->f10 = func_00472F70();
    vars->f24 = -1;
    vars->f30 = 0x21;
    vars->f14 = 0;
    vars->f28 = 0;
    moby->f70 = moby->f24->f24 * 3.25f;
    moby->f34 |= 0x904;
    moby->f23 = 0x32;
    moby->f98 = 0;
    vars->f70 = 0;
    vars->f74 = 0;
    vars->f78 = 0;
    vars->f7C = 0;
    vars->f3C = func_00472F10(-0.049999997f, -0.03f);
    vars->f32 = 0;
    vars->f22 = is_set(&hero);
    func_004EB3C0(hero, &moby->position, &vars->up);
    vars->up = vu0_resize_copy(vars->up, 0.0048f);
    if (D_0021EE54.value == 1) {
        if (hero->f2F14 == 0) {
            moby->fBE = (moby->fBE | 0x10) & 0xF7;
        } else if (hero->f2F14 == 1) {
            moby->fBE = (moby->fBE | 8) & 0xEF;
        } else {
            moby->fBE &= 0xE7;
        }
    }
    return moby;
}
