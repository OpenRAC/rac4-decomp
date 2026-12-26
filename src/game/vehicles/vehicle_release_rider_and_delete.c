/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct Player Player;

typedef struct {
    u8 pad0[0x3C];
    void (*set_state)(Player *, s32, s32, s32, s32);
    u8 pad40[0x4C - 0x40];
    s32 (*get_screen_index)(Player *);
} PlayerMethods;

struct Player {
    u8 pad0[0x14];
    PlayerMethods *methods;
    u8 pad18[0xA0 - 0x18];
    vu0_q position;
    vu0_q rotation;
    u8 padC0[0x204 - 0xC0];
    f32 radius;
    u8 pad208[0x408 - 0x208];
    s16 shield_timer;
    s16 damage_boost_timer;
    u8 pad40C[0x2662 - 0x40C];
    u8 f2662;
    u8 pad2663[0x266D - 0x2663];
    u8 is_local;
    u8 pad266E[0x2DF0 - 0x266E];
    s32 f2DF0;
    u8 pad2DF4[0x2E20 - 0x2DF4];
    f32 health;
    u8 pad2E24[0x2EF0 - 0x2E24];
    void *moby;
    u8 pad2EF4[0x2F24 - 0x2EF4];
    f32 max_health;
    u8 pad2F28[0x2FB0 - 0x2F28];
    f32 damage_multiplier;
    s32 f2FB4;
};

typedef struct {
    u8 pad0[0x2B4];
    s32 rider_index;
    s32 sound_handle;
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0xAC - 0x20];
    Vars *pvars;
    u8 padB0[0xF0 - 0xB0];
    vu0_q fF0;
} Moby;

typedef struct {
    u8 pad0[0x10];
    u8 f10;
    u8 pad11[0x1C - 0x11];
    Moby *moby;
} Sound;

typedef struct {
    u8 pad0[0x3C];
    u8 f3C;
} Object;

extern Sound *sound_from_handle(s16);
extern void moby_delete(void *);
extern f32 collision_sweep_sphere(vu0_q, vu0_q, s32, void *, f32);
extern Object *moby_get_damage_vars(void *);
extern void ui_overlays_request_forward(s32, u32, s32);
extern void sound_stop_handle(s32);
extern void hero_kill(Player *, s32);
extern void hero_reset_inventory(Player *);
extern void hero_teleport(Player *, void *, void *, s32, s32, s32, s32, s32);
extern Player *hero_list[];
extern vu0_q coll_hit_pushed_position;

/* Free the player who sits in this vehicle: stop its sound, put him where he fits and give him back his controls, then delete the vehicle. */
void vehicle_release_rider_and_delete(Moby *moby, s32 respawn)
{
    Vars *vars = moby->pvars;
    Player *player = hero_list[vars->rider_index];
    Sound *sound = sound_from_handle(vars->sound_handle);

    if (sound && moby == sound->moby && sound->f10) {
        sound_stop_handle(vars->sound_handle);
        vars->sound_handle = -1;
    }
    if (player) {
        if (player->is_local)
            ui_overlays_request_forward(player->methods->get_screen_index(player), 1, 1);
        player->f2DF0 = 0;
        if (player->is_local) {
            vu0_q low = moby->position;
            vu0_q high = moby->position;

            low = vu0_sub_z(low, vu0_const_x(0x3F000000));
            high = vu0_add_z(high, vu0_const_x(0x40000000));
            if (collision_sweep_sphere(high, low, 0x10000, moby, player->radius) < 1.0f)
                moby->position = coll_hit_pushed_position;
            player->position = moby->position;
            player->rotation = moby->fF0;
        }
        if (respawn) {
            Object *object;

            hero_reset_inventory(player);
            player->health = player->max_health;
            object = moby_get_damage_vars(player->moby);
            if (object)
                object->f3C = 1;
            if (player->is_local)
                hero_teleport(player, &moby->position, &moby->fF0, 0, 1, 1, 0, 1);
        } else {
            player->methods->set_state(player, 0x76, 0, 1, 0);
            hero_kill(player, 0);
            if (player->is_local)
                player->f2662 = 1;
            else
                player->f2662 = 2;
            player->shield_timer = 0;
            player->f2FB4 = 0;
            player->damage_boost_timer = 0;
            player->damage_multiplier = 1.0f;
        }
    }
    moby_delete(moby);
}
