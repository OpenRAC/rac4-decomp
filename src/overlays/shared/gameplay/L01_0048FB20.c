/* cflags: -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"

typedef struct {
    vu0_q rows[4];
    vu0_q inverse[4];
} Cuboid;

typedef struct {
    u8 pad0[0x12];
    s16 f12;
    u8 pad14[0x20 - 0x14];
    s32 *f20;
    u8 pad24[0x30 - 0x24];
} Path;

typedef struct {
    u8 pad0[0x20];
    Path paths[1];
} Paths;

/* A path behind the 0x20 bytes in front of the list. */
typedef struct {
    u8 pad0[0x20];
    Path f20;
} PathEntry;

typedef struct {
    s32 path_index;
    f32 f4;
    f32 f8;
    s32 fC;
    f32 f10;
    s32 interval;
    u8 f18;
    u8 pad19[3];
    void *f1C;
    void *f20;
    s32 timer;
    u8 f28;
    u8 pad29;
    u8 point_index;
    u8 random_order;
    u8 above_hero;
} Vars;

typedef struct {
    u8 pad0[0x20];
    u8 f20;
    u8 pad21[0xAC - 0x21];
    Vars *fAC;
    u8 padB0[0xBE - 0xB0];
    u8 fBE;
} Moby;

typedef struct {
    u8 pad0[0xA0];
    vu0_q fA0;
    u8 padB0[0x150 - 0xB0];
    vu0_q f150;
    u8 pad160[0x2F0 - 0x160];
    s32 f2F0;
    u8 pad2F4[0x2EF0 - 0x2F4];
    Moby *f2EF0;
} Hero;

typedef struct {
    f32 f0;
    f32 f4;
    f32 f8;
    u8 fC;
    u8 fD;
    vu0_q f10;
} Extra;

extern Paths *D_00222C18;
extern Cuboid *level_cuboids;
extern Hero *hero_pointers[];

extern s32 rand_int(s32, s32);
extern s32 timer_tick(s32 *);
extern s32 func_L01_0056B748(void *);
extern void moby_set_state(Moby *, s32, s32);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, Moby *, s32);
extern void func_L01_0056F298(void *, void *, vu0_q, vu0_q *, s32, Extra *);

/* Returns 1 the first time it is called for a moby and marks bit 0 of +0xBE. */
static __inline__ s32 first_frame(Moby *moby) {
    if ((moby->fBE ^ 1) & 1) {
        moby->fBE |= 1;
        return 1;
    }
    return 0;
}

/* Clears the spawner's running fields and returns it to state 0. */
static __inline__ void stop(Moby *moby, Vars *vars) {
    vars->f28 = 0;
    vars->f1C = NULL;
    vars->f20 = NULL;
    moby_set_state(moby, 0, -1);
}

/* Adds to the height of a point. */
static __inline__ void raise(vu0_q *v, vu0_q by) {
    *v = vu0_add_z(*v, by);
}

/* Adds a vector to a point. */
static __inline__ void move(vu0_q *v, vu0_q by) {
    *v = vu0_add_xyz(*v, by);
}

/* Update of an object that starts another one again and again: each time at the next, or a random, cuboid of its path, and if
 * set to it above a random hero with nothing over him. */
void func_L01_0048FB20(Moby *moby) {
    Vars *vars = moby->fAC;
    Extra extra;
    vu0_f4 turn __attribute__((aligned(16)));
    vu0_q from;
    vu0_q to;
    vu0_q height;
    vu0_q target;
    Cuboid *box;
    s32 count;
    PathEntry *path;
    s32 i;

    if (moby->f20 != 1) {
        return;
    }
    if (first_frame(moby)) {
        if (vars->random_order) {
            vars->point_index = rand_int(0, D_00222C18->paths[vars->path_index].f12 - 1);
        } else {
            vars->point_index = 0;
        }
    }
    if (!timer_tick(&vars->timer)) {
        return;
    }
    if (func_L01_0056B748(vars->f20)) {
        stop(moby, vars);
        return;
    }
    path = (PathEntry *)((u8 *)D_00222C18 + vars->path_index * sizeof(Path));
    count = path->f20.f12;
    if (count <= 0) {
        moby_set_state(moby, 0, -1);
        return;
    }
    box = &level_cuboids[path->f20.f20[vars->point_index]];
    if (vars->random_order) {
        vars->point_index = rand_int(0, count - 1);
    } else {
        vars->point_index++;
        if (vars->point_index >= D_00222C18->paths[vars->path_index].f12) {
            vars->point_index = 0;
        }
    }
    if (vars->fC != -1) {
        Cuboid *start = &level_cuboids[vars->fC];

        extra.f10 = start->rows[3];
        extra.f8 = vars->f10;
        extra.fD = 1;
    } else {
        extra.f0 = vars->f4;
        extra.f4 = vars->f8;
        extra.fD = 0;
    }
    extra.fC = vars->f18;
    target = box->rows[3];
    if (vars->above_hero) {
        Hero *hero;
        Hero *other;
        s32 k;
        s32 left = 0;

        for (k = 0, other = hero_pointers[0]; k < 10; other = hero_pointers[++k]) {
            if (other != NULL) {
                left++;
            }
        }
        left = rand_int(0, left - 1);

        for (i = 0, hero = hero_pointers[0]; i < 10; hero = hero_pointers[++i]) {
            if (hero == NULL) {
                continue;
            }
            if (left <= 0) {
                if (hero->f2F0) {
                    vu0_q ahead;
                    f32 frames;

                    height = vu0_lit_x(20.0f);
                    from = hero->fA0;
                    frames = rand_int(10, 0x46);
                    ahead = vu0_scale_xyz(hero->f150, vu0_float_x(frames));
                    ahead = vu0_set_z(ahead, vu0_lit_x(0.0f));
                    move(&from, ahead);
                    to = from;
                    raise(&to, height);
                    raise(&from, vu0_lit_x(3.0f));
                    if (!coll_test_line(&to, &from, 2, hero->f2EF0, 0)) {
                        target = hero->fA0;
                        move(&target, ahead);
                        raise(&target, height);
                    }
                }
            } else {
                left--;
            }
        }
    }
    *(vu0_q *)&turn = box->inverse[3];
    func_L01_0056F298(vars->f1C, vars->f20, target, (vu0_q *)&turn, 1, &extra);
    vars->timer = vars->interval;
    if (func_L01_0056B748(vars->f20)) {
        stop(moby, vars);
    }
}
