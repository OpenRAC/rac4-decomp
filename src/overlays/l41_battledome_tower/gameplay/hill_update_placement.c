/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/level_41.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x12];
    s16 point_count;
    u8 pad14[0x20 - 0x14];
    s32 *cuboid_indices;
    u8 pad24[0x30 - 0x24];
} AreaPath;

typedef struct {
    u8 pad0[0x20];
    AreaPath paths[1];
} Paths;

typedef struct {
    vu0_q rows[3];
    f32 f30;
    f32 f34;
    f32 f38;
    f32 f3C;
    u8 pad40[0x40];
} Cuboid;

typedef struct {
    s32 f0;
    s32 move_time;
    s32 path_index;
    s32 fC;
    s32 f10;
    u8 pad14[0x24 - 0x14];
    f32 size_x;
    f32 f28;
    u8 pad2C[2];
    u8 is_round;
    u8 pad2F;
    s32 cuboid_index;
    s32 used_cuboid_mask;
} HillArea;

typedef struct {
    u8 pad0[0x50];
    HillArea area;
} HillVars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0xAC - 0x21];
    HillVars *vars;
} Moby;

typedef struct {
    u8 pad0[0x2C];
    u8 hill_move_seconds;
} MatchRules;

extern MatchRules *match_rules;
extern Paths *level_areas;
extern Cuboid *level_cuboids;
extern s32 level_game_time[];
extern s32 hill_event_pending_kind0(Moby *);
extern s32 group_pick_unused_index(Moby *);
extern void hill_send_event0(Moby *);
extern void *moby_guber_event_new(void *, s32, s32, s32);

static __inline__ vu0_q length(vu0_q v) {
    vu0_q saved[2];
    vu0_q weight;

    v = vu0_square(v);
    weight = vu0_sum_xyz(v, vu0_ones());
    __asm__("vsqrt Q, %0x" : : "j"(weight));
    saved[0] = weight;
    __asm__("vwaitq");
    __asm__("vaddq.x %0, $vf0, Q" : "+j"(v));
    saved[1] = v;
    return v;
}

static __inline__ vu0_q join(vu0_q xy, vu0_q zw) {
    return pcpyld_asm(zw, xy);
}

/* Puts an object on a cuboid of its path, notes the size of it, and starts over when its time is up. */
s32 hill_update_placement(Moby *moby, s32 event) {
    HillVars *vars = moby->vars;
    HillArea *area = &vars->area;

    if (event != 0) {
        return 0;
    }
    if (moby->state == 1) {
        if (hill_event_pending_kind0(moby)) {
            return 0;
        }
        if (match_rules->hill_move_seconds != 0 || vars->area.f10 < 0) {
            if (vars->area.path_index != -1) {
                AreaPath *path = &level_areas->paths[vars->area.path_index];

                if (path != 0 && path->point_count > 0) {
                    s32 i = group_pick_unused_index(moby);

                    vars->area.cuboid_index = path->cuboid_indices[i];
                    vars->area.used_cuboid_mask |= 1 << i;
                }
            }
        } else {
            vars->area.cuboid_index = vars->area.f10;
            vars->area.used_cuboid_mask = 0;
        }
        if (vars->area.cuboid_index != -1) {
            Cuboid *box = &level_cuboids[vars->area.cuboid_index];

            moby->position = *(vu0_q *)&box->f30;
            if (box->f3C == 1.0f) {
                vars->area.is_round = 1;
            } else {
                vars->area.is_round = 0;
            }
            vu0_store_x(&vars->area.size_x, length(box->rows[1]));
            vu0_store_x(&vars->area.f28,
                        length(vu0_rotate_resident(join(vu0_xy_const(0x3F800000, 0x3F800000), vu0_z_const(0x3F800000)),
                                    box->rows[0], box->rows[1], box->rows[2])));
            hill_send_event0(moby);
        }
    } else if (moby->state == 4) {
        if (match_rules->hill_move_seconds != 0 && level_game_time[0] - area->move_time > match_rules->hill_move_seconds * 1000) {
            moby_guber_event_new(moby, 1, 0, 0xFA);
        }
    }
    return 0;
}
