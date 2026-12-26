/* cflags: -mvu0-use-vf0-vf5 -ffast-math @divpad */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    s32 f0;
    f32 f4;
    f32 horizontal_speed;
    f32 vertical_speed;
    f32 f10;
    f32 f14;
    f32 f18;
    f32 f1C;
} Speeds;

typedef struct {
    u8 pad0[6];
    u8 f6;
} Traits;

typedef struct {
    Speeds *speeds;
    Traits *traits;
} Info;

typedef struct {
    u8 pad0[0x10];
    u8 f10;
    u8 pad11[7];
    Info *info;
} Entry;

typedef struct {
    u8 pad0[0x48];
    Entry *sequences[1];
} Class;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 group_index;
    u8 pad22[2];
    Class *class_data;
    u8 pad28[0x34 - 0x28];
    u16 mode_flags;
    u8 pad36[0x54 - 0x36];
    u8 anim_id;
    u8 pad55[0x67 - 0x55];
    u8 f67;
    u8 pad68[0x98 - 0x68];
    s32 collision;
    u8 pad9C[0xBC - 0x9C];
    s16 class_id;
    u8 padBE[0x100 - 0xBE];
} Moby;

typedef struct {
    f32 health;
} Health;

typedef struct {
    s32 f0;
    s32 hit_frame;
    u8 pad8[8];
    u8 f10;
    u8 pad11[3];
    u8 f14;
    u8 pad15[0x34 - 0x15];
    f32 f34;
    f32 f38;
    u8 pad3C[0x50 - 0x3C];
    f32 f50;
    f32 f54;
    f32 f58;
    u16 f5C;
    u8 pad5E[0x6A - 0x5E];
    u16 f6A;
} Reaction;

typedef struct {
    s32 f0;
    s32 f4;
    u8 pad8[0x32 - 8];
    u8 f32_;
    u8 pad33[0x120 - 0x33];
    union {
        vu0_q q;
        f32 f[4];
    } velocity;
} Motion;

typedef struct {
    u8 pad0[0x24];
    s32 f24;
} Contact;

typedef struct {
    Moby *mobys[16];
    s32 count;
} Members;

typedef struct {
    u8 pad0[0xD0];
    Members member_list;
} Group;

typedef struct {
    Group *group;
} Link;

extern s32 game_frame_count;
extern Moby *moby_array;
extern s32 moby_group_last_index;
extern u16 *moby_group_lists[];
extern Link *func_0045D090(Moby *);
extern f32 rand_range(f32, f32);
extern Motion *moby_get_motion_vars(Moby *);
extern Reaction *moby_get_reaction_vars(Moby *);
extern Health *moby_get_damage_vars(Moby *);
extern void moby_set_tint(Moby *, s32, s32, s32);
extern Contact *moby_pvar_header_word0c(Moby *);
extern s32 moby_cancel_jump(Moby *);
extern void moby_resolve_hit(Moby *, f32 *, f32 *, vu0_q *, u8 *, void *);
extern void moby_start_death(Moby *, s32, s32);
extern void moby_update_status_effects(Moby *);
extern void moby_update_jump(Moby *, Motion *);
extern s32 moby_motion_update_anim(Moby *, Motion *, Moby *);
extern s32 func_00488828(Moby *);
extern vu0_q vector_limit_length(vu0_q, f32);
extern void *moby_get_parts_data(Moby *);
extern s32 moby_break_off_parts(Moby *, void *, Health *);
extern void moby_start_hit_flash(Moby *, s32);
extern s32 moby_raise_reaction_level(Moby *, s32);
extern s32 knockback_aim_at_nearby_targets(Moby *, vu0_q *, vu0_q, f32, f32, f32);

/* Ends the wait of an object that waits. */
static __inline__ void wake(Moby *moby) {
    Contact *contact = moby_pvar_header_word0c(moby);

    if (contact != 0 && contact->f24 < 0) {
        moby_start_hit_flash(moby, 240);
    }
}

/* The length of v over the ground. */
static __inline__ f32 length_xy(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_mul(v, v)), saved));
}

/* v scaled to length 1 over the ground. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r = v;

    vu0_unit_xy(&r);
    return r;
}

/* v scaled in x and y. */
static __inline__ vu0_q scale_xy(vu0_q v, vu0_q scale) {
    __asm__("vmulx.xy %0, %0, %1x" : "+j"(v) : "j"(scale));
    return v;
}

/* Handles a hit on an object: takes the damage, wakes everything that stands with it, and starts the reaction its strength
 * calls for, with the speeds of the reaction's sequence. Returns the strength of the reaction, 0 for none. */
s32 moby_handle_hit(Moby *moby) {
    u8 hit_strength;
    f32 damage;
    f32 friendly_damage;
    vu0_q hit_direction;
    Health *health = moby_get_damage_vars(moby);
    Reaction *reaction = moby_get_reaction_vars(moby);
    Motion *motion = moby_get_motion_vars(moby);
    Link *link;
    void *state;
    s32 color;
    s32 level;
    s32 i;

    moby_resolve_hit(moby, &damage, &friendly_damage, &hit_direction, &hit_strength, 0);
    if (reaction != 0) {
        if (reaction->f5C != 0) {
            moby_update_status_effects(moby);
        }
        if (reaction->f0 & 3) {
            return 0;
        }
    }
    if (friendly_damage > 0.0f) {
        moby_set_tint(moby, 1, 0x80800000, 0);
    }
    if (damage <= 0.0f && hit_strength == 0) {
        return 0;
    }
    if (health != 0) {
        health->health -= damage;
    }
    state = moby_get_parts_data(moby);
    if (state != 0 && health != 0) {
        if (moby->class_id == 0x20B5) {
            if (moby->f67 != 0) {
                moby_break_off_parts(moby, state, health);
            }
        } else {
            moby_break_off_parts(moby, state, health);
        }
    }
    color = 0;
    if (reaction != 0) {
        color = reaction->f6A != 0 ? 0x80308010 : 0;
    }
    moby_set_tint(moby, 1, color, 0);
    wake(moby);
    link = func_0045D090(moby);
    if (link != 0 && link->group != 0) {
        Members *members = &link->group->member_list;

        for (i = 0; i < members->count; i++) {
            wake(members->mobys[i]);
        }
    }
    if (moby->group_index != 0xFF) {
        u16 *member = moby_group_lists[moby->group_index];

        while (moby->group_index != 0xFF && moby->group_index <= moby_group_last_index && member != 0
               && ((s16)member[-1] >= 0 || member == moby_group_lists[moby->group_index])) {
            Moby *other = moby_array + (*member & 0x7FFF);

            if (other == 0) {
                break;
            }
            wake(other);
            member++;
        }
    }
    if (hit_strength == 0 && health->health > 0.0f) {
        return 0;
    }
    level = 0;
    if (health != 0 && reaction != 0) {
        if (health->health <= 0.0f) {
            level = 5;
        } else if (hit_strength >= 3) {
            level = 4;
        } else if (hit_strength == 2) {
            level = 3;
        } else if (hit_strength == 1) {
            level = 2;
        }
    }
    if (moby_raise_reaction_level(moby, level)) {
        f32 speed, rise, delay, duration, f34, f38, f58;
        Entry *entry;
        Speeds *speeds;
        Traits *traits;

        reaction->f10 = 0;
        moby_motion_update_anim(moby, motion, moby);
        traits = moby->class_data->sequences[moby->anim_id]->info->traits;
        if (motion->f32_ != 0 && (traits == 0 || traits->f6 == 0)) {
            moby_cancel_jump(moby);
            return 0;
        }
        entry = moby->class_data->sequences[moby->anim_id];
        speeds = entry->info->speeds;
        if (speeds != 0) {
            f34 = speeds->f10 * 0.00027777778f;
            f38 = speeds->f14 * 0.00027777778f;
            speed = speeds->horizontal_speed * 0.016666668f;
            rise = speeds->vertical_speed * 0.016666668f;
            f58 = speeds->f4 * 0.00027777778f;
            delay = speeds->f18;
            duration = speeds->f1C;
        } else {
            duration = entry->f10 - 1;
            delay = duration * 0.5f;
            f34 = 0.0027777778f;
            f38 = 0.0055555557f;
            speed = 0.06666667f;
            rise = 0.050000004f;
            f58 = 0.00027777778f;
        }
        speed += rand_range(-speed * 0.2f, speed * 0.2f);
        rise += rand_range(-rise * 0.2f, rise * 0.2f);
        if (level >= 5) {
            reaction->f0 |= 1;
            moby->collision = 0;
            moby->mode_flags &= ~0x1000;
        }
        if (level >= 3) {
            knockback_aim_at_nearby_targets(moby, &hit_direction, hit_direction, 5.0f, 0.7853982f, 4.0f);
            if (length_xy(hit_direction) < 1.0f) {
                hit_direction = unit_of(hit_direction);
            }
            hit_direction = vu0_max_z(hit_direction, vu0_const_x(0x3F800000));
            rise = rise * fabs_asm(vec_z(hit_direction)) + vu0_load_f(&motion->velocity.f[2]);
            motion->velocity.q = scale_xy(hit_direction, vu0_float_x(speed));
            motion->velocity.q = vu0_set_z(motion->velocity.q, vu0_float_x(rise));
            motion->velocity.q = vector_limit_length(motion->velocity.q, 0.8333334f);
            if (!func_00488828(moby) && level < 5) {
                reaction->f58 = f58;
                reaction->f34 = 0.0f;
                reaction->f38 = 0.0f;
                reaction->f50 = -1.0f;
                reaction->f54 = -1.0f;
            } else {
                reaction->f50 = delay;
                reaction->f54 = duration;
                reaction->f34 = f34;
                reaction->f38 = f38;
                reaction->f58 = f58;
            }
        } else {
            motion->velocity.q = vu0_set_x(motion->velocity.q, vu0_const_x(0));
            motion->velocity.q = vu0_set_y(motion->velocity.q, vu0_const_x(0));
            reaction->f50 = -1.0f;
            reaction->f54 = -1.0f;
        }
        reaction->hit_frame = game_frame_count;
        reaction->f14 = 0;
        moby_update_jump(moby, motion);
        return level;
    }
    if (level >= 5) {
        if (motion == 0 || !(motion->f4 & 0x100)) {
            moby_start_death(moby, -1, 1);
        }
    }
    return level;
}
