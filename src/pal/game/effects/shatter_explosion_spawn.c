/* cflags: -mvu0-use-vf0-vf5 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct {
    u8 pad00[0x1A];
    u16 sprite_count;
    u8 pad1C[0x24];
    f32 f40[4];
    f32 trail_phases[4];
    f32 f60[4];
} ShatterBurstVars;

typedef struct {
    u8 pad00[0x10];
    vu0_q pos;
    u8 pad20[0x4A];
    s16 state_frames;
    u8 pad6C[0x40];
    ShatterBurstVars *pvars;
} Moby;

typedef struct {
    u8 pad00[0x38];
    f32 scale;
    s16 first_count_max, first_count_min;
    s16 first_life_max, first_life_min;
    s16 second_count_max, second_count_min;
    u8 pad48[2];
    s16 second_life;
    f32 second_size;
    f32 spawn_distance;
    f32 damage;
    u8 pad58[8];
    s32 first_color;
    s32 second_color;
    u8 pad68[4];
    s16 alt_blend_chance;
    u8 pad6E[2];
    s16 fuse_frames;
} ShatterExplosionDesc;

typedef struct {
    u8 pad00[2];
    u8 texture;
    u8 alpha_mode;
    u8 pad04[5];
    u8 f9;
} Particle;

extern u8 *particle_texture_lists[];
typedef struct {
    f32 low, high;
} Range;

extern Range shatter_explosion_pulse_rate_range;
extern Range D_0021E8E8;
extern Moby *moby_spawn_pal(s32, s32);
extern void shatter_burst_start(Moby *, ShatterExplosionDesc *, s32, s32);
extern s32 rand_int_pal(s32, s32);
extern f32 rand_range_pal(f32, f32);
extern void vector_from_angles_offset(vu0_q *, vu0_q, f32, f32, f32);
extern Particle *particle_spawn_size_color_blend(vu0_q *, vu0_q *, s32, s32, s32, s32, s32, f32, f32, f32);
extern s32 rand_below_pal(s32);
extern f32 rand_range_signed_pal(f32, f32);
extern Particle *particle_spawn_falling_puff_pal(vu0_q *, vu0_q *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern void shatter_explosion_apply_damage(Moby *, ShatterExplosionDesc *);
extern void func_00474368(Moby *, s32, s32);

/* Creates an explosion from its description: a moby, sprites that spin outwards in two random sets, damage if the
 * description has any, and a fuse if it has one. Returns the moby, or none. */
Moby *shatter_explosion_spawn(ShatterExplosionDesc *blast, s32 pieces, s32 kind) {
    Moby *moby;
    ShatterBurstVars *vars;
    vu0_q pos, dir;
    f32 speed;
    s32 i, j, k, count;
    Particle *part;

    if (pieces <= 0) {
        return 0;
    }
    moby = moby_spawn_pal(0x253C, pieces * 0x30 + 0x70);
    if (blast == 0 || moby == 0) {
        return 0;
    }
    vars = moby->pvars;
    shatter_burst_start(moby, blast, kind, pieces);
    count = rand_int_pal(blast->first_count_min, blast->first_count_max);
    speed = blast->scale * rand_range_pal(0.0f, 0.015f);
    for (i = 0; i < count; i++) {
        s32 life = (rand_int_pal(blast->first_life_min, blast->first_life_max) * 5 + 2) / 6;
        f32 size = blast->scale * rand_range_pal(0.9f, 1.5f);
        f32 distance = blast->scale * blast->spawn_distance;
        f32 yaw, end;
        vu0_q start = moby->pos;

        pos = start;
        end = size + size;
        yaw = rand_range_pal(-3.1415927f, 3.1415927f);
        vector_from_angles_offset(&pos, start, distance, yaw, rand_range_pal(-3.1415927f, 3.1415927f));
        dir = vu0_sub_xyz(pos, moby->pos);
        dir = vu0_resize_at(&dir, speed);
        part = particle_spawn_size_color_blend(&pos, &dir, life, rand_int_pal(-1, 1), blast->first_color, 0, 0,
                             size * 210000.0f, end * 210000.0f, 0.0f);
        if (part != 0) {
            part->f9 = 0xF2;
            part->texture = particle_texture_lists[0x61][3];
            if (blast->alt_blend_chance > 0 && rand_below_pal(blast->alt_blend_chance) == 0) {
                part->alpha_mode = 0x44;
            }
            vars->sprite_count++;
        }
    }
    count = rand_int_pal(blast->second_count_min, blast->second_count_max);
    for (j = 0; j < count; j++) {
        f32 distance, yaw;
        s32 fade, life;
        vu0_q start = moby->pos;

        pos = start;
        distance = blast->scale * blast->spawn_distance;
        yaw = rand_range_pal(-3.1415927f, 3.1415927f);
        vector_from_angles_offset(&pos, start, distance, yaw, rand_range_pal(-3.1415927f, 3.1415927f));
        dir = vu0_sub_xyz(pos, moby->pos);
        dir = vu0_resize_at(&dir, blast->scale * rand_range_pal(0.15f, 0.3f));
        fade = rand_range_signed_pal(2.0f, 5.0f);
        life = (rand_int_pal(blast->second_life, blast->second_life) * 5 + 2) / 6;
        part = particle_spawn_falling_puff_pal(&pos, &dir, life, blast->second_color, fade, 0x7F, 0x7F,
                             blast->scale * (rand_range_pal(blast->second_size * 0.5f, blast->second_size) * 210000.0f), 0.0f, 0.0f, 1);
        if (part != 0) {
            part->f9 = 0xF2;
            vars->sprite_count++;
        }
    }
    for (k = 0; k < 4; k++) {
        vars->trail_phases[k] = (f32)k * 0.25f;
        vars->f60[k] = rand_range_pal(shatter_explosion_pulse_rate_range.low, shatter_explosion_pulse_rate_range.high) * 0.020000001f;
        vars->f40[k] = rand_range_pal(D_0021E8E8.low, D_0021E8E8.high);
    }
    if (blast->damage > 0.0f) {
        shatter_explosion_apply_damage(moby, blast);
    }
    if (blast->fuse_frames <= 0) {
        func_00474368(moby, 2, -1);
    } else {
        func_00474368(moby, 1, -1);
        moby->state_frames = blast->fuse_frames;
    }
    return moby;
}
