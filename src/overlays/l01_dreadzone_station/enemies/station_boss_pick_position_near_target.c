/* cflags: @divpad -mvu0-use-vf0-vf3 -G16 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct {
    u8 pad[0x18];
    u8 *entry;
} CollContext;

typedef struct {
    u8 pad0[0x310];
    vu0_q center;
    u8 *target;
    u8 pad324[0x720 - 0x324];
    vu0_q goal;
} Data;

extern f32 math_cos(f32);
extern f32 math_sin(f32);
extern void player_mobys_restore_collision_except(s32);
extern void player_mobys_clear_collision(void);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, u8 *, s32);
extern void moby_set_state(void *, s32, s32);

extern CollContext trace_result;
extern vu0_q station_boss_arena_center;

static __inline__ vu0_q load_quad(vu0_q *p)
{
    return *p;
}

static __inline__ s32 hit_entry(CollContext *context)
{
    u8 *entry = context->entry;
    s32 valid = 0;

    if (entry != 0 && entry[0x20] != 0xFE && entry[0x20] != 0xFD &&
        (*(s16 *)(entry + 0xBC) == 0x186D || *(s16 *)(entry + 0xBC) == 0x10A9)) {
        valid = 1;
    }
    return (u8)valid;
}

/* Tries ten points on a circle of radius 15 around the tracked target, keeps those within 29 of
   the point at `station_boss_arena_center` with a clear trace from the center, and stores the one nearest the
   boss as the goal. Returns 1 when one was found, else stores the boss's own position and
   returns 0. */
s32 station_boss_pick_position_near_target(u8 *moby)
{
    vu0_q points[10];
    s32 usable[10];
    vu0_q saved[2];
    Data *vars = *(Data **)(moby + 0xAC);
    s32 i;
    s32 best;
    f32 nearest;
    s32 wait;

    for (wait = 9; wait != -1; wait--) {
    }
    if (vars->target != 0) {
        for (i = 0; i < 10; i++) {
            f32 angle = (f32)i * 6.2831855f / 10.0f;
            vu0_q diff;
            f32 c;
            vu0_q anchor;

            *(u128 *)&points[i] = *(u128 *)&vars->center;
            c = math_cos(angle) * 15.0f;
            points[i] = vu0_add_x(points[i], vu0_float_x(c));
            c = math_sin(angle) * 15.0f;
            anchor = load_quad(&station_boss_arena_center);
            points[i] = vu0_add_y(points[i], vu0_float_x(c));
            points[i] = vu0_add_z(points[i], vu0_const_x(0));
            usable[i] = 1;
            diff = vu0_sub_xyz(points[i], anchor);
            if (!(29.0f < vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_mul(diff, diff)), saved)))) {
                u8 *target = vars->target;
                s32 hit;

                player_mobys_restore_collision_except(-1);
                hit = coll_test_line(&vars->center, &points[i], 0, target, 0);
                if (hit) {
                    if (hit_entry(&trace_result)) {
                        u8 *entry = trace_result.entry;
                        if ((u8)(entry[0x20] ^ 3) == 0)
                            moby_set_state(entry, 4, -1);
                    }
                }
                player_mobys_clear_collision();
                if (!hit) {
                    continue;
                }
            }
            usable[i] = 0;
        }
        best = -1;
        nearest = 100000.0f;
        for (i = 0; i < 10; i++) {
            if (usable[i]) {
                vu0_q diff = vu0_sub_xyz(*(vu0_q *)(moby + 0x10), points[i]);
                f32 distance = vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_mul(diff, diff)), saved));

                if (distance < nearest) {
                    nearest = distance;
                    best = i;
                }
            }
        }
        if (best != -1) {
            vars->goal = *(points + best);
            return 1;
        }
    }
    vars->goal = *(vu0_q *)(moby + 0x10);
    return 0;
}
