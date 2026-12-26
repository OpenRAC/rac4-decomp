/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/pal/game.h"
#include "names/pal/level_02.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad0000[0x2663];
    u8 weapons_disabled;
    u8 pad2664[0x266D - 0x2664];
    u8 is_local;
    u8 pad266E[0x2EF0 - 0x266E];
    void *moby;
    u8 pad2EF4[0x2F04 - 0x2EF4];
    f32 last_position[3];
} Player;

typedef struct {
    u8 pad000[0x1F0];
    vu0_q position;
    vu0_q rotation;
    u8 pad210[0x250 - 0x210];
    vu0_q velocity;
    u8 pad260[0x2B8 - 0x260];
    Player *hero;
    Player *passenger;
    u8 pad2C0[0x2D8 - 0x2C0];
    s32 flags;
    u8 pad2DC[0x2F0 - 0x2DC];
    s32 f2F0;
} Vehicle;

typedef struct {
    u8 pad000[0x170];
    Vehicle *vehicle;
    u8 pad174[0x1CC - 0x174];
    u8 jump_timer;
    u8 pad1CD[0x1F4 - 0x1CD];
    f32 stick_input;
    f32 mount_progress;
    f32 f1FC;
    u8 pad200[2];
    u8 hit_hazard;
} HoverbikeVars;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0x67 - 0x21];
    u8 f67;
    u8 pad68[0xAC - 0x68];
    HoverbikeVars *pvars;
    u8 padB0[0xF0 - 0xB0];
    vu0_q fF0;
} Moby;

typedef struct {
    u8 pad00[0xB0];
    f32 fraction;
    u8 padB4[0xB9 - 0xB4];
    u8 floor;
    u8 padBA[0xC0 - 0xBA];
} Probe;

extern Probe hoverbike_ground_probes_l02[3];

extern s32 timer_tick_byte(void *);
extern f32 moby_compute_anim_time(void *);
extern void func_00474368(void *, s32, s32);
extern s32 sound_play_moby_pal(s32, s32, void *);
extern s32 hoverbike_has_driver(Moby *, HoverbikeVars *);
extern s32 hoverbike_start_target_camera(Moby *, HoverbikeVars *);
extern void hoverbike_start_ride(Moby *, HoverbikeVars *);
extern void hoverbike_end_ride(Moby *, HoverbikeVars *);
extern s32 hoverbike_read_input(Moby *, HoverbikeVars *);
extern s32 hoverbike_clear_input(Moby *, HoverbikeVars *);
extern void hoverbike_drive_tick(Moby *, HoverbikeVars *, s32);

/* The length of a vector. */
static __inline__ f32 length_of(vu0_q v) {
    vu0_q saved[2];
    vu0_q squares = vu0_mul(v, v);

    return vu0_read_x(vu0_sqrt(vu0_sum_xyz(squares, vu0_ones()), saved));
}

static __inline__ f32 smaller(f32 a, f32 b) {
    return a < b ? a : b;
}

static __inline__ f32 larger(f32 a, f32 b) {
    return a > b ? a : b;
}

/* The smallest reading of the probes that are on, at most 1. */
static __inline__ f32 nearest(void) {
    f32 best = 1.0f;
    Probe *probe = hoverbike_ground_probes_l02;

    do {
        if (probe->floor != 0 && probe->fraction < best) {
            best = probe->fraction;
        }
        probe++;
    } while ((s32)probe < (s32)&hoverbike_ground_probes_l02[3]);
    return best;
}

/* Hands the place of an object to a player. */
static __inline__ void give_place(Player **player, const Moby *moby) {
    (*player)->last_position[0] = vu0_lane_x(moby->position);
    (*player)->last_position[1] = vu0_lane_y(moby->position);
    (*player)->last_position[2] = vu0_lane_z(moby->position);
}

/* Runs the hoverbike by its state (idle, rider getting on, driven, riderless until it comes to
   rest), eases f1FC by the right-stick value, and gives its place to the two heroes in it. */
void hoverbike_update_state(Moby *moby) {
    HoverbikeVars *vars = moby->pvars;
    Vehicle *vehicle = vars->vehicle;
    f32 nearest_fraction, stick;

    if (moby->f67 == 0xB && vars->hit_hazard != 0) {
        return;
    }
    switch (moby->state) {
    case 2:
        if (hoverbike_has_driver(moby, vars)) {
            hoverbike_start_ride(moby, vars);
        }
        break;
    case 3:
        if (hoverbike_start_target_camera(moby, vars)) {
            hoverbike_end_ride(moby, vars);
        } else if (moby_compute_anim_time(vehicle->hero->moby) > 7.0f) {
            vars->mount_progress += 0.027027028f;
            if (vars->mount_progress >= 1.0f) {
                vars->mount_progress = 1.0f;
                sound_play_moby_pal(2, 0, moby);
                func_00474368(moby, 4, -1);
                if (vehicle->hero != 0) {
                    vehicle->hero->weapons_disabled = 0;
                }
            }
        }
        hoverbike_clear_input(moby, vars);
        hoverbike_drive_tick(moby, vars, 0);
        break;
    case 4: {
        s32 buttons;

        if (hoverbike_start_target_camera(moby, vars)) {
            hoverbike_end_ride(moby, vars);
            hoverbike_clear_input(moby, vars);
            buttons = 0;
        } else {
            buttons = hoverbike_read_input(moby, vars);
        }
        hoverbike_drive_tick(moby, vars, buttons);
        break;
    }
    case 5:
        timer_tick_byte(&vars->jump_timer);
        if (hoverbike_has_driver(moby, vars)) {
            hoverbike_start_ride(moby, vars);
        }
        hoverbike_clear_input(moby, vars);
        hoverbike_drive_tick(moby, vars, 0);
        nearest_fraction = nearest();
        if (vars->jump_timer == 0 && nearest_fraction < 0.3f && length_of(vehicle->velocity) < 0.020000001f) {
            vehicle->f2F0 = 0;
            qzero_r(&vehicle->velocity);
            func_00474368(moby, 2, -1);
        }
        break;
    }
    stick = vars->stick_input;
    if (stick < 0.0f) {
        vars->f1FC = smaller(-stick, vars->f1FC + 0.120000005f);
    } else {
        vars->f1FC = larger(0.18f, vars->f1FC - 0.18f);
    }
    if (vehicle->flags & 4) {
        if (vehicle->hero != 0 && vehicle->hero->is_local != 0) {
            give_place(&vehicle->hero, moby);
        }
        if (vehicle->passenger != 0 && vehicle->passenger->is_local != 0) {
            give_place(&vehicle->passenger, moby);
        }
        vehicle->position = moby->position;
        vehicle->rotation = moby->fF0;
    }
}
