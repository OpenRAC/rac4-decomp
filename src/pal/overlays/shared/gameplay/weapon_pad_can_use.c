#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct WeaponPadPvars {
    s32 f0;
    char _p4[0xC];
    s32 item;
    char _p14[0x60];
    u8 team;
} WeaponPadPvars;

typedef struct Moby {
    char _p0[0xAC];
    WeaponPadPvars *pvars;
} Moby;

typedef struct PlayerCameraRecord {
    char _p0[0x27B];
    u8 f27B;
} PlayerCameraRecord;

typedef struct Hero {
    char _p0[0x2EC];
    Moby *standing_moby;
    char _p2F0[0xE];
    s16 f2FE;
    char _p300[0x25CC - 0x300];
    s32 state;
    char _p25D0[0x266D - 0x25D0];
    u8 is_local;
    char _p266E[0x26E4 - 0x266E];
    s32 weapon_record;
    char _p26E8[0x2E20 - 0x26E8];
    f32 f2E20;
    char _p2E24[0x2EFC - 0x2E24];
    PlayerCameraRecord *view_camera;
    char _p2F00[0x14];
    s32 team;
} Hero;

typedef struct MatchRules {
    char _p0[9];
    s8 f9;
    char _pA[0x16];
    u8 f20;
    char _p21[0xE];
    s8 f2F;
} MatchRules;

extern MatchRules *match_rules;

extern s32 pickup_is_barred_for_hero(void *);
extern s32 hero_vehicle_is_wrecked(void *);
extern s32 hero_net_is_responsive(void *);
extern s32 weapon_pad_kind_to_item(s32);
extern s32 weapon_is_owned_ntsc(u8 *, s32);
extern s16 weapon_get_ammo(u8 *, s32);
extern s16 weapon_get_max_ammo(s32, s32);
extern s32 hero_get_moddable_weapon(void *);
extern s32 weapon_pad_mod_from_index(s32);
extern s32 omega_mod_allows_weapon(s32, s32);
extern s32 message_request_once(s16, s16, s32);

/* Whether b's linked object (+0x2EFC) has its 0x27B flag set while b is in state 0x31. */
static inline long func_L41_00447608_flag(Hero *b) {
    long r = 0;
    s32 t;
    if (b->view_camera != 0 && b->view_camera->f27B != 0) {
        t = b->state == 0x31;
        r = t;
    }
    return r;
}

#define CAN_ACT(b) \
    (!((b)->f2E20 <= 0.0f) && \
     (b)->state != 0x39 && \
     (b)->state != 0x68 && \
     (b)->state != 0x6A && \
     (b)->state != 0x76 && \
     (b)->state != 0x7A && \
     (b)->state != 0x7B && \
     (b)->state != 0x7E && \
     (b)->state != 0x7F && \
     (b)->state != 0x94 && \
     (b)->state != 0x99 && \
     func_00540958(b) == 0 && \
     !(func_L41_00447608_flag(b) & 0xFF))

/* Returns 1 when the hero standing on the pad can use it, by pad type (ammo only when not full,
   omega mod only when it fits the weapon); for a wrong team it may queue a message. */
s32 weapon_pad_can_use(Moby *pad, Hero *hero) {
    s32 result = 0;
    WeaponPadPvars *pvars = pad->pvars;
    s32 busy = pickup_is_barred_for_hero(hero);
    s32 weapon, weapon_to_mod, mod;

    if (hero != 0 && hero->standing_moby == pad && hero->f2FE == 0 && busy == 0 && CAN_ACT(hero) &&
        hero_net_is_responsive(hero) != 0 &&
        (hero->team == pvars->team || (pvars->team == 10 && match_rules->f9 == 0 && match_rules->f2F != 0))) {
        switch (pvars->f0) {
        case 1:
        case 2:
            result = 1;
            break;
        case 3:
        case 4:
            weapon = weapon_pad_kind_to_item(pvars->item);
            if (!(u8)weapon_is_owned_ntsc((u8 *)hero->weapon_record, weapon) ||
                (match_rules->f20 == 0 && weapon_get_ammo((u8 *)hero->weapon_record, weapon) < weapon_get_max_ammo(hero->weapon_record, weapon))) {
                result = 1;
            }
            break;
        case 5:
            weapon_to_mod = hero_get_moddable_weapon(hero);
            if (weapon_to_mod > 0) {
                mod = weapon_pad_mod_from_index(pvars->item);
                if (mod > 0) {
                    result = omega_mod_allows_weapon(weapon_to_mod, mod) != 0;
                }
            }
            break;
        }
    } else if (hero != 0 && hero->is_local != 0 && hero->standing_moby == pad && hero->f2FE == 0 && CAN_ACT(hero) &&
               hero->team != pvars->team && match_rules->f9 != 0 && match_rules->f2F != 0) {
        message_request_once(0x2F5E, 0x63F, 2);
    }
    return result;
}
