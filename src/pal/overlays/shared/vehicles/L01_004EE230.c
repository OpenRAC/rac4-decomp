/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct Moby Moby;
typedef struct Hero Hero;

typedef struct {
    u8 pad0[0x4C];
    s32 (*f4C)(Hero *);
} HeroMethods;

struct Hero {
    u8 pad0[0x14];
    HeroMethods *f14;
    u8 pad18[0x266D - 0x18];
    u8 f266D;
};

typedef struct {
    u8 pad0[0x8C];
    s32 f8C;
    u8 pad90[0x20];
    f32 fB0;
    u8 padB4[0x5C];
    vu0_q f110;
} Aim;

typedef struct {
    u8 pad0[0x180];
    Aim f180;
} Vars;

extern vu0_q D_00239860[];
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, Moby *, s32);
extern f32 func_00475FB0(f32, f32, f32);
extern void func_L00_005F4188(s32, void *, s32);
extern void func_L01_004E9948(Moby *, s32);
extern vu0_q func_L01_004ED018(void *);
extern s32 walker_target_count(Moby *, Vars *);
extern void func_L01_0053C428(s32, Moby *, s32, f32, vu0_q *, s32, s32, s32, f32, f32, f32, f32, f32, f32);

/* Distance between two points. */
static __inline__ f32 distance(vu0_q a, vu0_q b) {
    vu0_q saved[2];

    b = vu0_sub_xyz(a, b);
    return vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(vu0_square(b), vu0_ones()), saved));
}

/* Aims a gun: marks the target it is locked on, follows the line of fire to what it hits, and marks that point too.
 * aim, kind and from are read before they are set when first is 0, as on the disc (registers s0 and fp, slot 0x20). */
s32 func_L01_004EE230(Moby *moby, Vars *vars, Hero *hero, vu0_q *place, f32 *reach, s32 first) {
    vu0_q from;
    vu0_q end;
    vu0_q way;
    Aim *aim;
    s32 target;
    s32 kind;
    s32 color;
    f32 far;
    vu0_q *start;

    if (first != 0) {
        from = func_L01_004ED018(moby);
        kind = 0x26;
        aim = &vars->f180;
    }
    if (aim->fB0 > 0.0f) {
        target = aim->f8C;
        func_L00_005F4188(target, place, 0);
        far = distance(*place, from);
        *reach = far / 40.0f;
        far = fabs_asm(0.9f - far * 0.65f / 150.0f);
        if (hero->f266D != 0) {
            func_L01_0053C428(hero->f14->f4C(hero), moby, 0xFF4F4FFF, far, place, kind, -1, 4, 0.0f, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
        }
    } else {
        target = 0;
    }
    way = vu0_resize_copy(vu0_sub_xyz(aim->f110, from), 40.0f);
    end = vu0_add_xyz(from, way);
    start = &from;
    func_L01_004E9948(moby, 0);
    if (coll_test_line(start, &end, 0, moby, 0) != 0) {
        far = distance(from, D_00239860[0]) / 40.0f;
    } else {
        far = 1.0f;
    }
    func_L01_004E9948(moby, 1);
    if (far < *reach) {
        *reach = func_00475FB0(*reach, far, 0.23861672f);
    } else {
        *reach = func_00475FB0(*reach, far, 0.034792762f);
    }
    way = vu0_scale_xyz(way, vu0_float_x(*reach));
    far = *reach * 40.0f;
    end = vu0_add_xyz(from, way);
    if (target == 0) {
        *place = end;
    }
    color = walker_target_count(moby, vars) == 6 ? 0xFF0FFF8F : 0xFF0FFF0F;
    far = fabs_asm(0.9f - far * 0.65f / 150.0f);
    if (hero->f266D != 0) {
        func_L01_0053C428(hero->f14->f4C(hero), moby, color, far, &end, kind, -1, 4, 0.0f, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
    }
    return target;
}
