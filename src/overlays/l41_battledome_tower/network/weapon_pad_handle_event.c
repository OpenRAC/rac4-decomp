#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_41.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    s32 flags;
    s32 time;
    s32 sender;
} PadEvent;

typedef struct {
    u8 pad00[0x266D];
    u8 active;
    u8 pad266E[0x26E4 - 0x266E];
    s32 inventory;
    u8 pad26E8[0x2FEA - 0x26E8];
    u8 player;
} Hero;

typedef struct {
    s32 kind;
    Hero *hero;
    u8 pad08[8];
    s32 item;
    s32 f14;
    u8 pad18[0x14];
    s16 f2C;
    s16 team;
    u8 pad30[0x45];
    u8 f75;
    s16 f76;
    u8 pad78[4];
    s32 change_time;
    s32 f80;
    u8 pad84[4];
    s32 claim_time;
    s32 claim_uid;
} ItemPadVars;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0x53];
    u16 icon;
    u8 pad76[0x36];
    ItemPadVars *data;
} Moby;

extern s32 *local_net_id_pointer;
extern s32 level_game_time[];
extern s32 null_guber_uid;
extern s32 current_level;
extern s32 weapon_pad_level_bits[];
u16 weapon_pad_mod_icons[4] = {0x20, 0x80, 0x10, 0x40};

extern void guber_event_read(void *, void *, s32);
extern void weapon_pad_reset_state(Moby *);
extern void moby_update_bounds(void *);
extern void moby_set_state(void *, s32, s32);
extern void weapon_pad_delete_display(Moby *);
extern Hero *hero_find_by_uid(u32);
extern void weapon_pad_give_to_hero(Moby *, Hero *);
extern s32 hero_get_moddable_weapon(Hero *);
extern s32 weapon_pad_mod_from_index(s32);
extern s32 omega_mod_allows_weapon(s32, s32);
extern void omega_mod_unlock(s32, s32, s32, s32);
extern void hud_popup_show_text_id(s32, s32);
extern void message_request_once(s32, s32, s32);
extern void message_request(s16, s16, s16, void *, f32, f32, f32, f32);
extern void weapon_pad_set_type(Moby *, s32);
extern void weapon_pad_set_item(Moby *, s32, s32);

static __inline__ u8 is_local(PadEvent *event) {
    u8 result;

    return result = event != NULL && event->sender == *local_net_id_pointer;
}

static __inline__ s32 has_bit(s32 mask, s32 bit) {
    return mask & (1 << bit);
}

/* Applies a network event to a pickup: state snapshot from its owner, or a claim, team, drop or move request. */
void weapon_pad_handle_event(Moby *moby, PadEvent *event) {
    ItemPadVars *pad = moby->data;

    if (is_local(event)) {
        if ((event->flags & 0xF) == 0) {
            f32 pos[3];
            s32 value80;
            s32 kind;
            s32 first;
            s32 second;

            guber_event_read(event, pos, 0xC);
            guber_event_read(event, &value80, 4);
            guber_event_read(event, &kind, 4);
            guber_event_read(event, &first, 4);
            guber_event_read(event, &second, 4);
            weapon_pad_reset_state(moby);
            {
                f32 y = pos[1];

                moby->position = vu0_join(vu0_pair_mixed(pos[0], y), vu0_z_and_zero(pos[2]));
            }
            pad->f80 = value80;
            pad->kind = kind;
            pad->item = first;
            pad->f14 = second;
            moby_update_bounds(moby);
        }
    } else {
        u32 type = event->flags & 0xF;

        switch (type) {
        case 3: {
            s32 stamp;
            s32 team;

            guber_event_read(event, &stamp, 4);
            guber_event_read(event, &team, 4);
            if (moby->state != 2) {
                moby_set_state(moby, 2, -1);
            }
            weapon_pad_delete_display(moby);
            if (level_game_time[0] - pad->change_time >= 0xFA1) {
                if (pad->claim_time == 0 || event->time < pad->claim_time) {
                    pad->team = team;
                    pad->claim_time = event->time;
                    pad->claim_uid = stamp;
                }
            }
            break;
        }
        case 0:
            if (level_game_time[0] - pad->change_time >= 0x7D1) {
                s32 id;
                s32 value;
                Hero *hero;

                guber_event_read(event, &id, 4);
                guber_event_read(event, &value, 4);
                pad->claim_time = 0;
                pad->claim_uid = null_guber_uid;
                hero = hero_find_by_uid(id);
                if ((u32)(pad->kind - 4) < 2) {
                    pad->item = value;
                }
                if (hero != NULL) {
                    weapon_pad_give_to_hero(moby, hero);
                }
                pad->f2C = 1;
                pad->change_time = event->time;
                pad->hero = hero;
                pad->f76 = 0;
                if (hero != NULL && pad->kind == 5) {
                    s32 count = hero_get_moddable_weapon(hero);

                    if (count > 0) {
                        s32 weapon = weapon_pad_mod_from_index(pad->item);

                        moby->icon = weapon_pad_mod_icons[pad->item];
                        if (weapon > 0 && omega_mod_allows_weapon(count, weapon)) {
                            omega_mod_unlock(hero->inventory, weapon, -1, count);
                            if (hero->active) {
                                s32 text = -1;
                                s32 sound = -1;
                                s32 voice = -1;

                                switch (weapon) {
                                case 1:
                                    text = 0x31F2;
                                    sound = 0x334D;
                                    voice = 0x798;
                                    break;
                                case 3:
                                    text = 0x31F3;
                                    sound = 0x3350;
                                    voice = 0x79B;
                                    break;
                                case 7:
                                    text = 0x31F1;
                                    sound = 0x334E;
                                    voice = 0x799;
                                    break;
                                case 5:
                                    text = 0x31F4;
                                    sound = 0x334F;
                                    voice = 0x79A;
                                    break;
                                }
                                if (text != -1) {
                                    hud_popup_show_text_id(hero->player, text);
                                }
                                if (!has_bit(weapon_pad_level_bits[0], (current_level - 1) % 20)) {
                                    message_request_once(0x2F57, 0x638, 2);
                                } else if (sound != -1 && voice != -1) {
                                    message_request(sound, voice, 2, 0, 0.0f, 1.0f, 0.0f, 64.0f);
                                }
                            }
                        }
                    }
                }
            }
            break;
        case 1: {
            s32 a;
            s32 b;
            s32 c;

            guber_event_read(event, &a, 4);
            guber_event_read(event, &b, 4);
            guber_event_read(event, &c, 4);
            weapon_pad_set_type(moby, a);
            weapon_pad_set_item(moby, b, c);
            pad->f75 = type;
            break;
        }
        case 2: {
            s32 b;
            s32 c;

            guber_event_read(event, &b, 4);
            guber_event_read(event, &c, 4);
            weapon_pad_set_item(moby, b, c);
            break;
        }
        }
    }
}
