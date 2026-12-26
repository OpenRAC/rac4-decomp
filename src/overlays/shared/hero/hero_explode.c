/* cflags: @divpad -G16 */
#include "common.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct {
    u8 pad0[0x24];
    f32 scale;
} MobyClass;

typedef struct {
    u8 pad0[0x10];
    u128 x10;
    u8 pad20[0x24 - 0x20];
    MobyClass *class_data;
    u8 pad28[0x30 - 0x28];
    u8 x30;
    u8 x31;
    u16 x32;
    u16 mode_flags;
    u8 pad36[0x70 - 0x36];
    f32 scale;
    u8 pad74[0x98 - 0x74];
    s32 collision;
    u8 pad9C[0xA8 - 0x9C];
    s32 update_function;
    u8 padAC[0xF0 - 0xAC];
    u128 xF0;
} Moby;

typedef struct {
    u8 pad0[0x2B0];
    s32 x2B0;
} Sub2DF0;

typedef struct {
    u8 pad0[0x20];
    u8 state;
    u8 pad21[0xAC - 0x21];
    Sub2DF0 *vars;
} Obj2DF0;

typedef struct {
    u8 pad0[0x67];
    u8 x67;
} Sub2EF4;

typedef struct {
    u8 pad0[0x2B0];
    Sub2EF4 *x2B0;
    u8 pad2B4[0x2E8 - 0x2B4];
    s32 x2E8;
} Vehicle;

typedef struct Hero Hero;
typedef struct {
    u8 pad0[0x3C];
    s32 (*set_state)(Hero *, s32, s32, s32, s32);
} HeroMethods;

struct Hero {
    u8 pad0[0x14];
    HeroMethods *methods;
    u8 pad18[0xA0 - 0x18];
    u128 xA0;
    u128 xB0;
    u8 padC0[0x150 - 0xC0];
    u128 x150;
    u8 pad160[0x3BA - 0x160];
    s16 input_lock_timer;
    u8 pad3BC[0x408 - 0x3BC];
    s16 shield_timer;
    s16 damage_boost_timer;
    u8 pad40C[0x414 - 0x40C];
    s16 poison_timer;
    s16 slow_timer;
    u8 pad418[0x2662 - 0x418];
    u8 x2662;
    u8 weapons_disabled;
    u8 pad2664[0x266D - 0x2664];
    u8 is_local;
    u8 pad266E[0x2DF0 - 0x266E];
    Obj2DF0 *x2DF0;
    u8 pad2DF4[0x2E20 - 0x2DF4];
    s32 x2E20;
    u8 pad2E24[0x2ED6 - 0x2E24];
    u8 x2ED6;
    u8 pad2ED7[0x2EE8 - 0x2ED7];
    s32 carried_moby;
    u8 pad2EEC[0x2EF0 - 0x2EEC];
    Moby *moby;
    Vehicle *vehicle;
};

extern void hero_reset_inventory(Hero *);
extern void hero_restore_current_weapon(Hero *, s32);
extern u128 vector_limit_length(u128, f32);
extern void moby_spawn_particles(Moby *, s32, u128, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32, s32);
extern void sound_play_class_on_moby(s32, s32, Moby *, s32);
extern void vehicle_event_send(Vehicle *, u32, u16, s32);
extern void explosion_spawn(u128, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                          s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, u128);

typedef struct { s32 v; } MultiplayerFlag;
extern MultiplayerFlag is_multiplayer;
extern s32 session_host_client_id[];
extern u128 D_00222290;

/* Blows the hero up: hides and resets his moby, puts him in state 0, drops what he holds in
   multiplayer, detaches from a vehicle and spawns the explosion, particles and sound. */
void hero_explode(Hero *hero) {
    Moby *moby = hero->moby;

    if (moby != NULL) {
        u128 velocity;
        moby->x30 = 0xFF;
        moby->x32 = 0x40;
        moby->x31 = 1;
        moby->x10 = hero->xA0;
        moby->xF0 = hero->xB0;
        moby->mode_flags |= 1;
        moby->update_function = 0;
        moby->x31 = 0;
        hero->methods->set_state(hero, 0, 1, 0, 1);
        if (is_multiplayer.v == 1) {
            hero_reset_inventory(hero);
            if (hero->carried_moby != 0) {
                hero_restore_current_weapon(hero, 0);
            }
        }
        hero->weapons_disabled = 1;
        hero->input_lock_timer = 0xC8;
        hero->poison_timer = 0;
        hero->slow_timer = 0;
        hero->damage_boost_timer = 0;
        hero->shield_timer = 0;
        if (is_multiplayer.v != 1) {
            hero->x2E20 = 0;
        }
        hero->moby->mode_flags &= 0xEFFF;
        hero->moby->collision = 0;
        velocity = vector_limit_length(hero->x150, 1.0f / 12.0f);
        if (is_multiplayer.v == 1) {
            f32 scale = moby->scale / moby->class_data->scale;
            moby->scale = moby->class_data->scale * 2.0f;
            moby_spawn_particles(moby, 0x7FFF, velocity, 1, 0x14, 0xFF, 0xB4, 0, -0.2f, 3.0f, 6.0f, 5.0f, 15.0f, -1.0f, -1.0f, 0);
            moby->scale = moby->class_data->scale * scale;
            sound_play_class_on_moby(0x3D, 0, hero->moby, 0x251C);
        }
    }
    hero->x2662 = 2;
    if (hero->x2DF0 != NULL) {
        s32 b = hero->x2DF0->state;
        if (b == 0xFE) {
        } else if (b == 0xFD) {
        } else if (hero->x2DF0->vars != NULL) {
            hero->x2DF0->vars->x2B0 = 1;
        }
    }
    if (hero->vehicle != NULL && hero->is_local != 0) {
        Vehicle *e = hero->vehicle;
        Sub2EF4 *child = e->x2B0;
        e->x2E8 = 0;
        if (child->x67 < 9 || child->x67 > 11) {
            vehicle_event_send(hero->vehicle, 0xFFFFFFFFU, 6, session_host_client_id[0]);
        }
    }
    if (is_multiplayer.v == 1) {
        explosion_spawn(hero->xA0, 1, 0xF, 0xA, 4, 8, 0x19, 3, 1.0f, 0.0f, 0.0f, 2.0f,
                      0, 0, 0, 0, 0, 0, 0x80800, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF,
                      0x7F60A0FF, 0x280000FF, 0x3064FF, 0, 0, 0, D_00222290);
    } else {
        explosion_spawn(hero->xA0, 1, 0xF, 0xA, 4, 8, 0x19, 3, 1.0f, 0.0f, 0.0f, 2.0f,
                      0, 1, 0, 0, 1, 1, 0x80800, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF,
                      0x7F60A0FF, 0x280000FF, 0x3064FF, 0, 0, 0, D_00222290);
    }
    hero->x2ED6 = 1;
}
