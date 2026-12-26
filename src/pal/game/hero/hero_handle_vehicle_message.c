#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct VehicleVars {
    char _p0[0x2B0];
    s32 end_reason;
} VehicleVars;

typedef struct Vehicle {
    char net_id[0x20];
    u8 f20;
    char _p21[0xAC - 0x21];
    VehicleVars *fAC;
} Vehicle;

typedef struct Type5 {
    char _p0[0x27B];
    u8 f27B;
} Type5;

typedef struct Type6 {
    char _p0[0x3C];
    u8 f3C;
} Type6;

struct Hero;

typedef struct HeroMethods {
    char _p0[0x38];
    void (*f38)(struct Hero *);
    s32 (*set_state)(struct Hero *, s32, s32, s32, s32);
    char _p40[0x4C - 0x40];
    s32 (*get_player_index)(struct Hero *);
} HeroMethods;

typedef struct Hero {
    char _p0[0x14];
    HeroMethods *methods;
    char _p18[0xA0 - 0x18];
    u128 fA0;
    s32 fB0;
    s32 fB4;
    char _pB8[0x1784 - 0xB8];
    s32 f1784;
    char _p1788[0x25D4 - 0x1788];
    s32 state_type;
    char _p25D8[0x2659 - 0x25D8];
    u8 gravity_mode;
    char _p265A[0x2662 - 0x265A];
    u8 f2662;
    char _p2663[0x266D - 0x2663];
    u8 is_local;
    char _p266E[0x2DDC - 0x266E];
    s32 f2DDC;
    char _p2DE0[0x2DF0 - 0x2DE0];
    Vehicle *f2DF0;
    char _p2DF4[0x2E20 - 0x2DF4];
    f32 health;
    char _p2E24[0x2EF0 - 0x2E24];
    s32 moby;
    char _p2EF4[0x2EFC - 0x2EF4];
    Type5 *view_camera;
    char _p2F00[0x2F10 - 0x2F00];
    s32 player_index;
} Hero;

extern s32 is_online_game;

extern Vehicle *vehicle_spawn_from_wreck(s32 a, s32 b, s32 c);
extern void vehicle_set_rider(Vehicle *a, s32 b);
extern void camera_reset(s32 a, s32 b);
extern s32 message_request_every_nth(s16 a, s16 b, s32 c, s32 d);
extern Type6 *moby_get_damage_vars_pal(s32 a);
extern void hero_reset_inventory(Hero *a);
extern void hero_send_item_masks(Hero *a);
extern void hero_apply_gravity(Hero *a, u128 *b, u128 *c, f32 d);
extern void guber_event_read(s32 *a, u8 *b, s32 n);

static __inline__ void get_u8(s32 *msg, u8 *out) {
    guber_event_read(msg, out, 1);
}

/* Makes the held object of a kind and starts it. */
static __inline__ void hold(Hero *hero, s32 ticks, s32 kind) {
    Vehicle *made = vehicle_spawn_from_wreck(hero->moby, ticks, kind);

    hero->f2DF0 = made;
    vehicle_set_rider(made, hero->player_index);
    hero->health = 1.0f;
}

/* Handles a vehicle message for the hero. Kinds 5 and 7 to 9 put the hero in a new vehicle for a
   number of seconds; kind 6 lets it go and records how it ended. */
void hero_handle_vehicle_message(Hero *hero, s32 *message)
{
    u8 bytes[4];
    s32 ticks;
    u128 saved;
    u32 kind;
    Vehicle *vehicle;
    VehicleVars *vehicle_vars;
    Type6 *obj;

    kind = *message & 0xF;
    switch (kind) {
    case 5:
    case 7:
    case 8:
    case 9:
        if (hero->state_type == 0x14) {
            return;
        }
        if (hero->f2DF0 != NULL) {
            return;
        }
        get_u8(message, &bytes[0]);
        get_u8(message, &bytes[1]);
        moby_get_damage_vars_pal(hero->moby)->f3C = 3;
        if (hero->is_local != 0) {
            saved = hero->fA0;
            hero_apply_gravity(hero, &hero->fA0, &hero->fA0, -0.7f);
            hero_send_item_masks(hero);
            hero->fA0 = saved;
        }
        hero_reset_inventory(hero);
        hero->methods->set_state(hero, 0x31, 1, 1, 1);
        hero->view_camera->f27B = 1;
        hero->gravity_mode = 0;
        hero->f2DDC = 0;
        if (hero->is_local != 0) {
            camera_reset(hero->methods->get_player_index(hero), 1);
        }
        hero->f2662 = 1;
        hero->fB0 = 0;
        hero->fB4 = 0;
        hero->f1784 = 0;
        ticks = bytes[1] * 50;
        hero->methods->f38(hero);
        kind = *message & 0xF;
        if (kind == 5) {
            if (is_online_game == 1 && hero->is_local != 0) {
                message_request_every_nth(0x2992, 0x309, 3, 2);
            }
            hold(hero, ticks, 1);
        } else if (kind == 8) {
            if (is_online_game == 1 && hero->is_local != 0) {
                message_request_every_nth(0x2992, 0x309, 3, 2);
            }
            hold(hero, ticks, 0);
        } else if (kind == 9) {
            if (is_online_game == 1 && hero->is_local != 0) {
                message_request_every_nth(0x2992, 0x309, 3, 2);
            }
            hold(hero, ticks, 3);
        } else {
            if (is_online_game == 1 && hero->is_local != 0) {
                message_request_every_nth(0x2992, 0x309, 3, 2);
            }
            hold(hero, ticks, 2);
        }
        obj = moby_get_damage_vars_pal(hero->moby);
        if (obj != NULL) {
            obj->f3C = 3;
        }
        break;
    case 6:
        get_u8(message, &bytes[2]);
        get_u8(message, &bytes[3]);
        obj = moby_get_damage_vars_pal(hero->moby);
        if (obj != NULL) {
            obj->f3C = 1;
        }
        vehicle = hero->f2DF0;
        if (vehicle != NULL && vehicle->f20 != 0xFE) {
            if (vehicle->f20 == 0xFD) {
                hero->f2DF0 = NULL;
                return;
            }
            vehicle_vars = vehicle->fAC;
            if (vehicle_vars != NULL) {
                if (bytes[2] != 0) {
                    vehicle_vars->end_reason = 2;
                } else if (bytes[3] != 0) {
                    vehicle_vars->end_reason = 3;
                } else {
                    vehicle_vars->end_reason = 1;
                }
            }
        }
        hero->f2DF0 = NULL;
        break;
    }
}
