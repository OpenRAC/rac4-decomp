/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0xA0];
    vu0_q pos;
    u8 padB0[0x440 - 0xB0];
    union { vu0_q q; f32 f[4]; } rail;
    u8 pad450[0x4A0 - 0x450];
    void *path;
    s32 node;
    f32 part;
    u8 pad4AC[0x4C4 - 0x4AC];
    s32 way;
    u8 pad4C8[0x25CC - 0x4C8];
    s32 state;
} Hero;
typedef struct {
    u8 pad0[0x10];
    void *path;
    u8 pad14[0xC];
} Rail;
typedef struct {
    s32 rails[4];
} Vars;
typedef struct {
    u8 pad0[0xAC];
    Vars *vars;
} Moby;

typedef struct {
    f32 value;
} Height;

s32 progress_mover_carry_mode = 0;
Height progress_mover_rider_height_offset = { 0.0f };
extern Hero *hero_pointers[];
extern Rail *D_00222BF4;
extern s32 path_project_point(void *, f32, vu0_q *, vu0_q *, s32 *, f32 *, s32, f32, f32);

/* One of the rails. */
static __inline__ Rail *rail_at(Rail *rails, s32 index) {
    return rails + index;
}

/* Whether a point lies below a height. */
static __inline__ s32 below(vu0_q a, f32 b) {
    s32 result = 1;
    if (!(vec_z(a) < b)) {
        result = 0;
    }
    return (u8)result;
}

/* Keeps every player who hangs on one of the object's rails at its height, in one of four ways. */
void progress_mover_carry_riders(Moby *moby, s32 index) {
    Rail *rail = rail_at(D_00222BF4, moby->vars->rails[index]);
    Hero *hero;
    s32 i;

    for (i = 0; hero = hero_pointers[i], i < 10; i++) {
        s32 hanging = 0x27;

        if (hero && (hero->state == hanging || hero->state == 0x2A) && hero->path == rail->path) {
            vu0_q before = hero->rail.q;

            path_project_point(hero->path, 999.0f, &hero->pos, &hero->rail.q, &hero->node, &hero->part, hero->way, 2.0f, 2.5f);
            if (progress_mover_carry_mode == 1) {
                if (below(before, vu0_lane_z(hero->rail.q))) {
                    hero->pos = vu0_add_z(hero->pos, vu0_float_x(vu0_lane_z(hero->rail.q) - vec_z(before) + progress_mover_rider_height_offset.value));
                }
            }
            if (progress_mover_carry_mode == 2) {
                hero->pos = vu0_set_z(hero->pos, vu0_float_x(vu0_lane_z(hero->rail.q) + progress_mover_rider_height_offset.value));
            }
            if (progress_mover_carry_mode == 3) {
                hero->pos = hero->rail.q;
                hero->pos = vu0_add_z(hero->pos, vu0_load_x(progress_mover_rider_height_offset.value));
            }
            if (progress_mover_carry_mode == 4) {
                hero->pos = vu0_set_xy(hero->pos, hero->rail.q);
            }
        }
    }
}
