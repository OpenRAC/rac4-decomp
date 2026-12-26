/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct Moby Moby;
typedef struct Hit Hit;

typedef struct {
    vu0_q position;
    vu0_q f10;
    vu0_q f20;
    f32 f30;
    f32 f34;
    f32 f38;
    s16 f3C;
    s16 f3E;
    s16 f40;
    s16 f42;
    s16 f44;
    s16 f46;
    s16 f48;
    s16 f4A;
    f32 f4C;
    f32 f50;
    s32 pad54[3];
    u32 f60;
    u32 f64;
    u32 f68;
    s32 f6C;
    s16 f70;
    s16 f72;
    f32 f74;
    s32 pad78[2];
} Trail;

typedef struct {
    u8 pad0[0x10];
    void *armor;
    u8 pad14[0x50 - 0x14];
    f32 health;
    u8 pad54[0x104 - 0x54];
    s32 target;
    u8 pad108[0x1A4 - 0x108];
    u8 plates[0x200 - 0x1A4];
    s16 f200;
    u8 pad202[0x2B0 - 0x202];
    vu0_q velocity;
} GunTurretPvars;

struct Moby {
    u8 pad0[0x10];
    vu0_q pos;
    u8 pad20[0x2C - 0x20];
    u8 hit_slot;
    u8 pad2D[0x34 - 0x2D];
    u16 mode_flags;
    u8 pad36[0x98 - 0x36];
    s32 collision;
    u8 pad9C[0xAC - 0x9C];
    GunTurretPvars *vars;
    u8 padB0[0xB8 - 0xB0];
    Moby *parent;
    s16 cls;
    u8 padBE[2];
    vu0_q basis[3];
};

struct Hit {
    u8 pad00[0x20];
    Moby *attacker;
    s32 flags;
    u8 type;
};

typedef struct {
    u8 pad00[0x3C];
    Moby *moby;
} Target;

extern Target hit_records[];
/* A point of the object, in its own axes, that hit directions are measured from. */
extern vu0_q gun_turret_front_shield_offset;
vu0_q *gun_turret_shield_offset_ptr = &gun_turret_front_shield_offset;
extern f32 death_height;
extern u16 D_001F5E54[];
extern Trail shot_trail_effect_defaults;
extern s32 D_L00_00222390[2];

extern Hit *moby_damage_get(Moby *, s32, s32);
extern s32 gun_turret_is_shielded(void *);
extern void moby_update_status_effects(Moby *);
extern void moby_resolve_hit(Moby *, f32 *, f32 *, vu0_q *, u8 *, Hit *);
extern void gun_turret_note_hit_direction(void *, GunTurretPvars *, vu0_q);
extern void moby_start_hit_flash(void *, s32);
extern void moby_set_tint(Moby *, s32, s32, s32);
extern s32 sound_play_moby_pal(s32, s32, Moby *);
extern void message_cancel_pal(s16, s32);
extern void moby_clear_tint_pal(Moby *, s32);
extern void moby_update_tint(Moby *, s32);
extern vu0_q vector_limit_length(vu0_q, f32);
extern vu0_q gravity_get_direction(vu0_q, s32);
extern Moby *shatter_explosion_spawn_simple(Trail *, s32);
extern f32 rand_range_pal(f32, f32);
extern s32 explosion_spawn(vu0_q, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, f32, s32, s32, s32, s32, s32, s32, s32,
                         s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, vu0_q);
extern void moby_spawn_particles_pal(Moby *, s32, vu0_q, s32, s32, f32, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32);

/* The last of the parent links from o, following at most eight of them. */
#define TOP(o) \
    ((o)->parent != NULL \
     ? ((o)->parent->parent != NULL \
        ? ((o)->parent->parent->parent != NULL \
           ? ((o)->parent->parent->parent->parent != NULL \
              ? ((o)->parent->parent->parent->parent->parent != NULL \
                 ? ((o)->parent->parent->parent->parent->parent->parent != NULL \
                    ? ((o)->parent->parent->parent->parent->parent->parent->parent != NULL \
                       ? ((o)->parent->parent->parent->parent->parent->parent->parent->parent != NULL ? (o)->parent->parent->parent->parent->parent->parent->parent->parent : (o)->parent->parent->parent->parent->parent->parent->parent) \
                       : (o)->parent->parent->parent->parent->parent->parent) \
                    : (o)->parent->parent->parent->parent->parent) \
                 : (o)->parent->parent->parent->parent) \
              : (o)->parent->parent->parent) \
           : (o)->parent->parent) \
        : (o)->parent) \
     : (o))

static inline Hit *last_hit(Moby *moby, s32 mask) {
    if (moby->hit_slot == 0xFF || (&hit_records[0] + moby->hit_slot)->moby != moby) {
        return NULL;
    }
    return moby_damage_get(moby, mask, 0);
}

static inline s32 below(f32 z, f32 height) {
    return z < height;
}

/* Takes the hits of the last frame; returns whether the object has blown up. */
s32 gun_turret_handle_damage(Moby *moby) {
    u8 react[16];
    vu0_q saved[2];
    Trail trail;
    f32 damage;
    f32 friendly;
    vu0_q dir;
    vu0_q from;
    GunTurretPvars *vars = moby->vars;
    Hit *hit = last_hit(moby, 0x0FFFFFFF);

    if (gun_turret_is_shielded(moby)) {
        vars->armor = NULL;
        vars->f200 = 0;
    } else {
        vars->armor = vars->plates;
    }
    moby_update_status_effects(moby);
    moby_resolve_hit(moby, &damage, &friendly, &dir, react, hit);
    if (hit != NULL && hit->attacker != NULL && TOP(hit->attacker) == TOP(moby)) {
        damage = 0.0f;
    }
    if (damage != 0.0f || (hit != NULL && hit->type == 0xA)) {
        if (gun_turret_is_shielded(moby)) {
            if (hit->attacker != NULL) {
                from = vu0_sub_xyz(hit->attacker->pos, vu0_turn_point(*gun_turret_shield_offset_ptr, moby->basis, moby->pos));
                vu0_normalize_apart(&from, saved, &saved[1]);
                gun_turret_note_hit_direction(moby, vars, from);
            }
            damage = 0.0f;
            if (vars->target < 0 && hit->attacker != NULL && TOP(hit->attacker)->cls != 0x268B) {
                moby_start_hit_flash(moby, 0xC8);
            }
        } else {
            vars->health = fmax_asm(vars->health - damage, 0.0f);
            moby_set_tint(moby, 1, 0, 0);
            sound_play_moby_pal(3, 0, moby);
            if ((hit == NULL || (hit->attacker != NULL && TOP(hit->attacker)->cls != 0x268B)) && vars->target < 0) {
                moby_start_hit_flash(moby, 0xC8);
            }
        }
    }
    if (vars->health <= 0.0f || (vars->health > 0.0f && (u8)below(((f32 *)&moby->pos)[2], death_height))) {
        f32 size = 1.5f;
        vu0_q push;
        vu0_q up;

        message_cancel_pal(0x2F4B, 1);
        message_cancel_pal(0x2F50, 1);
        message_cancel_pal(0x2F45, 1);
        message_cancel_pal(0x25B5, 1);
        D_001F5E54[0] = 0;
        moby->collision = 0;
        moby->mode_flags |= 0x41;
        moby_clear_tint_pal(moby, 0);
        push = vector_limit_length(vars->velocity, 0.10000001f);
        explosion_spawn(moby->pos, size, 10.0f, 0.0f, 1, 0x19, 0x14, 0x14, 0x14, 0x2D, 2, 0.0f,
                      0, 0, 0, 0, 1, 0, 0x80801, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF,
                      0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0, 0, 0,
                      *(vu0_q *)D_L00_00222390);
        up = gravity_get_direction(moby->pos, 1);
        trail = shot_trail_effect_defaults;
        trail.f38 = size * rand_range_pal(1.2f, 2.0f);
        trail.f34 = 4.0f;
        trail.f20 = up;
        trail.f30 = 10.0f;
        trail.f42 = 0x23;
        trail.f40 = 0x2D;
        trail.f70 = 2;
        trail.f4C = 0.45f;
        trail.f48 = 0x28;
        trail.f3E = 0xA;
        trail.f4A = 0xF;
        trail.f3C = 0xF;
        trail.f50 = 2.0f;
        trail.f74 = 3.0f;
        trail.position = moby->pos;
        shatter_explosion_spawn_simple(&trail, 5);
        moby_spawn_particles_pal(moby, 0x3FF, push, 1, 0x23, -1.0f, 3.0f, 6.0f, 5.0f, 15.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0);
        return 1;
    }
    moby->hit_slot = 0xFF;
    moby_update_tint(moby, 0);
    return 0;
}
