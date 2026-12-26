/* cflags: -G16 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    u32 kind;
    s32 f4;
    s32 sender;
} PickupMessage;

typedef struct {
    u8 pad00[4];
    s32 f4;
    u8 pad08[4];
    s32 fC;
    s32 f10;
    u8 pad14[0x20];
    s32 f34;
    s32 f38;
} RespawnPickupVars;

typedef struct {
    u8 pad00[0x10];
    vu0_q pos;
    u8 pad20[0x8C];
    RespawnPickupVars *vars;
    u8 padB0[0x10];
    vu0_q rot[3];
    vu0_q fF0;
} Moby;

typedef struct Hero Hero;
typedef s32 (*Fn4C)(Hero *);

typedef struct {
    u8 pad00[0x4C];
    Fn4C f4C;
} Table;

struct Hero {
    u8 pad00[0x14];
    Table *methods;
    u8 pad18[0x22D8];
    s32 weapon_moby;
    u8 pad22F4[0x24];
    s32 weapon_id;
    u8 pad231C[0x351];
    u8 is_local;
    u8 pad266E[0x76];
    s32 inventory;
};

typedef struct {
    u8 pad00[0x1C];
    u8 f1C;
    u8 pad1D[0x32 - 0x1D];
    u8 f32;
} MatchRules;

extern s32 *D_00220890[1];
extern MatchRules *match_rules;
extern void func_00430C10(void);
extern void func_00430D08(void);
extern void func_00430DF0(void);
s32 D_002211F8 = 0;
void (*respawn_pickup_interface[3])(void) = {func_00430C10, func_00430D08, func_00430DF0};
extern f32 respawn_pickup_weapon_hud_timers[2];
extern void guber_event_read(PickupMessage *, void *, s32);
extern void build_axes_from_direction(vu0_q *, vu0_q *);
extern void matrix_get_euler_angles(vu0_q *, vu0_q *);
extern Hero *hero_find_by_uid(s32);
extern void sound_play_class_on_moby(s32, s32, Moby *, s32);
extern s32 weapon_is_owned(s32, s32);
extern void hero_give_weapon(Hero *, s32, s32, s32);
extern s32 weapon_get_max_ammo(s32, s32);
extern void weapon_set_ammo(s32, s32, s32);
extern void weapon_unlock(s32, s32, s32);
extern void hud_popup_show_text_id(s32, s32);
extern void weapon_pickup_hud_create(Moby *, s32);
extern void weapon_pickup_hud_layout(Moby *, s32);
extern void message_request_once(s32, s32, s32);
extern void moby_free_glow_rings(Moby *);
extern void moby_set_state(Moby *, s32, s32);

/* Whether a message comes from the host of the game. */
static __inline__ s32 is_from_host(PickupMessage *msg) {
    struct { u8 f; } r;

    r.f = 0;
    if (msg != 0) {
        r.f = msg->sender == *D_00220890[0];
    }
    return r.f;
}

/* Handles a network message for this pickup: the host's copy moves it, every other message
 * either gives its contents to the player named in it, updates its bit masks or removes it. */
void respawn_pickup_handle_message(Moby *moby, PickupMessage *msg) {
    RespawnPickupVars *vars = moby->vars;
    Hero *hero;
    s32 owner;
    s32 i;

    if (is_from_host(msg)) {
        if ((msg->kind & 0xF) == 0) {
            f32 a[3];
            f32 b[3];
            vu0_q quad;

            guber_event_read(msg, a, 0xC);
            guber_event_read(msg, b, 0xC);
            {
                f32 y = a[1];
                vu0_q xy = vu0_pair_mixed(a[0], y);
                vu0_q zw = vu0_z_and_zero(a[2]);
                vu0_q turn_xy = vu0_load_pair(b[0], b[1]);
                vu0_q turn_zw = vu0_load_pair(b[2], 0.0f);

                moby->pos = vu0_join(xy, zw);
                quad = vu0_join(turn_xy, turn_zw);
            }
            build_axes_from_direction(moby->rot, &quad);
            matrix_get_euler_angles(moby->rot, &moby->fF0);
            guber_event_read(msg, &vars->fC, 4);
            guber_event_read(msg, &vars->f10, 4);
        }
    } else {
        switch (msg->kind & 0xF) {
        case 0:
            vars->f34 = 0;
            vars->f38 = 0x1E;
            guber_event_read(msg, &owner, 4);
            hero = hero_find_by_uid(owner);
            if (hero) {
                if (hero->is_local) {
                    sound_play_class_on_moby(0, 0, moby, 0x1AFC);
                }
                vars->f4 = owner;
                D_002211F8 = 0;
                for (i = 2; i < 0x14; i++) {
                    if (i == 0xD && match_rules->f1C == 0) {
                        continue;
                    }
                    if (vars->fC >> i & 1) {
                        if (!(u8)weapon_is_owned(hero->inventory, i)) {
                            hero_give_weapon(hero, i, 0, -1);
                        } else {
                            s32 n = weapon_get_max_ammo(hero->inventory, i);

                            if (n) {
                                weapon_set_ammo(hero->inventory, i, n);
                            }
                        }
                    }
                    if ((vars->f10 >> i & 1) && match_rules->f32 == 0) {
                        weapon_unlock(hero->inventory, i, hero->weapon_id == i ? hero->weapon_moby : 0);
                    }
                }
                if (hero->is_local) {
                    s32 slot = hero->methods->f4C(hero);

                    hud_popup_show_text_id(slot, 0x2331);
                    weapon_pickup_hud_create(moby, slot);
                    weapon_pickup_hud_layout(moby, slot);
                    respawn_pickup_weapon_hud_timers[slot] = 6.0f;
                    message_request_once(0x29A2, 0x319, 2);
                }
                moby_set_state(moby, 3, -1);
            }
            break;
        case 1:
            guber_event_read(msg, &vars->fC, 4);
            guber_event_read(msg, &vars->f10, 4);
            moby_free_glow_rings(moby);
            moby_set_state(moby, 5, -1);
            break;
        case 2:
            moby_free_glow_rings(moby);
            moby_set_state(moby, 5, -1);
            break;
        }
    }
}
