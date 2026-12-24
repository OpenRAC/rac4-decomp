/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"

typedef struct {
    vu0_q rows[4];
    u8 pad40[0x40];
} Place;

typedef struct {
    u8 pad0[0x204];
    f32 f204;
    u8 pad208[0x2CE8];
    void *f2EF0;
} Hero;

extern Place *D_00221478;
extern vu0_q D_00239770;
extern s32 func_004420A0(vu0_q *, f32, s32, void *);
extern f32 func_00473FE8(vu0_q, s32, s32, f32, f32);
extern void func_004FE1F0(vu0_q *, f32);
extern s32 func_00545420(vu0_q, vu0_q, Hero *);

/* Moves a point by a vector. */
static __inline__ void move(vu0_q *point, const vu0_q *by) {
    *point = vu0_add_xyz(*point, *by);
}

/* Turns a vector by a matrix. */
static __inline__ void turn(vu0_q *v, const vu0_q *m) {
    *v = vu0_turn_self(*v, m);
}

/* 1 if the hero fits at a point, standing along up. */
static __inline__ s32 fits_at(const vu0_q *point, const vu0_q *up, Hero *hero) {
    return func_00545420(*point, *up, hero);
}

/* Finds a free spot for a hero who enters at a place: pushed out of what he stands in, or else on one of two rings of
 * eight spots around the place. */
void func_005454D8(s32 index, vu0_q *spot, Hero *hero) {
    vu0_q m[3];
    s32 i, k;

    for (i = 0; func_004420A0(spot, hero->f204, 0x24, hero->f2EF0) && i < 4; i++) {
        *spot = vu0_add_xyz(*spot, vu0_sub_xyz(D_00239770, *spot));
    }
    if (!func_00545420(*spot, D_00221478[index].rows[2], hero)) {
        vu0_q up = vu0_scale_xyz(D_00221478[index].rows[2], vu0_float_x(hero->f204 * 1.05f));
        vu0_q at = D_00221478[index].rows[3];
        f32 reach = 4.0f;
        s32 found = 0;
        f32 ground = func_00473FE8(at, 0, 0, 1.0f, 32.0f);
        vu0_q middle;
        vu0_q way, next;
        s32 fits;
        s32 acc;

        at = vu0_set_z(at, vu0_float_x(ground));
        middle = vu0_add_xyz(at, up);
        for (i = 0; i < 2 && !found; i++) {
            func_004FE1F0(m, 0.78527313f);
            way = vu0_resize_at_acc(&D_00221478[index].rows[0], hero->f204 * reach, &acc);
            for (k = 0; k < 8 && !found; k++) {
                next = middle;
                move(&next, &way);
                fits = fits_at(&next, &D_00221478[index].rows[2], hero);
                if (fits != 1) {
                    turn(&way, m);
                } else {
                    *spot = next;
                    found = 1;
                    break;
                }
            }
            reach += 4.0f;
        }
    }
}
