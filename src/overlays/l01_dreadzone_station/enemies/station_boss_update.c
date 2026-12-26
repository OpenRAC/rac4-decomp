#include "common.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct {
    u8 pad0[0x3C];
    u8 *moby;
} Target;

typedef struct {
    u8 pad0[0x144];
    u8 *owner;
    s32 x148;
    u8 pad14C[0x470 - 0x14C];
} CameraSlot;

extern Target hit_records[];
extern u8 *hero_pointers[10];
extern s32 multiplayer_match_mode;
extern s32 coop_campaign_active;
extern s32 game_frame_count;
extern s32 *hero_count_ptr;
extern CameraSlot cameras[];
struct { s32 v[1]; } station_boss_phase_health_floors = { { 0 } };
extern s32 D_00222724;

extern s32 station_boss_is_dead(u8 *);
extern s32 station_boss_update_has_target(u8 *);
extern void station_boss_revive(u8 *);
extern s32 timer_tick_byte(void *);
extern u8 *moby_damage_get(u8 *, s32, s32);
extern void sound_play_moby(s32, s32, u8 *);
extern s32 rand_int(s32, s32);
extern s32 moby_handle_hit(void *);
extern void moby_update_tint(u8 *, s32);
extern void recent_weapons_try_add_level(u8 *, s32, s32);
extern void cheat_menu_change_value_level(f32);
extern s32 target_list_update(void *);
extern void frame_queue_push(void *);
extern u8 *local_hero_get(s32);
extern s32 timer_tick(void *);
extern s32 func_L01_00509D48(u8 *);
extern void moby_set_anim(void *, s32, s32, f32);
extern void moby_set_state(u8 *, s32, s32);
extern s32 message_request_if_not_shown(s32, s32, s32);

/* Per-frame update of the four-phase station boss: scales down some damage sources, shows its
   health bar, records the tracked position every 20 frames, and at each phase's health floor
   changes state and requests a message. Returns 0. */
s32 station_boss_update(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0xAC);
    u8 *damage;
    u8 *hero;
    s32 take_hits;
    s32 i;
    f32 health_floor;
    s32 range;
    s32 message_text;
    s32 message_sound;

    if (station_boss_is_dead(moby) != 0) {
        if (vars[0x5D0] != 0 && station_boss_update_has_target(moby) != 0) {
            station_boss_revive(moby);
        }
        return 0;
    }
    timer_tick_byte(vars + 0x60F);
    range = *(s32 *)(vars + 0x2F8);
    if (moby[0x2C] == 0xFF || (&hit_records[0] + moby[0x2C])->moby != moby) {
        damage = NULL;
    } else {
        damage = moby_damage_get(moby, range, 0);
    }
    if (damage != NULL && *(u8 **)(damage + 0x20) != NULL) {
        if (*(s16 *)(*(u8 **)(damage + 0x20) + 0xBC) == 0x2106 || *(s16 *)(*(u8 **)(damage + 0x20) + 0xBC) == 0x210B) {
            *(f32 *)(damage + 0x2C) *= 0.5f;
        }
        if (*(s16 *)(*(u8 **)(damage + 0x20) + 0xBC) == 0x20AB || *(s16 *)(*(u8 **)(damage + 0x20) + 0xBC) == 0x20E3) {
            *(f32 *)(damage + 0x2C) *= 0.25f;
        }
        if (vars[0x60F] == 0) {
            sound_play_moby(0x16, 0, moby);
            vars[0x60F] = rand_int(0xF, 0x1E);
        }
    }
    take_hits = 1;
    if (*(f32 *)(hero_pointers[0] + 0x2E20) <= 0.0f) {
        if (multiplayer_match_mode == 0 && coop_campaign_active == 1 && *(f32 *)(hero_pointers[1] + 0x2E20) <= 0.0f) {
            take_hits = 0;
        } else if (multiplayer_match_mode != 0 || coop_campaign_active != 1) {
            take_hits = 0;
        }
    }
    if (take_hits) {
        moby_handle_hit(moby);
    } else {
        moby[0x2C] = 0xFF;
    }
    moby_update_tint(moby, 0);
    recent_weapons_try_add_level(moby, 7, -1);
    cheat_menu_change_value_level(*(f32 *)(vars + 0x280) / (f32)*(s32 *)(vars + 0x284));
    target_list_update(moby);
    if (*(s16 *)(vars + 0x2AA) == 0 && *(s32 *)(vars + 0x6C8) <= 0) {
        frame_queue_push(moby);
    }
    for (i = 0; i < *hero_count_ptr; i++) {
        CameraSlot *e = &cameras[i];
        if (e->owner == NULL) {
            e->owner = moby;
            e->x148 = 0;
        }
    }
    vars[0x5FA] = 0;
    hero = local_hero_get(0);
    timer_tick(vars + 0x788);
    if (func_L01_00509D48(moby) != 0 && *(f32 *)(hero + 0x2E20) < *(f32 *)(vars + 0x78C)) {
        *(s32 *)(vars + 0x788) = 120;
    }
    *(f32 *)(vars + 0x78C) = *(f32 *)(hero + 0x2E20);
    if (game_frame_count % 20 == 0) {
        *(u128 *)(vars + 0x6D0) = *(u128 *)(vars + 0x6E0);
        *(u128 *)(vars + 0x6E0) = *(u128 *)(vars + 0x6F0);
        *(u128 *)(vars + 0x6F0) = *(u128 *)(vars + 0x310);
    }
    if (*(s32 *)(vars + 0x6C8) > 0) {
        *(s32 *)(vars + 0x50) &= ~1;
    } else {
        *(s32 *)(vars + 0x50) |= 1;
    }
    if (func_L01_00509D48(moby) != 0 && moby[0x69] != 4) {
        health_floor = station_boss_phase_health_floors.v[moby[0x69] - 1];
        if (*(f32 *)(vars + 0x280) <= health_floor) {
            *(f32 *)(vars + 0x280) = health_floor;
            if (moby[0x54] != 0x19) {
                moby_set_anim(moby, 0x19, 10, 0.0f);
            }
            moby_set_state(moby, 0x12, -1);
            switch (moby[0x69]) {
            case 1:
                message_text = 0x2ACD;
                message_sound = 0x421;
                break;
            case 2:
                message_text = 0x2AE0;
                message_sound = 0x434;
                break;
            case 3:
                message_text = 0x2ADD;
                message_sound = 0x431;
                break;
            default:
                goto skip;
            }
            message_request_if_not_shown(message_text, message_sound, 2);
            *(s32 *)(vars + 0x810) = game_frame_count;
        }
    }
skip:
    if (*(f32 *)(vars + 0x280) <= (f32)D_00222724 && moby[0x69] == 4) {
        message_request_if_not_shown(0x2ADF, 0x433, 2);
    }
    if (*(f32 *)(vars + 0x280) <= 0.0f) {
        if (moby[0x69] != 4) {
            return 0;
        }
        *(f32 *)(vars + 0x280) = 0.0f;
        if (moby[0x54] != 0x1A) {
            moby_set_anim(moby, 0x1A, 10, 0.0f);
        }
        vars[0x85] = 2;
        moby_set_state(moby, 0x1A, 5);
    }
    return 0;
}
