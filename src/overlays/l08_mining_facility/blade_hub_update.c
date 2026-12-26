/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_08.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad00[0x24];
    f32 scale;
} MobyClass;

typedef struct {
    s32 first_camera_scene;
    s32 second_camera_scene;
    u8 pad8[8];
    s32 blades[6];
    u8 pad28[0x308];
    s32 timer;
    f32 sink_acceleration;
    f32 sink_speed;
    f32 start_z;
    s32 sound_index;
} Vars;

typedef struct Moby {
    u8 pad00[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[3];
    MobyClass *class_data;
    u8 pad28[9];
    u8 f31;
    u8 pad32[2];
    u16 mode_flags;
    u8 pad36[0x3A];
    f32 scale;
    u8 pad74[0x38];
    Vars *vars;
    u8 padB0[0xE];
    u8 seen;
    u8 padBF[0x41];
} Moby;

typedef struct {
    vu0_q position;
    u8 pad10[0x10];
    f32 shake_amplitude;
    u8 pad24[4];
    s32 shake_frames;
    s32 shake_elapsed;
    u8 pad30[0x10];
    f32 f40;
    u8 pad44[4];
    s32 f48;
} Camera;

extern s32 game_state;
extern s32 zero_vector[2];
extern Moby *moby_list;
extern Camera D_0022CCC0;

extern s32 explosion_spawn(vu0_q, f32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, vu0_q);
extern s32 timer_tick(s32 *);
extern void moby_delete(void *);
extern f32 rand_range(f32, f32);
extern f32 rand_angle(void);
extern void moby_set_state(Moby *, s32, s32);
extern void moby_spawn_particles(Moby *, s32, vu0_q, s32, s32, f32, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32);
extern void sound_stop_moby_voices(Moby *, s32);
extern s32 sound_play_moby(s32, s32, Moby *);
extern s32 func_L00_005A00F8(void);
extern Moby *moby_1c9e_spawn(Moby *, vu0_q *, f32, f32, s32, f32, f32, f32, u8, u8, s16, s16, vu0_q *);
extern s32 camera_scene_is_running(s32);
extern s32 camera_scene_is_showing(s32);
extern s32 camera_scene_chain_is_done(s32);
extern s32 sound_voice_is_active(s32, Moby *);
extern s32 blade_hub_setup(Moby *);
extern void blade_hub_blades_update(Moby *);
extern void blade_hub_throw_debris_l08(Moby *, vu0_q *, vu0_q *, s32);
extern void moby_reset_six_children(Moby *);
extern s32 blade_hub_set_blades_full_speed(Moby *);
extern s32 blade_hub_set_blades_slowing(Moby *);

/* Whether a state runs for the first time. */
static __inline__ s32 once(Moby *moby) {
    if ((moby->seen ^ 1) & 1) {
        moby->seen |= 1;
        return 1;
    }
    return 0;
}

/* Returns a flat vector of the given length, its x and y taken from the sine and cosine words in
   lanes. */
static __inline__ vu0_q level(vu0_q lanes, f32 length) {
    f32 pair[2];

    pair[0] = vec_x(lanes);
    pair[1] = vec_x(__builtin_prot3w(lanes));
    return vu0_join(vu0_quad_floats(pair[1] * length, pair[0] * length), vu0_pair_const_q(0, 0));
}

/* Writes the flat direction of lanes, scaled by length, to the x, y and z of v. */
static __inline__ void set_level(vu0_q *v, vu0_q lanes, f32 length) {
    *v = vu0_set_xyz(*v, level(lanes, length));
}

/* Adds the x, y and z of by to v. */
static __inline__ void move_by(vu0_q *v, const vu0_q *by) {
    *v = vu0_add_xyz(*v, *by);
}

/* Adds z to the z of v. */
static __inline__ void raise(vu0_q *v, f32 z) {
    *v = vu0_add_z(*v, vu0_float_x(z));
}

/* Spawns an explosion of the given size at place. */
static __inline__ void explode(vu0_q place, f32 size, f32 speed) {
    explosion_spawn(place, size, 0, 25, 20, 20, 20, 45, 2, speed, speed, speed, 0, 1, 0, 0, 0, 0, 0, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0, 0, 0, *(vu0_q *)zero_vector);
}

/* Returns whether z is less than limit. */
static __inline__ s32 below(f32 z, f32 limit) {
    return z < limit;
}

/* Runs a hub with six blades through its states: it waits for its switches, sinks into the ground and throws debris off
 * every blade, or blows up its blades and hides. direction and point are read before they are set, as on the disc: only
 * their w is left. */
void blade_hub_update(Moby *moby) {
    Vars *vars = moby->vars;

    if (blade_hub_setup(moby)) {
        return;
    }
    switch (moby->state) {
    case 1:
        if (once(moby)) {
            vars->sound_index = 0;
        }
        if (sound_voice_is_active(vars->sound_index, moby) == 0) {
            sound_play_moby(vars->sound_index, 4, moby);
        }
        if (camera_scene_is_running(vars->first_camera_scene) && camera_scene_is_showing(vars->first_camera_scene)) {
            moby_set_state(moby, 2, -1);
        }
        break;
    case 2:
        if (once(moby)) {
            moby_reset_six_children(moby);
        }
        if (camera_scene_chain_is_done(vars->first_camera_scene)) {
            moby_set_state(moby, 9, -1);
        }
        break;
    case 3:
        if (once(moby)) {
            blade_hub_set_blades_full_speed(moby);
            vars->sound_index = 0;
        }
        if (sound_voice_is_active(vars->sound_index, moby) == 0) {
            sound_play_moby(vars->sound_index, 4, moby);
        }
        if (camera_scene_is_running(vars->second_camera_scene) && camera_scene_is_showing(vars->second_camera_scene)) {
            moby_set_state(moby, 4, -1);
        }
        break;
    case 4:
        if (once(moby)) {
            vars->timer = 90;
            blade_hub_set_blades_slowing(moby);
        }
        if (timer_tick(&vars->timer)) {
            moby_set_state(moby, 8, -1);
        }
        break;
    case 5:
        if (once(moby)) {
            vars->sink_speed = 0.0f;
            vars->sink_acceleration = 0.00083333335f;
            explode(moby->position, 3.0f, vars->sink_speed);
        }
        vars->sink_speed += vars->sink_acceleration;
        moby->position = vu0_sub_z(moby->position, vu0_float_x(vars->sink_speed));
        if ((u8)below(vec_z(moby->position), vars->start_z - 5.0f)) {
            vu0_q place;
            f32 length;
            s32 *slots;
            s32 i, j;

            place = moby->position;
            place = vu0_add_z(place, vu0_const_x(0x40A00000));
            moby_1c9e_spawn(moby, &place, 13.0f, 6.0f, 0, 0.0f, 1.5f, 10.0f, 0x7F, 0, 300, 350, 0);
            explosion_spawn(place, 3.0f, 0, 25, 20, 20, 20, 45, 2, 0.0f, 0.0f, 0.0f, 0, 1, 0, 0, 0, 0, 0, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0, 0, 0, *(vu0_q *)zero_vector);
            slots = vars->blades;
            for (i = 0; i < 6; i++) {
                s32 *slot = &slots[i];

                length = 10.0f;
                for (j = 0; j < 15; j++) {
                    Moby *part = &moby_list[*slot];
                    f32 angle = rand_angle();
                    vu0_q direction;
                    vu0_q point;
                    s32 vf15;

                    /* On one line: GCC takes the angle's word once for two equal asm statements only if their line is the same. */
                    set_level(&direction, vu0_call_c60(angle, vf15), 1.0f); set_level(&point, vu0_call_c60(angle, vf15), part->scale / part->class_data->scale * length);
                    move_by(&point, &part->position);
                    raise(&point, rand_range(-4.0f, 4.0f) * (part->scale / part->class_data->scale));
                    blade_hub_throw_debris_l08(part, &point, &direction, 5);
                }
            }
            D_0022CCC0.shake_amplitude = 0.2f;
            D_0022CCC0.f40 = 0.05f;
            D_0022CCC0.shake_frames = 100;
            D_0022CCC0.f48 = 100;
            D_0022CCC0.shake_elapsed = 0;
            moby_set_state(moby, 6, -1);
        }
        break;
    case 6:
        if (once(moby)) {
            vars->timer = 90;
        }
        if (timer_tick(&vars->timer)) {
            moby_set_state(moby, 7, -1);
        }
        break;
    case 7:
        if (once(moby)) {
            vars->timer = 60;
        }
        if (timer_tick(&vars->timer)) {
            moby_set_state(moby, 8, -1);
        }
        break;
    case 8:
        if (once(moby)) {
            s32 i;

            for (i = 0; i < 6; i++) {
                Moby *part = &moby_list[vars->blades[i]];

                explosion_spawn(part->position, 3.0f, 0, 25, 20, 20, 20, 45, 2, 0.0f, 0.0f, 0.0f, 0, 1, 0, 0, 0, 0, 0, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0, 0, 0, *(vu0_q *)zero_vector);
                moby_spawn_particles(part, 0x7FF, *(vu0_q *)zero_vector, 1, 0x23, -1.0f, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0);
                sound_stop_moby_voices(moby, 1);
                if (game_state == 1 || func_L00_005A00F8()) {
                    sound_play_moby(4, 0x110, moby);
                } else {
                    sound_play_moby(4, 0, moby);
                }
                moby_delete(part);
            }
            moby->f31 = 0;
            moby->mode_flags |= 1;
        }
        if (camera_scene_chain_is_done(vars->second_camera_scene)) {
            moby_set_state(moby, 9, -1);
        }
        break;
    case 9:
        moby_delete(moby);
        return;
    }
    blade_hub_blades_update(moby);
}
