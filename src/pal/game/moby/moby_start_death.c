/* cflags: -mvu0-use-vf0-vf5 -ffast-math */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"

typedef struct {
    f32 f0;
    f32 f4;
    f32 f8;
    f32 bounding_radius;
    u8 pad10[0x34 - 0x10];
    u16 mode_flags;
    u8 pad36[0x98 - 0x36];
    s32 collision;
} Moby;

typedef struct {
    u8 pad0[0x44];
    u16 f44;
    s16 f46;
    s32 death_kind;
    s16 death_sound;
    s16 second_death_sound;
    u8 pad50[0x5C - 0x50];
    u16 f5C;
    u8 pad5E[2];
    u16 f60;
    u8 pad62[0x6A - 0x62];
    u16 f6A;
} Reaction;

typedef struct {
    s32 f0;
    s32 state;
    u8 pad8[0x5C - 8];
    Moby *held_moby;
    u8 pad60[0x120 - 0x60];
    vu0_q velocity;
} Motion;

extern s32 D_L00_00222390[2];
extern s32 explosion_spawn(vu0_q, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                         s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, vu0_q);
extern void dying_moby_list_add(Moby *, s32, void (*)(Moby *), f32);
extern void moby_destroy_reward(Moby *);
extern Motion *moby_get_motion_vars_pal(Moby *);
extern Reaction *moby_get_reaction_vars(Moby *);
extern void *moby_get_damage_vars_pal(Moby *);
extern void moby_break_into_pieces(Moby *, s32, vu0_q, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32, s32, s32);
extern void moby_set_death_state(Moby *);
extern void moby_update_status_effects(Moby *);
extern s32 sound_play_moby_pal(s32, s32, Moby *);
extern vu0_q vector_limit_length(vu0_q, f32);

/* The larger of two numbers. */
static __inline__ f32 larger(f32 a, f32 b) {
    return a < b ? b : a;
}

/* Finds the middle of an object, or of two that belong together, and returns the larger radius. */
static __inline__ f32 bounds_of(Moby *moby, Moby *other, vu0_q *center) {
    f32 radius;

    *center = vu0_set_x(*center, vu0_float_x(moby->f0 * 0.0009765625f));
    *center = vu0_set_y(*center, vu0_float_x(moby->f4 * 0.0009765625f));
    *center = vu0_set_z(*center, vu0_float_x(moby->f8 * 0.0009765625f));
    radius = moby->bounding_radius * 0.0009765625f;
    if (other != 0) {
        *center = vu0_add_x(*center, vu0_float_x(other->f0 * 0.0009765625f));
        *center = vu0_add_y(*center, vu0_float_x(other->f4 * 0.0009765625f));
        *center = vu0_add_z(*center, vu0_float_x(other->f8 * 0.0009765625f));
        radius = larger(radius, other->bounding_radius * 0.0009765625f);
        *center = vu0_scale_xyz(*center, vu0_const_x(0x3F000000));
    }
    return radius;
}

/* Starts the end of an object that was hit: what its kind of reaction says, a mark on it and on the object that belongs
 * to it, a fade, a burst with debris or an electric one, and its two sounds. center is read before it is set, as on the
 * disc: only its w is left. */
void moby_start_death(Moby *moby, s32 kind, s32 burst) {
    Reaction *reaction = moby_get_reaction_vars(moby);
    Motion *motion;
    s32 pick;

    if (reaction == 0) {
        return;
    }
    motion = moby_get_motion_vars_pal(moby);
    if (motion == 0) {
        return;
    }
    if (moby_get_damage_vars_pal(moby) == 0) {
        return;
    }
    motion->state |= 0x100;
    pick = reaction->death_kind;
    if (kind >= 0) {
        pick = kind;
    } else if (reaction->f60 != 0 && pick != 6) {
        pick = 3;
    } else if ((reaction->f5C & 0x100) && pick != 6) {
        pick = 1;
    }
    moby->collision = 0;
    if (motion->held_moby != 0) {
        motion->held_moby->collision = 0;
    }
    moby_update_status_effects(moby);
    switch (pick) {
    case 1: {
        s32 fade;

        moby_destroy_reward(moby);
        fade = reaction->f6A != 0 ? 7 : 0;
        if (reaction->f5C & 0x100) {
            fade = 4;
        }
        dying_moby_list_add(moby, fade, moby_set_death_state, 1.0f);
        if (motion->held_moby != 0) {
            dying_moby_list_add(motion->held_moby, fade, moby_set_death_state, 1.0f);
        }
        break;
    }
    case 4:
        moby_destroy_reward(moby);
        dying_moby_list_add(moby, 7, moby_set_death_state, 1.0f);
        if (motion->held_moby != 0) {
            dying_moby_list_add(motion->held_moby, 7, moby_set_death_state, 1.0f);
        }
        break;
    case 2: {
        vu0_q center;
        f32 radius;

        moby_destroy_reward(moby);
        radius = bounds_of(moby, motion->held_moby, &center) * 0.3f;
        if (burst) {
            vu0_q push;

            if (radius < 0.5f) {
                explosion_spawn(center, 0, 10, 5, 10, 15, 0, 0, radius, 0.0f, 0.0f, 2.0f, 0, 1, 0, 0, 0, 0, 0x80800, 0,
                              0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0, 0, 0, *(vu0_q *)D_L00_00222390);
            } else if (radius >= 0.5f && radius <= 0.75f) {
                explosion_spawn(center, 0, 15, 10, 15, 20, 5, 2, radius, 0.0f, 0.0f, 2.0f, 0, 1, 0, 0, 0, 0, 0x80800, 0,
                              0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0, 0, 0, *(vu0_q *)D_L00_00222390);
            } else {
                explosion_spawn(center, 0, 25, 20, 20, 20, 20, 3, radius, 0.0f, 0.0f, 2.0f, 0, 1, 0, 0, 0, 0, 0x80800, 0,
                              0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0, 0, 0, *(vu0_q *)D_L00_00222390);
            }
            push = vector_limit_length(motion->velocity, 0.080000006f);
            moby_break_into_pieces(moby, reaction->f44, push, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3, 0, 0);
            if (motion->held_moby != 0) {
                moby_break_into_pieces(motion->held_moby, reaction->f46, push, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3, 0, 0);
            }
        }
        moby->mode_flags |= 0x41;
        if (motion->held_moby != 0) {
            motion->held_moby->mode_flags |= 0x41;
        }
        moby_set_death_state(moby);
        break;
    }
    case 3: {
        vu0_q center;
        f32 radius;

        moby_destroy_reward(moby);
        radius = bounds_of(moby, motion->held_moby, &center);
        explosion_spawn(center, 0, 10, 20, 0, 20, 0, 0, radius * 0.3f, 0.0f, 0.0f, 0.0f, 0, 0, 0, 0, 0, 0, 0, 0,
                      0x60806040, 0x60800000, 0x80806040, 0x80804020, 0x80806040, 0, -1, 0, 0, 0, 0, 0, *(vu0_q *)D_L00_00222390);
        if (reaction->death_sound >= 0) {
            sound_play_moby_pal(reaction->death_sound, 0, moby);
        }
        moby->mode_flags |= 0x41;
        if (motion->held_moby != 0) {
            motion->held_moby->mode_flags |= 0x41;
        }
        moby_set_death_state(moby);
        break;
    }
    case 0:
    case 5:
    case 6:
        moby_destroy_reward(moby);
        moby_set_death_state(moby);
        break;
    }
    if (reaction->death_sound >= 0) {
        sound_play_moby_pal(reaction->death_sound, 0, moby);
    }
    if (reaction->second_death_sound >= 0) {
        sound_play_moby_pal(reaction->second_death_sound, 0, moby);
    }
}
