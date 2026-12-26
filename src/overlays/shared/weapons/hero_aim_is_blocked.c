/* cflags: @divpad -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    vu0_q q;
} Vector;

typedef struct {
    u8 pad0[0x20];
    u8 state;
    u8 pad21[0x9B];
    s16 cls;
} Moby;

typedef struct {
    vu0_q position;
    u8 pad10[0x380];
    vu0_q forward;
} Camera;

typedef struct {
    u8 pad0[0x40];
    vu0_q f40;
    u8 pad50[0x50];
    vu0_q position;
    u8 padB0[0x1A30];
    s32 view_mode;
    u8 pad1AE4[0xB7C];
    u8 weapon_lowered;
    u8 pad2661[0x88F];
    Moby *moby;
    u8 pad2EF4[8];
    Camera *camera;
} Hero;

extern s32 coll_test_line(vu0_q *, vu0_q *, s32, Moby *, s32);
extern Moby *coll_hit_moby[];

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r = v;

    vu0_normalize(&r);
    return r;
}

/* A unit direction as a step of 1.5. */
static __inline__ vu0_q far(const vu0_q *v) {
    vu0_q r = *v;

    r = vu0_scale_xyz(r, vu0_const_x(0x3FC00000));
    return r;
}

/* Tells whether something stands between the hero's shoulder and a point he aims at. */
s32 hero_aim_is_blocked(vu0_q point, Vector direction, s32 unused, Hero *hero) {
    vu0_q from, to;
    vu0_q ahead, step;
    Moby *moby;

    vu0_normalize(&direction.q);
    ahead = far(&hero->f40);
    step = far(&direction.q);
    from = vu0_add_xyz(hero->position, ahead);
    to = vu0_add_xyz(from, step);
    if (hero->view_mode != 0) {
        vu0_q aim = vu0_add_xyz(hero->camera->position, vu0_scale_xyz(hero->camera->forward, vu0_from_quad(vu0_const_x(0x41A00000))));

        aim = unit_of(vu0_sub_xyz(aim, from));
        step = far(&aim);
        to = vu0_add_xyz(from, step);
    }
    if (coll_test_line(&from, &to, 2, 0, 0) && hero->weapon_lowered != 0) {
        return 1;
    }
    step = far(&direction.q);
    from = vu0_sub_xyz(point, step);
    step = vu0_scale_xyz(direction.q, vu0_const_x(0x3E800000));
    to = vu0_add_xyz(point, step);
    if (coll_test_line(&from, &to, 0, hero->moby, 0)) {
        moby = coll_hit_moby[0];
        if (moby != 0 && moby->state != 0xFE && moby->state != 0xFD && moby->cls == 0x24F3) {
            return 1;
        }
    }
    return 0;
}
