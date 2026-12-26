/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    u8 pad00[4];
    void (*f4)(void);
} Hook;

typedef struct Moby Moby;

typedef struct {
    u8 pad00[0x98];
    s32 f98;
    u8 pad9C[0x1C];
    Moby *owner;
} Child;

typedef struct {
    u8 pad00[0x104];
    s32 burst_height;
    u8 pad108[0x78];
    s32 f180;
    s32 f184;
    u8 pad188[0xD0];
    u8 f258;
    u8 pad259[0x2A];
    u8 f283;
    u8 pad284[0x3C];
    Child *child;
} Vars;

struct Moby {
    u8 pad00[0x10];
    vu0_q pos;
    u8 pad20[0x54];
    s16 f74;
    u8 pad76[0x36];
    Vars *vars;
};

extern s32 D_00222B50[2];

extern s32 explosion_spawn(vu0_q, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32,
                         s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, vu0_q);
extern void moby_spawn_particles(Moby *, s32, vu0_q, s32, s32, f32, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32);
extern void moby_destroy_reward(Moby *);
extern void hero_credit_kill(Moby *, s32);
extern void sound_stop_by_index(s32, Moby *);
extern s32 sound_play_moby(s32, s32, Moby *);
extern Hook *class_vtable_get(s32, s32, s32);
extern void spawn_link_release_order(s32, Moby *);
extern void spawn_link_clear(Moby *);
extern void moby_unit_disable(Moby *);
extern void moby_delete(void *);
extern s32 moby_pool_release(Moby *);
extern void moby_set_state(Moby *, s32, s32);

/* Breaks the object up: bursts of particles and light, its hooks and carried object are released, then it is removed, or put in state 9 when it can respawn. */
void popup_turret_destroy(Moby *moby) {
    Vars *vars = moby->vars;
    Hook *hook;

    explosion_spawn(vu0_add_z(moby->pos, vu0_load_x(vars->burst_height)), 0, 0xF, 0xF, 0xF, 0xF, 0x1E, 3, 1.0f, 0.0f, 0.0f, 2.0f, 0, 1, 0, 0,
                  0, 0, 0x80800, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF,
                  0x3064FF, 0, 0, 0, *(vu0_q *)D_00222B50);
    moby->f74 = 0xF;
    moby_spawn_particles(moby, 0xFFFF, *(vu0_q *)D_00222B50, 1, 0x3C, -1.0f, 6.0f, 10.0f, 7.0f, 10.0f, 0xFF, -1.0f, -1.0f,
                  0xB4, 0, 0);
    moby_destroy_reward(moby);
    hero_credit_kill(moby, 0);
    sound_stop_by_index(1, moby);
    sound_play_moby(3, 0, moby);
    hook = class_vtable_get(0x20ED, 0x12, 8);
    if (hook != 0) {
        hook->f4();
    }
    if (vars->f184 != 0 && vars->f180 != 0) {
        spawn_link_release_order(vars->f184, moby);
    }
    spawn_link_clear(moby);
    moby_unit_disable(moby);
    if (vars->child != 0 && vars->child->owner == moby) {
        vars->child->f98 = 0;
        moby_delete(vars->child);
        vars->child = 0;
    }
    if (vars->f258 != 0) {
        moby_delete(moby);
    } else {
        vars->f283 = 0;
        moby_pool_release(moby);
        moby_set_state(moby, 9, -1);
    }
}
