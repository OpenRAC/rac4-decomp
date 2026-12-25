/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_05.h"

typedef struct {
    u8 pad0[0x30];
    u8 f30;
} Node;
typedef struct {
    u8 pad0[0xD0];
    Node *nodes[16];
    s32 count;
} Group;
typedef struct {
    u8 pad0[0x1A0];
    s16 f1A0;
} Wave;
typedef struct {
    s32 path;
    f32 f4;
    f32 f8;
    u8 fC;
    u8 padD[3];
    f32 progress;
    u8 pad14[4];
    u8 f18;
    u8 pad19[7];
    Group *group;
    Wave *wave;
    s32 timer;
    u8 f2C;
    u8 finished;
    u8 step;
    u8 random;
} Vars;
typedef struct {
    u8 pad0[0x20];
    u8 state;
    u8 pad21[0xAC - 0x21];
    Vars *vars;
} Moby;
typedef struct {
    u8 pad0[0x12];
    s16 count;
    u8 pad14[0xC];
    s32 *places;
    u8 pad24[0xC];
} Path;
typedef struct {
    u8 pad0[0x20];
    Path paths[1];
} Paths;
typedef struct {
    vu0_q q;
} Vector;
typedef struct {
    vu0_q rows[4];
    vu0_q inverse[4];
} Cuboid;
typedef struct {
    f32 f0;
    f32 f4;
    u8 pad8[4];
    u8 fC;
    u8 fD;
    u8 padE[0x12];
} __attribute__((aligned(16))) Extra;

extern Paths *D_00222A18;
extern Cuboid *level_cuboids;
extern s32 timer_tick(s32 *);
extern s32 rand_int(s32, s32);
extern f32 math_ease_cosine(f32);
extern s32 func_L01_0056B748(void *);
extern void func_L01_0056F298(void *, void *, vu0_q, vu0_q *, s32, Extra *);

/* Marks the spawner finished: clears its group and wave and rearms the timer at 120 frames. */
static __inline__ void finish(Vars *vars) {
    vars->f2C = 0;
    vars->finished = 1;
    vars->group = 0;
    vars->wave = 0;
    vars->f18 = 1;
    vars->timer = 120;
}

/* Sends out a wave: whenever its timer runs out it picks the next or a random place of its path and spawns there, until the wave is used up. */
s32 func_L05_004C2090(Moby *spawner) {
    Vars *vars = spawner->vars;

    if (func_L01_0056B748(vars->wave)) {
        finish(vars);
        return 1;
    }
    if (spawner->state == 2 && timer_tick(&vars->timer)) {
        Extra extra;
        Vector turn;
        vu0_q place;
        Cuboid *cuboid;
        f32 rise;
        s32 i;

        if (vars->random) {
            vars->step = rand_int(0, D_00222A18->paths[vars->path].count - 1);
        } else {
            vars->step = (vars->step + 1) % D_00222A18->paths[vars->path].count;
        }
        cuboid = &level_cuboids[D_00222A18->paths[vars->path].places[vars->step]];
        extra.f0 = vars->f4;
        extra.f4 = vars->f8;
        extra.fD = 0;
        extra.fC = vars->fC;
        place = cuboid->rows[3];
        rise = math_ease_cosine(vars->progress) * -6.0f;
        turn.q = cuboid->inverse[3];
        place = vu0_add_z(place, vu0_float_x(rise));
        func_L01_0056F298(vars->group, vars->wave, place, &turn.q, 1, &extra);
        if (vars->group) {
            for (i = 0; i < vars->group->count; i++) {
                vars->group->nodes[i]->f30 = 0xFF;
            }
        }
        if (vars->wave) {
            vars->timer = vars->wave->f1A0;
        } else {
            vars->timer = 30;
        }
        if (func_L01_0056B748(vars->wave)) {
            finish(vars);
        }
    }
    return 1;
}
