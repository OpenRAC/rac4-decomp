/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    u8 f0;
    u8 pad1[7];
    u8 f8;
    u8 pad9;
    s16 fA;
    u8 padC[0x4E - 0xC];
    u8 f4E;
    u8 pad4F[5];
    s32 zone_index;
    u8 pad58[0x64 - 0x58];
    f32 f64;
} VolumeMobyVars;

typedef struct {
    u8 pad0[0x2FEA];
    u8 net_slot;
    u8 pad2FEB[0x31F0 - 0x2FEB];
} Player;

typedef struct {
    u8 pad0[0x12];
    s16 area_count;
    u8 pad14[0xC];
    s32 *area_ids;
    u8 pad24[0xC];
} AreaZone;

typedef struct {
    u8 pad0[0x20];
    AreaZone zones[1];
} AreaZoneTable;

typedef struct {
    vu0_q basis[4];
    u8 pad40[0x7C - 0x40];
    f32 f7C;
} Cuboid;

u8 *weather_controller_moby = 0;
extern vu0_q volume_unit_diagonal[];
vu0_q *volume_unit_diagonal_ptr = volume_unit_diagonal;
extern s32 multiplayer_match_mode;
extern u8 *hero_pointers[];
extern Player hero_list_full[];
typedef struct {
    s32 *hero_count;
} Count;

extern Count hero_count_ptr;
extern AreaZoneTable *level_areas;
extern Cuboid *level_cuboids;
extern void weather_update_inside_flag(s32, Player *);
extern void moby_set_state(u8 *, s32, s32);

static __inline__ vu0_q square_length(vu0_q v) {
    vu0_q saved[1];
    vu0_q r = vu0_reduce_xyz(vu0_square(v), vu0_ones());

    saved[0] = r;
    return r;
}

static __inline__ vu0_q length(vu0_q v) {
    vu0_q saved[2];
    vu0_q r = vu0_sum_slot_xyz(vu0_square(v), vu0_ones(), saved);

    __asm__("vsqrt Q, %0x" : : "j"(r));
    saved[0] = r;
    __asm__("vwaitq");
    __asm__("vaddq.x %0, $vf0, Q" : "+j"(r));
    saved[1] = r;
    return r;
}

/* Sets the object up, tells every player's zone test, and measures the areas of its zone. */
s32 volume_moby_init(u8 *moby, VolumeMobyVars *vars) {
    s32 i;
    Player *player;

    weather_controller_moby = moby;
    moby[0x30] = 0xFF;
    if (vars->fA < 0) {
        if (multiplayer_match_mode == 1) {
            vars->fA = -vars->fA;
        } else {
            vars->fA = (s32)vu0_lane_z(*(vu0_q *)(hero_pointers[0] + 0xA0)) - vars->fA;
        }
    }
    vars->f8 = vars->f0;
    vars->f4E = 1;
    vars->f64 = 1.0f;
    player = hero_list_full;
    for (i = 0; i < *hero_count_ptr.hero_count;) {
        weather_update_inside_flag(player->net_slot, player);
        player = &hero_list_full[++i];
    }
    if (vars->zone_index != -1) {
        AreaZone *zone = &level_areas->zones[vars->zone_index];

        s32 j;

        for (j = 0; j < zone->area_count; j++) {
            Cuboid *area = &level_cuboids[zone->area_ids[j]];

            if (vu0_read_x(square_length(area->basis[0])) < 1.0201f) {
                area->basis[3] = vu0_set_w(area->basis[3], vu0_w_bits(0));
            } else {
                area->basis[3] = vu0_set_w(area->basis[3], vu0_w_bits(0x3F800000));
            }
            vu0_store_x(&area->f7C, length(vu0_turn(*volume_unit_diagonal_ptr, area->basis)));
        }
    }
    moby_set_state(moby, 1, -1);
    return 1;
}
