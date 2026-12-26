/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q start_position;
} RailSpline;

typedef struct {
    u8 pad0[0x10];
    RailSpline *spline;
    u8 pad14[0xC];
} RailRecord;

typedef struct {
    s32 rail_index;
    u8 pad4[0xFC];
    RailRecord *rail;
    u8 pad104[8];
    s32 required_level_value;
} RouteGateVars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x11];
    u8 is_drawn;
    u8 pad32[2];
    u16 mode_flags;
    u8 pad36[0x62];
    s32 collision;
    u8 pad9C[0x10];
    RouteGateVars *pvars;
} MobyView;

typedef struct {
    RailRecord *records;
    s32 f4;
} RailTable;


typedef struct {
    RailRecord e[1];
} Table;

extern s32 level_asset_load[];
extern Table *D_00222BF4;
extern s32 level_rail_record_count;
extern void moby_set_state(void *, s32, s32);

static __inline__ f32 square(vu0_q v) {
    vu0_q saved[1];
    vu0_q sum = vu0_sum_lo_xyz(vu0_mul(v, v), vu0_ones());

    saved[0] = sum;
    return vu0_read_x(sum);
}

/* Hides the moby, finds its entry by number or, when the number is -1, by being within 0.5 units
   of its position, and sets its state according to whether the stored level value matches. */
void route_gate_bind_rail(MobyView *moby) {
    RouteGateVars *vars = moby->pvars;
    s32 i;

    moby->collision = 0;
    moby->mode_flags |= 1;
    moby->is_drawn = 0;
    if (vars->rail_index != -1) {
        vars->rail = &D_00222BF4->e[vars->rail_index];
    } else {
        for (i = 0; i < level_rail_record_count; i++) {
            Table *table;

            do {
                table = D_00222BF4;
            } while (0);
            if (square(vu0_sub_xyz(table->e[i].spline->start_position, moby->position)) < 0.25f) {
                vars->rail = &D_00222BF4->e[i];
                break;
            }
        }
    }
    if (level_asset_load[0] == vars->required_level_value) {
        moby_set_state(moby, 1, -1);
    } else {
        moby_set_state(moby, 3, -1);
    }
}
