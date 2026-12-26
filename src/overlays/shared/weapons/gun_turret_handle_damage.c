/* cflags: -mvu0-use-vf0-vf4 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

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
    s32 f44;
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

typedef struct Moby {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0x2C - 0x21];
    u8 hit;
    u8 pad2D[0x34 - 0x2D];
    u16 flags;
    u8 pad36[0x98 - 0x36];
    s32 collision;
    u8 pad9C[0xAC - 0x9C];
    GunTurretPvars *vars;
    u8 padB0[8];
    struct Moby *parent;
    s16 class_id;
    u8 padBE[2];
    vu0_q basis[3];
} Moby;

typedef struct {
    u8 pad0[0x20];
    Moby *moby;
    s32 f24;
    u8 kind;
} Hit;

typedef struct {
    u8 pad0[0x3C];
    void *moby;
} Record;

extern s16 D_001F5DD4[];
extern vu0_q *gun_turret_shield_offset_ptr;
extern s32 D_00222B50[2];
extern f32 death_height;
extern Record hit_records[];
extern Trail shot_trail_effect_defaults;

extern s32 explosion_spawn(vu0_q, f32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32,
                         s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, vu0_q);
extern void * shatter_explosion_spawn_simple(Trail *, s32);
extern f32 rand_range(f32, f32);
extern Hit *moby_damage_get(Moby *, s32, s32);
extern void moby_set_tint(void *, s32, s32, void *);
extern void moby_clear_tint(void *, void *);
extern void moby_update_tint(void *, void *);
extern vu0_q gravity_get_direction(vu0_q, s32);
extern void moby_spawn_particles(Moby *, s32, vu0_q, s32, s32, f32, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32);
extern void moby_resolve_hit(Moby *, f32 *, f32 *, vu0_q *, u8 *, Hit *);
extern void moby_update_status_effects(void *);
extern s32 sound_play_moby(s32, s32, void *);
extern vu0_q vector_limit_length(vu0_q, f32);
extern s32 gun_turret_is_shielded(void *);
extern void gun_turret_note_hit_direction(void *, GunTurretPvars *, vu0_q);
extern void message_cancel(s16, s32);
extern void moby_start_hit_flash(void *, s32);

/* The object at the top of a chain of parents. */
static __inline__ Moby *top_of(Moby *a) {
    Moby *b, *c, *d, *e, *f, *g, *h, *i;

    return !(b = a->parent) ? a
         : !(c = b->parent) ? b
         : !(d = c->parent) ? c
         : !(e = d->parent) ? d
         : !(f = e->parent) ? e
         : !(g = f->parent) ? f
         : !(h = g->parent) ? g
         : !(i = h->parent) ? h : i;
}

/* Whether a height lies below the ground of the level. */
static __inline__ s32 is_below(f32 height) {
    s32 below = height < death_height;

    return (u8)below;
}

/* Takes a hit: the shield notes where it came from, else it costs health; blows up without health or below the level.
 * Tells whether it blew up. */
s32 gun_turret_handle_damage(Moby *moby) {
    u8 react[16];
    GunTurretPvars *vars = moby->vars;
    Hit *hit;
    f32 damage;
    f32 friendly;
    vu0_q direction;

    if (moby->hit == 0xFF || (&hit_records[0] + moby->hit)->moby != moby) {
        hit = 0;
    } else {
        hit = moby_damage_get(moby, 0x0FFFFFFF, 0);
    }
    if (gun_turret_is_shielded(moby)) {
        vars->armor = 0;
        vars->f200 = 0;
    } else {
        vars->armor = vars->plates;
    }
    moby_update_status_effects(moby);
    moby_resolve_hit(moby, &damage, &friendly, &direction, react, hit);
    if (hit != 0 && hit->moby != 0) {
        Moby *a = moby;
        Moby *b, *c, *d, *e, *f, *g, *h, *i;

        if (top_of(hit->moby) == (!(b = a->parent) ? a
                                  : !(c = b->parent) ? b
                                  : !(d = c->parent) ? c
                                  : !(e = d->parent) ? d
                                  : !(f = e->parent) ? e
                                  : !(g = f->parent) ? f
                                  : !(h = g->parent) ? g
                                  : (i = h->parent) ? i : h)) {
            damage = 0.0f;
        }
    }
    if (damage != 0.0f || (hit != 0 && hit->kind == 0xA)) {
        if (gun_turret_is_shielded(moby)) {
            if (hit->moby != 0) {
                vu0_q hit_direction = vu0_sub_xyz(hit->moby->position, vu0_turn_point(*gun_turret_shield_offset_ptr, moby->basis, moby->position));

                vu0_normalize(&hit_direction);
                gun_turret_note_hit_direction(moby, vars, hit_direction);
            }
            damage = 0.0f;
            if (vars->target < 0 && hit->moby != 0 && top_of(hit->moby)->class_id != 0x268B) {
                moby_start_hit_flash(moby, 0xF0);
            }
        } else {
            vars->health = fmax_asm(vars->health - damage, 0.0f);
            moby_set_tint(moby, 1, 0, 0);
            sound_play_moby(3, 0, moby);
            if ((hit == 0 || (hit->moby != 0 && top_of(hit->moby)->class_id != 0x268B)) && vars->target < 0) {
                moby_start_hit_flash(moby, 0xF0);
            }
        }
    }
    if (vars->health <= 0.0f || (vars->health > 0.0f && is_below(vu0_lane_z(moby->position)))) {
        Trail trail;
        vu0_q velocity;
        vu0_q up;
        f32 size;

        message_cancel(0x2F4B, 1);
        size = 1.5f;
        message_cancel(0x2F50, 1);
        message_cancel(0x2F45, 1);
        message_cancel(0x25B5, 1);
        D_001F5DD4[0] = 0;
        moby->collision = 0;
        moby->flags |= 0x41;
        moby_clear_tint(moby, 0);
        velocity = vector_limit_length(vars->velocity, 0.083333336f);
        explosion_spawn(moby->position, size, 1, 0x19, 0x14, 0x14, 0x14, 0x2D, 2, 10.0f, 0.0f, 0.0f, 0, 0, 0, 0, 1, 0,
                      0x80801, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF,
                      0x3064FF, 0, 0, 0, *(vu0_q *)D_00222B50);
        up = gravity_get_direction(moby->position, 1);
        trail = shot_trail_effect_defaults;
        trail.f38 = size * rand_range(1.2f, 2.0f);
        trail.f4A = 0xF;
        trail.f34 = 4.0f;
        trail.f20 = up;
        trail.f30 = 10.0f;
        trail.f74 = 3.0f;
        trail.f42 = 0x23;
        trail.f40 = 0x2D;
        trail.f70 = 2;
        trail.f4C = 0.45f;
        trail.f48 = 0x28;
        trail.f3E = 0xA;
        trail.f3C = 0xF;
        trail.position = moby->position;
        trail.f50 = 2.0f;
        shatter_explosion_spawn_simple(&trail, 5);
        moby_spawn_particles(moby, 0x3FF, velocity, 1, 0x23, -1.0f, 3.0f, 6.0f, 5.0f, 15.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0);
        return 1;
    }
    moby->hit = 0xFF;
    moby_update_tint(moby, 0);
    return 0;
}
