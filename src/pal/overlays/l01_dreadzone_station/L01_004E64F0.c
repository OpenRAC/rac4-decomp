/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x67 - 0x20];
    u8 f67;
    u8 pad68[2];
    u16 age;
    u8 pad6C[0xAC - 0x6C];
    struct Vars *vars;
} Moby;

typedef struct Vars {
    s32 sound;
    s32 damage;
} Vars;

typedef struct {
    u8 pad0[2];
    u8 texture;
    u8 style;
    u8 pad4[5];
    u8 layer;
    u16 count;
    u8 padC[0x20 - 0xC];
    u8 pad20[4];
    s32 kind;
    u8 pad28[2];
    u8 alpha;
    u8 fade;
    u8 pad2C[4];
    vu0_q spin;
} Particle;

typedef struct {
    u8 pad0[0x10];
    u8 f10;
    u8 pad11[0x1C - 0x11];
    Moby *owner;
} SoundVoice;

extern s32 sound_is_playing_on_moby_pal(Moby *, s16);
extern s32 sound_play_class_on_moby_pal(s32, s32, Moby *, s32);
extern f32 collision_ground_height(vu0_q, s32, s32, f32, f32);
extern f32 func_00476080(f32 *, f32, f32);
extern void moby_damage_sphere(Moby *, vu0_q, s32, s32, f32, f32, f32, s32, s32);
extern f32 math_atan2_pal(f32, f32);
extern f32 rand_range_signed_pal(f32, f32);
extern f32 rand_range_pal(f32, f32);
extern f32 angle_add_pal(f32, f32);
extern vu0_q vector_from_angles_pal(void *, f32, f32, f32);
extern Particle *particle_spawn_drifting_smoke(vu0_q *, f32, f32, f32, f32, s32, vu0_q *, s32, s32);
extern s32 rand_int_pal(s32, s32);
extern SoundVoice *sound_from_handle(s16);
extern void sound_stop_handle(s32);
extern void moby_delete_pal(Moby *);
extern vu0_q camera_position;
extern s32 D_00223AD0;
extern u8 *particle_texture_table[];

/* Burns a moby: keeps its sound, settles it on the ground, hurts what it touches and puffs smoke until it dies.
   The first lane of point is written before the vector is set, as on the disc: its w is what the stack held. */
void func_L01_004E64F0(Moby *moby) {
    Vars *vars;
    f32 height;
    vu0_q point, velocity;
    vu0_q here, camera;
    Particle *particle;
    f32 heading, speed, tilt, yaw;
    f32 radius;
    f32 rnd;
    f32 first;
    s32 sign, i;

    moby->age++;
    vars = moby->vars;
    if (moby->f67 && !sound_is_playing_on_moby_pal(moby, vars->sound))
        vars->sound = sound_play_class_on_moby_pal(39, 4, moby, 0x20BE);
    sign = 1;
    radius = 0.75f;
    {
        f32 ground = collision_ground_height(moby->position, 0, 0, 0.5f, 32.0f);
        height = vu0_lane_z(moby->position);
        func_00476080(&height, ground, 5.0f * (1.2f / 60.0f));
    }
    moby->position = vu0_set_z(moby->position, vu0_load_x(height));
    moby_damage_sphere(moby, moby->position, 1, 0, radius, (f32)vars->damage, 1.0f, 1, 0);
    here = moby->position;
    camera = camera_position;
    heading = math_atan2_pal(vec_x(camera) - vec_x(here), vec_y(camera) - vec_y(here));
    for (i = 0; i < 1; i++) {
        sign = -sign;
        first = vec_x(here) + rand_range_signed_pal(0.0f, 0.2625f);
        point = vu0_set_x(point, vu0_float_x(first));
        rnd = vec_y(here) + rand_range_signed_pal(0.0f, 0.2625f);
        point = vu0_set_y(point, vu0_float_x(rnd));
        rnd = vec_z(here) + rand_range_signed_pal(0.0f, 0.2625f);
        point = vu0_set_z(point, vu0_float_x(rnd));
        speed = rand_range_pal(radius * 1.5f * (1.2f / 60.0f), radius * 15.0f * (1.2f / 60.0f));
        tilt = rand_range_signed_pal(0.0f, 1.3962634f);
        yaw = angle_add_pal(heading, rand_range_signed_pal(0.0f, 1.5707964f));
        velocity = vector_from_angles_pal(&D_00223AD0, speed, yaw, tilt);
        particle = particle_spawn_drifting_smoke(&point, 0.0f, 1.0f, 1.01f, radius * 2.5f * 210000.0f, sign, &velocity,
                                 0x70804020, 0);
        if (particle) {
            u8 *data;
            f32 size;

            data = (u8 *)particle + 0x20;
            particle->style = 0x48;
            particle->count = 8;
            particle->layer = 100;
            size = (rand_int_pal(1, 10) * 5 + 2) / 6;
            particle->spin = vu0_set_w(particle->spin, vu0_w_float(size));
            *(s32 *)(data + 4) = 3;
            data[0xA] = 0x7F;
            data[0xB] = ((u8 *)particle)[0xA];
            particle->texture = particle_texture_table[92][0];
        }
    }
    if (moby->age >= 0x12D) {
        SoundVoice *sound = sound_from_handle(vars->sound);
        if (sound && moby == sound->owner && sound->f10) {
            sound_stop_handle(vars->sound);
            vars->sound = -1;
        }
        moby_delete_pal(moby);
    }
}
