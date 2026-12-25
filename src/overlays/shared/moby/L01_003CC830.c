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
    s32 f54;
    u8 pad58[0x64 - 0x58];
    f32 f64;
} Vars;

typedef struct {
    u8 pad0[0x2FEA];
    u8 f2FEA;
    u8 pad2FEB[0x31F0 - 0x2FEB];
} Player;

typedef struct {
    u8 pad0[0x12];
    s16 f12;
    u8 pad14[0xC];
    s32 *f20;
    u8 pad24[0xC];
} Zone;

typedef struct {
    u8 pad0[0x20];
    Zone f20[1];
} ZoneTable;

typedef struct {
    vu0_q f0[4];
    u8 pad40[0x7C - 0x40];
    f32 f7C;
} Area;

u8 *D_00220B70 = 0;
extern vu0_q D_00220B90[];
vu0_q *D_00220BA0 = D_00220B90;
extern s32 D_0021E824;
extern u8 *hero_pointers[];
extern Player D_00368F60[];
typedef struct {
    s32 *f0;
} Count;

extern Count hero_count_ptr;
extern ZoneTable *D_00222C18;
extern Area *level_cuboids;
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
s32 func_L01_003CC830(u8 *moby, Vars *vars) {
    s32 i;
    Player *player;

    D_00220B70 = moby;
    moby[0x30] = 0xFF;
    if (vars->fA < 0) {
        if (D_0021E824 == 1) {
            vars->fA = -vars->fA;
        } else {
            vars->fA = (s32)vu0_lane_z(*(vu0_q *)(hero_pointers[0] + 0xA0)) - vars->fA;
        }
    }
    vars->f8 = vars->f0;
    vars->f4E = 1;
    vars->f64 = 1.0f;
    player = D_00368F60;
    for (i = 0; i < *hero_count_ptr.f0;) {
        weather_update_inside_flag(player->f2FEA, player);
        player = &D_00368F60[++i];
    }
    if (vars->f54 != -1) {
        Zone *zone = &D_00222C18->f20[vars->f54];

        s32 j;

        for (j = 0; j < zone->f12; j++) {
            Area *area = &level_cuboids[zone->f20[j]];

            if (vu0_read_x(square_length(area->f0[0])) < 1.0201f) {
                area->f0[3] = vu0_set_w(area->f0[3], vu0_w_bits(0));
            } else {
                area->f0[3] = vu0_set_w(area->f0[3], vu0_w_bits(0x3F800000));
            }
            vu0_store_x(&area->f7C, length(vu0_turn(*D_00220BA0, area->f0)));
        }
    }
    moby_set_state(moby, 1, -1);
    return 1;
}
