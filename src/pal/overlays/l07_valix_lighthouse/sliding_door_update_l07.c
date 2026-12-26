/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct {
    vu0_q closed_position;
    vu0_q open_position;
    f32 open_fraction;
    s32 f24;
    u8 pad28[0xC];
    s32 sound_handle;
} SlidingDoorVars;
typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0x48];
    u8 state_type;
    u8 pad6A[0x42];
    SlidingDoorVars *vars;
    u8 padB0[0x10];
    vu0_q basis[3];
} Moby;
typedef struct {
    u8 pad0[0x10];
    u8 playing;
    u8 pad11[0xB];
    Moby *owner;
} SoundInstance;

extern SoundInstance *sound_from_handle(s16);
extern void func_00474368(Moby *, s32, s32);
extern void sound_keep_playing_on_moby(s32 *, Moby *, s32);
extern void sound_stop_handle(s32);
extern s32 moby_set_ahead_line(Moby *);
extern s32 area_trigger_is_occupied(Moby *);

/* Four lanes from two pairs. */
static __inline__ vu0_q four(vu0_q xy, vu0_q zw) {
    return vu0_join(xy, zw);
}

/* Stops the moby's own sound if it still plays. */
static __inline__ void stop_sound(Moby *moby, s32 *handle) {
    SoundInstance *sound = sound_from_handle(*handle);

    if (sound != 0 && moby == sound->owner && sound->playing != 0) {
        sound_stop_handle(*handle);
        *handle = -1;
    }
}

/* A sliding door: moves between its two places in three seconds, with a sound, and changes direction when somebody comes or goes. */
void sliding_door_update_l07(Moby *moby) {
    SlidingDoorVars *vars = moby->vars;
    vu0_q start;
    vu0_q way;
    f32 rate;

    if (vars == 0) {
        return;
    }
    if (moby->state == 0) {
        moby_set_ahead_line(moby);
        return;
    }
    way = four(vu0_xy_const(0x408CCCCD, 0), vu0_z_const(0));
    vars->open_position = vu0_add_xyz(vars->closed_position, vu0_turn_xyz(way, moby->basis));
    rate = 0.0066666673f;
    switch (moby->state) {
    case 1:
        vars->open_fraction -= rate;
        if (vars->open_fraction <= 0.0f) {
            vars->open_fraction = 0.0f;
            stop_sound(moby, &vars->sound_handle);
        } else {
            sound_keep_playing_on_moby(&vars->sound_handle, moby, 0);
        }
        start = vars->closed_position;
        moby->position = vu0_add_xyz(vu0_scale_xyz(vu0_sub_xyz(vars->open_position, start), vu0_load_x(vars->open_fraction)), start);
        if (moby->state_type != 1 && area_trigger_is_occupied(moby) != 0) {
            func_00474368(moby, 2, -1);
        }
        break;
    case 2:
        vars->open_fraction += rate;
        if (vars->open_fraction >= 1.0f) {
            vars->open_fraction = 1.0f;
            stop_sound(moby, &vars->sound_handle);
        } else {
            sound_keep_playing_on_moby(&vars->sound_handle, moby, 0);
        }
        start = vars->closed_position;
        moby->position = vu0_add_xyz(vu0_scale_xyz(vu0_sub_xyz(vars->open_position, start), vu0_load_x(vars->open_fraction)), start);
        if (moby->state_type == 1) {
            func_00474368(moby, 1, -1);
        } else if (vars->f24 == 0 && area_trigger_is_occupied(moby) == 0) {
            func_00474368(moby, 1, -1);
        }
        break;
    }
}
