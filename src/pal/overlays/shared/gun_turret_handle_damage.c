/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct Moby Moby;
typedef struct Hit Hit;

typedef struct {
    vu0_q f0;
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
    void *f10;
    u8 pad14[0x50 - 0x14];
    f32 health;
    u8 pad54[0x104 - 0x54];
    s32 f104;
    u8 pad108[0x1A4 - 0x108];
    u8 f1A4[0x200 - 0x1A4];
    s16 f200;
    u8 pad202[0x2B0 - 0x202];
    vu0_q f2B0;
} Vars;

struct Moby {
    u8 pad0[0x10];
    vu0_q pos;
    u8 pad20[0x2C - 0x20];
    u8 f2C;
    u8 pad2D[0x34 - 0x2D];
    u16 f34;
    u8 pad36[0x98 - 0x36];
    s32 f98;
    u8 pad9C[0xAC - 0x9C];
    Vars *vars;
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
extern vu0_q D_L01_002226C0;
vu0_q *D_L01_002226D0 = &D_L01_002226C0;
extern f32 death_height;
extern u16 D_001F5E54[];
extern Trail D_003A6320;
extern s32 D_L00_00222390[2];

extern Hit *moby_damage_get(Moby *, s32, s32);
extern s32 func_L01_004FFD18(void *);
extern void moby_update_status_effects(Moby *);
extern void moby_resolve_hit(Moby *, f32 *, f32 *, vu0_q *, u8 *, Hit *);
extern void func_L01_004FFDF8(void *, Vars *, vu0_q);
extern void func_L01_005A6848(void *, s32);
extern void moby_set_tint(Moby *, s32, s32, s32);
extern s32 func_004E2EF0(s32, s32, Moby *);
extern void func_L01_00572880(s16, s32);
extern void func_00477A40(Moby *, s32);
extern void moby_update_tint(Moby *, s32);
extern vu0_q vector_limit_length(vu0_q, f32);
extern vu0_q func_0047B5F8(vu0_q, s32);
extern Moby *func_00432E90(Trail *, s32);
extern f32 func_00472EB8(f32, f32);
extern s32 explosion_spawn(vu0_q, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, f32, s32, s32, s32, s32, s32, s32, s32,
                         s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, vu0_q);
extern void func_0047BFE0(Moby *, s32, vu0_q, s32, s32, f32, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32);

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
    if (moby->f2C == 0xFF || (&hit_records[0] + moby->f2C)->moby != moby) {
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
    Vars *vars = moby->vars;
    Hit *hit = last_hit(moby, 0x0FFFFFFF);

    if (func_L01_004FFD18(moby)) {
        vars->f10 = NULL;
        vars->f200 = 0;
    } else {
        vars->f10 = vars->f1A4;
    }
    moby_update_status_effects(moby);
    moby_resolve_hit(moby, &damage, &friendly, &dir, react, hit);
    if (hit != NULL && hit->attacker != NULL && TOP(hit->attacker) == TOP(moby)) {
        damage = 0.0f;
    }
    if (damage != 0.0f || (hit != NULL && hit->type == 0xA)) {
        if (func_L01_004FFD18(moby)) {
            if (hit->attacker != NULL) {
                from = vu0_sub_xyz(hit->attacker->pos, vu0_turn_point(*D_L01_002226D0, moby->basis, moby->pos));
                vu0_normalize_apart(&from, saved, &saved[1]);
                func_L01_004FFDF8(moby, vars, from);
            }
            damage = 0.0f;
            if (vars->f104 < 0 && hit->attacker != NULL && TOP(hit->attacker)->cls != 0x268B) {
                func_L01_005A6848(moby, 0xC8);
            }
        } else {
            vars->health = fmax_asm(vars->health - damage, 0.0f);
            moby_set_tint(moby, 1, 0, 0);
            func_004E2EF0(3, 0, moby);
            if ((hit == NULL || (hit->attacker != NULL && TOP(hit->attacker)->cls != 0x268B)) && vars->f104 < 0) {
                func_L01_005A6848(moby, 0xC8);
            }
        }
    }
    if (vars->health <= 0.0f || (vars->health > 0.0f && (u8)below(((f32 *)&moby->pos)[2], death_height))) {
        f32 size = 1.5f;
        vu0_q push;
        vu0_q up;

        func_L01_00572880(0x2F4B, 1);
        func_L01_00572880(0x2F50, 1);
        func_L01_00572880(0x2F45, 1);
        func_L01_00572880(0x25B5, 1);
        D_001F5E54[0] = 0;
        moby->f98 = 0;
        moby->f34 |= 0x41;
        func_00477A40(moby, 0);
        push = vector_limit_length(vars->f2B0, 0.10000001f);
        explosion_spawn(moby->pos, size, 10.0f, 0.0f, 1, 0x19, 0x14, 0x14, 0x14, 0x2D, 2, 0.0f,
                      0, 0, 0, 0, 1, 0, 0x80801, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF,
                      0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0, 0, 0,
                      *(vu0_q *)D_L00_00222390);
        up = func_0047B5F8(moby->pos, 1);
        trail = D_003A6320;
        trail.f38 = size * func_00472EB8(1.2f, 2.0f);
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
        trail.f0 = moby->pos;
        func_00432E90(&trail, 5);
        func_0047BFE0(moby, 0x3FF, push, 1, 0x23, -1.0f, 3.0f, 6.0f, 5.0f, 15.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0);
        return 1;
    }
    moby->f2C = 0xFF;
    moby_update_tint(moby, 0);
    return 0;
}
