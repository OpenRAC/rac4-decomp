/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0xAC - 0x20];
    struct Vars *vars;
} Moby;

typedef struct Vars {
    u8 pad00[0x58];
    f32 radius;
    u8 pad5C[4];
    f32 damage;
} Vars;

typedef struct {
    u8 pad00[0x30];
} Record;

extern void damage_record_init(void *, void *, s32, vu0_q, f32);
extern s32 coll_test_line(void *, void *, s32, void *, void *);

/* Runs a damage line round an object's rim in 32 steps. */
void arena_missile_damage_ring(Moby *moby) {
    Record record;
    f32 pair[2];
    struct {
        vu0_q to, from;
    } line;
    s32 vf15;
    s32 i;
    f32 angle;
    Vars *vars = moby->vars;

    damage_record_init(&record, moby, 0x801, vu0_pack(vu0_pair_const(0, 0), vu0_pair_const(0, 0)), vars->damage);
    {
        f32 radius = vars->radius;

        vu0_sin_cos(3.1415927f, pair, vf15);
        line.from = vu0_set_xyz(line.from, vu0_pack(vu0_pair_floats(pair[1] * radius, pair[0] * radius), vu0_pair_const(0, 0)));
    }
    line.from = vu0_add_xyz(line.from, moby->position);
    for (i = 0; i < 32; i++) {
        if (i < 31) {
            f32 radius = vars->radius;

            angle = (f32)(i + 1) * 6.2831855f * 0.03125f - 3.1415927f;
            vu0_sin_cos(angle, pair, vf15);
            line.to = vu0_set_xyz(line.to, vu0_pack(vu0_pair_floats(pair[1] * radius, pair[0] * radius), vu0_pair_const(0, 0)));
        } else {
            f32 radius = vars->radius;

            vu0_sin_cos(3.1415927f, pair, vf15);
            line.to = vu0_set_xyz(line.to, vu0_pack(vu0_pair_floats(pair[1] * radius, pair[0] * radius), vu0_pair_const(0, 0)));
        }
        line.to = vu0_add_xyz(line.to, moby->position);
        coll_test_line(&line.from, &line.to, 0, 0, &record);
        line.from = line.to;
    }
}
