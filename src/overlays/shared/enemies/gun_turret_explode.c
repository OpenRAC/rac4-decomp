/* cflags: -mvu0-use-vf0-vf2 -G16 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    s32 (*call0)(void);
    void (*call)(void);
} Hook;

typedef struct {
    u8 pad0[0x104];
    f32 explosion_height;
    u8 pad108[0x180 - 0x108];
    s32 unk180;
    s32 unk184;
    u8 pad188[0x258 - 0x188];
    u8 unk258;
    u8 pad259[0x283 - 0x259];
    u8 unk283;
    u8 pad284[0x2A0 - 0x284];
    u32 sound_handle;
    u8 pad2A4[0x2C0 - 0x2A4];
    struct TurretCompanion *companion;
} GunTurretExplodeVars;

typedef struct Moby {
    u8 pad0[0x10];
    vu0_q pos;
    u8 pad20[0x74 - 0x20];
    s16 unk74;
    u8 pad76[0xAC - 0x76];
    GunTurretExplodeVars *vars;
} Moby;

struct TurretCompanion {
    u8 pad0[0x98];
    s32 unk98;
    u8 pad9C[0xB8 - 0x9C];
    Moby *owner;
};

extern vu0_q D_00222B50;

extern s32 explosion_spawn(vu0_q, s32, s32, s32, s32, s32, s32, s32,
                         f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32,
                         s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32,
                         vu0_q);
extern void moby_spawn_particles(Moby *, s32, vu0_q, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32, s32);
extern void moby_destroy_reward(Moby *);
extern void hero_credit_kill(Moby *, s32);
extern void line_sound_release(u32);
extern void sound_play_moby(s32, s32, void *);
extern Hook *class_vtable_get(s32, s32, s32);
extern void encounter_refund_reinforcement(void *);
extern void spawn_link_release_order(int, void *);
extern void spawn_link_clear(void *);
extern void moby_unit_disable(void *);
extern void moby_delete(void *);
extern void moby_pool_release(void *);
extern void moby_set_state(void *, s32, s32);

/* Blows a moby up: spawns the explosion and the damage around it, releases what it holds and
   removes it or puts it in its destroyed state. */
void gun_turret_explode(Moby *moby) {
    GunTurretExplodeVars *vars = moby->vars;
    Hook *hook;

    explosion_spawn(vu0_add_z(moby->pos, vu0_load_x(vars->explosion_height)), 0, 0xF, 0xF, 0xF, 0xF, 0x1E, 3, 1.0f, 0.0f, 0.0f, 2.0f,
                  0, 1, 0, 0, 0, 0, 0x80800, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF,
                  0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0, 0, 0, D_00222B50);
    moby->unk74 = 0xF;
    moby_spawn_particles(moby, 0xFFFF, D_00222B50, 1, 0x23, 0xFF, 0xB4, 0,
                  -1.0f, 8.0f, 12.0f, 9.0f, 15.0f, -1.0f, -1.0f, 0);
    moby_destroy_reward(moby);
    hero_credit_kill(moby, 0);
    if (vars->sound_handle != 0xFFFFFFFF) {
        line_sound_release(vars->sound_handle);
        vars->sound_handle = 0xFFFFFFFF;
    }
    sound_play_moby(5, 0, moby);
    hook = class_vtable_get(0x20ED, 0x12, 8);
    if (hook != 0) {
        hook->call();
    }
    encounter_refund_reinforcement(moby);
    if (vars->unk184 != 0 && vars->unk180 != 0) {
        spawn_link_release_order(vars->unk184, moby);
    }
    spawn_link_clear(moby);
    moby_unit_disable(moby);
    if (vars->companion != 0 && vars->companion->owner == moby) {
        vars->companion->unk98 = 0;
        moby_delete(vars->companion);
        vars->companion = 0;
    }
    if (vars->unk258 != 0) {
        moby_delete(moby);
    } else {
        vars->unk283 = 0;
        moby_pool_release(moby);
        moby_set_state(moby, 9, -1);
    }
}
