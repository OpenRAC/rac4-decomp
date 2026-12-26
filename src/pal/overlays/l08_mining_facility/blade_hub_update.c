/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_08.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"
typedef int PalEffectQuad __attribute__((mode(TI)));


extern s32 explosion_spawn(PalEffectQuad, f32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, PalEffectQuad);

enum { PART_COUNT = 6 };

typedef struct {
    s32 first;
    s32 second;
    u8 pad08[4];
    u32 activeMask;
    s32 part[PART_COUNT];
    u8 pad28[0x330 - 0x28];
    s32 wait;
    f32 pull;
    f32 speed;
    f32 initialZ;
    s32 sound;
    s32 timer;
} MiningState;

typedef struct {
    vu0_q q;
} Place;

typedef struct {
    u8 pad00[0x24];
    f32 f24;
} Shape;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0x24 - 0x21];
    Shape *class_data;
    u8 pad28[0x31 - 0x28];
    u8 f31;
    u8 pad32[2];
    u16 mode_flags;
    u8 pad36[0x70 - 0x36];
    f32 scale;
    u8 pad74[0xAC - 0x74];
    MiningState *data;
    u8 padB0[0xBE - 0xB0];
    u8 entered;
    u8 padBF[0x100 - 0xBF];
} Moby;

typedef struct {
    u8 pad00[0x20];
    f32 shake_amplitude;
    u8 pad24[4];
    s32 shake_frames;
    s32 shake_elapsed;
    u8 pad30[0x10];
    f32 f40;
    u8 pad44[4];
    s32 f48;
    u8 pad4C[0x470 - 0x4C];
} Camera;

extern s32 game_state;
extern s32 zero_vector_l08[2];
extern Moby *D_L08_00222714;
extern Camera D_00230380[];

extern s32 timer_tick_pal(s32 *);
extern void moby_delete_pal(Moby *);
extern f32 rand_range_pal(f32, f32);
extern f32 rand_angle_pal(void);
extern void func_00474368(Moby *, s32, s32);
extern void moby_spawn_particles_pal(Moby *, s32, PalEffectQuad, s32, s32, f32, f32, f32, f32, f32, u8, s32, s32, f32, f32, s32);
extern void sound_stop_moby_voices(Moby *, s32);
extern void sound_play_moby_pal(s32, s32, Moby *);
extern s32 func_L00_005A1078(void);
extern void moby_1c9e_spawn(Moby *, vu0_q *, s32, f32, f32, f32, f32, f32, u8, u8, s16, s16, s32);
extern s32 camera_scene_is_running(s32);
extern s32 camera_scene_is_showing(s32);
extern s32 camera_scene_chain_is_done(s32);
extern s32 sound_voice_is_active(s32, Moby *);
extern s32 blade_hub_setup(Moby *);
extern void blade_hub_blades_update(Moby *);
extern void blade_hub_throw_debris_l08(Moby *, vu0_q *, vu0_q *, s32);
extern void moby_reset_six_children(Moby *);
extern void blade_hub_set_blades_full_speed(Moby *);
extern void blade_hub_set_blades_slowing(Moby *);

/* The settings of the blast of a part. */
#define BLAST_ARGS                                                          \
    3.0f, 0, 0x19, 0x14, 0x14, 0x14, 0x2D, 2, 0.0f, 0.0f, 0.0f,             \
    0, 1, 0, 0, 0, 0, 0, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF,             \
    0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0, 0, 0

/* Whether this is the first update since the last change of state. */
static __inline__ s32 is_first(Moby *moby) {
    u8 entered = moby->entered;

    if ((entered ^ 1) & 1) {
        moby->entered = entered | 1;
        return 1;
    }
    return 0;
}

/* A point on the ground, given by its two places there. */
static __inline__ vu0_q flat_point(f32 x, f32 y) {
    return pcpyld_asm(vu0_pair_const_q(0, 0), vu0_quad_floats(x, y));
}

/* The y lane of a vector moved to its x lane. */
static __inline__ vu0_q second_lane(vu0_q v) {
    vu0_q y;

    __asm__("prot3w %0, %1" : "=r"(y) : "r"(v));
    return y;
}

/* Sets a point to the place of an angle on a circle on the ground. */
static __inline__ void aim(vu0_q *out, vu0_q lanes, f32 radius) {
    f32 pair[2];

    pair[0] = vec_x(lanes);
    pair[1] = vec_x(second_lane(lanes));
    *out = vu0_set_xyz(*out, flat_point(pair[1] * radius, pair[0] * radius));
}

static __inline__ void turn(vu0_q *out, vu0_q lanes) {
    f32 pair[2];

    pair[0] = vec_x(lanes);
    pair[1] = vec_x(second_lane(lanes));
    *out = vu0_set_xyz(*out, flat_point(pair[1], pair[0]));
}

static __inline__ void offset(vu0_q *p, vu0_q by) {
    *p = vu0_add_xyz(*p, by);
}

static __inline__ void lift(vu0_q *p, vu0_q by) {
    *p = vu0_add_z(*p, by);
}

static __inline__ f32 size_of(Moby *moby) {
    return moby->scale / moby->class_data->f24;
}

static __inline__ s32 is_below(vu0_q point, f32 height) {
    s32 r = vec_z(point) < height;

    return (u8)r;
}

/* Runs the state of the mining device: it waits for its two switches, sinks into the ground and bursts with its parts. */
void blade_hub_update(Moby *moby) {
    MiningState *data = moby->data;
    s32 vf15;
    s32 i;
    s32 j;

    if (blade_hub_setup(moby)) {
        return;
    }
    switch (moby->state) {
    case 1:
        if (is_first(moby)) {
            data->sound = 0;
        }
        if (sound_voice_is_active(data->sound, moby) == 0) {
            sound_play_moby_pal(data->sound, 4, moby);
        }
        if (camera_scene_is_running(data->first) && camera_scene_is_showing(data->first)) {
            func_00474368(moby, 2, -1);
        }
        break;
    case 2:
        if (is_first(moby)) {
            moby_reset_six_children(moby);
        }
        if (camera_scene_chain_is_done(data->first)) {
            func_00474368(moby, 9, -1);
        }
        break;
    case 3:
        if (is_first(moby)) {
            blade_hub_set_blades_full_speed(moby);
            data->sound = 0;
        }
        if (sound_voice_is_active(data->sound, moby) == 0) {
            sound_play_moby_pal(data->sound, 4, moby);
        }
        if (camera_scene_is_running(data->second) && camera_scene_is_showing(data->second)) {
            func_00474368(moby, 4, -1);
        }
        break;
    case 4:
        if (is_first(moby)) {
            data->wait = 75;
            blade_hub_set_blades_slowing(moby);
        }
        if (timer_tick_pal(&data->wait)) {
            func_00474368(moby, 8, -1);
        }
        break;
    case 5:
        if (is_first(moby)) {
            data->pull = 0.0012f;
            data->speed = 0.0f;
            explosion_spawn(moby->position, BLAST_ARGS, *(PalEffectQuad *)zero_vector_l08);
        }
        data->speed += data->pull;
        moby->position = vu0_sub_z(moby->position, vu0_float_x(data->speed));
        if (is_below(moby->position, data->initialZ - 5.0f)) {
            vu0_q spot = moby->position;
            s32 *parts = data->part;

            Place way;
            Place place;

            spot = vu0_add_z(spot, vu0_const_x(0x40A00000));
            moby_1c9e_spawn(moby, &spot, 0, 13.0f, 6.0f, 0.0f, 1.5f, 10.0f, 0x7F, 0, 300, 350, 0);
            explosion_spawn(spot, BLAST_ARGS, *(PalEffectQuad *)zero_vector_l08);
            for (i = 0; i < PART_COUNT; i++) {
                s32 *slot = &parts[i];
                f32 spread = 10.0f;

                for (j = 14; j >= 0; j--) {
                    Moby *part = &D_L08_00222714[*slot];
                    f32 angle = rand_angle_pal();
                    vu0_q first = vu0_call_c60(angle, vf15), second = vu0_call_c60(angle, vf15);

                    turn(&way.q, first);
                    aim(&place.q, second, size_of(part) * spread);
                    offset(&place.q, part->position);
                    lift(&place.q, vu0_float_x(rand_range_pal(-4.0f, 4.0f) * size_of(part)));
                    blade_hub_throw_debris_l08(part, &place.q, &way.q, 5);
                }
            }
            D_00230380[0].shake_frames = 0x53;
            D_00230380[0].shake_amplitude = 0.2f;
            D_00230380[0].f40 = 0.05f;
            D_00230380[0].f48 = 0x53;
            D_00230380[0].shake_elapsed = 0;
            func_00474368(moby, 6, -1);
        }
        break;
    case 6:
        if (is_first(moby)) {
            data->wait = 75;
        }
        if (timer_tick_pal(&data->wait)) {
            func_00474368(moby, 7, -1);
        }
        break;
    case 7:
        if (is_first(moby)) {
            data->wait = 50;
        }
        if (timer_tick_pal(&data->wait)) {
            func_00474368(moby, 8, -1);
        }
        break;
    case 8:
        if (is_first(moby)) {
            s32 n;

            for (n = 0; n < PART_COUNT; n++) {
                Moby *part = &D_L08_00222714[data->part[n]];

                explosion_spawn(part->position, BLAST_ARGS, *(PalEffectQuad *)zero_vector_l08);
                moby_spawn_particles_pal(part, 0x7FF, *(PalEffectQuad *)zero_vector_l08, 1, 35, -1.0f, 3.0f, 6.0f, 3.0f, 6.0f, 255, 180, 0, -1.0f, -1.0f, 0);
                sound_stop_moby_voices(moby, 1);
                if (game_state == 1 || func_L00_005A1078()) {
                    sound_play_moby_pal(4, 0x110, moby);
                } else {
                    sound_play_moby_pal(4, 0, moby);
                }
                moby_delete_pal(part);
            }
            moby->f31 = 0;
            moby->mode_flags |= 1;
        }
        if (camera_scene_chain_is_done(data->second)) {
            func_00474368(moby, 9, -1);
        }
        break;
    case 9:
        moby_delete_pal(moby);
        return;
    }
    blade_hub_blades_update(moby);
}
