/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct Moby Moby;

typedef struct {
    s32 id;
    u8 pad4[0x266D - 4];
    u8 is_local;
    u8 pad266E[0x2F00 - 0x266E];
    s32 pad;
    u8 pad2F04[0x2F10 - 0x2F04];
    s32 player_index;
} Player;

typedef struct {
    u8 pad0[0x2B8];
    Player *driver;
    Player *passenger;
    u8 pad2C0[0x30C - 0x2C0];
    s32 team;
    u8 pad310[0x31C - 0x310];
    f32 f31C;
} Vehicle;

typedef struct {
    u8 pad0[0x2E0];
    Vehicle *vehicle;
    u8 pad2E4[0x340 - 0x2E4];
    s32 beam_group;
} WalkerVars;

struct Moby {
    u8 pad0[0x90];
    s32 owner;
    u8 pad94[0xAC - 0x94];
    WalkerVars *pvars;
};

typedef struct {
    s32 color;
    u8 pad4[0xC];
} Team;

extern s32 multiplayer_match_mode;
extern s32 coop_campaign_active;
extern Team shot_colors_l01[];
extern vu0_q D_L01_003AB8E0[];
vu0_q *walker_beam_muzzle_offsets_ptr = D_L01_003AB8E0;

extern Moby *missile_spawn(Moby *, s32, s32, vu0_q *, vu0_q *, s32, s32, f32, f32, f32, f32, f32);
extern s32 moby_group_create(Moby *);
extern s32 moby_group_add(s32, Moby *);
extern s32 sound_play_moby(s32, s32, Moby *);
extern s32 color_mix(s32, s32, f32);
extern Moby *flash_spawn(Moby *, vu0_q, vu0_q *, s32, s32, s32, f32, f32, f32);
extern void func_L01_00441938(Moby *, vu0_q, vu0_q *, f32, f32, f32, f32, s32, s32, s32);
extern void rumble_start_id(s32, s32);

/* The constant vector of the words of four floats, x and y made first. */
#define VECTOR(x, y, z, w)                      \
    __extension__({                             \
        vu0_q xy = vu0_pair_const_q(x, y);      \
        vu0_q zw = vu0_pair_const_q(z, w);      \
        vu0_join(xy, zw);                       \
    })

/* v made one unit long. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_normalize(&v);
    return v;
}

/* Fires the beam of one of a vehicle's guns for its driver, with a flash at the muzzle and a second one behind it. Returns the
 * beam, or 0 when there is none. */
Moby *walker_fire_beam(Moby *moby, vu0_q way, s32 gun, s32 kind, s32 color) {
    WalkerVars *vars = moby->pvars;
    Vehicle *vehicle = vars->vehicle;
    Player *shooter = 0;
    s32 id = -1;
    vu0_q tip, direction, back, place;
    s32 first, second;
    Moby *beam, *flash;

    gun--;
    if (gun < 0) {
        return 0;
    }
    if (vehicle->passenger != 0) {
        shooter = vehicle->passenger;
        id = shooter->player_index;
    } else if (multiplayer_match_mode == 0 && coop_campaign_active == 0 && vehicle->driver != 0) {
        shooter = vehicle->driver;
        id = shooter->player_index;
    }
    tip = walker_beam_muzzle_offsets_ptr[gun];
    beam = missile_spawn(moby, kind, gun + 0xD, &tip, &way, id, color, 0.027777778f, 0.6666667f, 15.0f, *(f32 *)((u8 *)vehicle + 0x31C), 0.0f);
    if (beam != 0) {
        if (shooter != 0) {
            beam->owner = shooter->id;
        }
        if (vars->beam_group == 0xFF) {
            vars->beam_group = moby_group_create(beam);
        } else {
            moby_group_add(vars->beam_group, beam);
        }
        sound_play_moby(2, 0, moby);
        first = color_mix(shot_colors_l01[vehicle->team].color | 0x80000000, 0x80808080, 0.25f);
        second = color_mix(shot_colors_l01[vehicle->team].color | 0xA0000000, 0xA0808080, 0.25f);
        place = VECTOR(0x3C23D70A, 0, 0, 0x3F800000);
        direction = unit_of(walker_beam_muzzle_offsets_ptr[gun]);
        flash = flash_spawn(moby, place, &direction, gun + 0xD, first, second,
                                  0.3f, 0.75f, 5.0f);
        if (flash != 0) {
            first = color_mix(shot_colors_l01[vehicle->team].color | 0x20000000, 0x20808080, 0.5f);
            second = color_mix(shot_colors_l01[vehicle->team].color | 0x70000000, 0x70808080, 0.5f);
            back = VECTOR(0xBF800000, 0, 0, 0);
            place = VECTOR(0xBD4CCCCD, 0, 0, 0x3F800000);
            func_L01_00441938(flash, place, &back, 0.5f, 0.8f, 0.35f, 0.125f, gun + 0x13, first, second);
        }
        if (vehicle->passenger != 0 && vehicle->passenger->is_local != 0) {
            rumble_start_id(0x1B, vehicle->passenger->pad);
        } else if (multiplayer_match_mode == 0 && coop_campaign_active == 0 && vehicle->driver != 0) {
            rumble_start_id(0x1B, vehicle->driver->pad);
        }
    }
    return beam;
}
