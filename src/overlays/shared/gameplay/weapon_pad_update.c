#include "common.h"
#include "names/level_41.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    s32 pad_type;
    u8 pad4[0xC];
    s32 item;
    s32 item_extra;
    u8 pad18[0x16];
    s16 f2E;
    u8 pad30[0x45];
    u8 set_up;
    s16 cycle_timer;
    u8 pad78[0x10];
    s32 f88;
    s32 saved_team;
} WeaponPadPvars;

typedef struct {
    s32 weight[5];
} PadTypeWeights;

typedef struct {
    u8 pad0[0x218];
    s32 f218;
} Type3;

extern s32 func_00446418(s32);
extern s32 func_00446C68(u8 *);
extern s32 func_00446D08(u8 *);
extern s32 func_00446DC8(u8 *);
extern void func_00446DF0(u8 *, s32, s32);
extern s32 func_L00_005E60A0(s32);
extern s32 func_L00_006FDE10(s32);
extern void weapon_pad_send_award(void *target, int value_a, int value_b);
extern void weapon_pad_send_setup(void *target, int value_a, int value_b, int value_c);
extern s32 weapon_pad_pick_random_item(s32 arg0);
extern s32 null_guber_uid;
extern PadTypeWeights weapon_pad_type_weights;
extern Type3 online_session_state;
extern s8 *match_rules;

/* Updates a weapon pad: restores its team after a delay, chooses a random pad type and item when
   not yet set up, and rotates the item of an unavailable or cycling pad. */
s32 weapon_pad_update(u8 *pad, s32 skip) {
    WeaponPadPvars *pvars;
    PadTypeWeights weights;
    s32 saved_team;
    s32 neutral_team;
    s32 roll;
    s32 i;
    s32 flag;
    s32 v;

    pvars = *(WeaponPadPvars **)(pad + 0xAC);
    if (skip != 0) {
        return 0;
    }
    saved_team = pvars->saved_team;
    neutral_team = null_guber_uid;
    if (saved_team != neutral_team) {
        if (func_00446C68(pad) == 0) {
            if (online_session_state.f218 - pvars->f88 >= 0x97) {
                weapon_pad_send_award(pad, pvars->saved_team, pvars->f2E);
                pvars->saved_team = neutral_team;
            }
        }
    }
    if (match_rules[0x30] != 0 && pvars->set_up == 0) {
        weights = weapon_pad_type_weights;
        flag = 0;
        roll = func_L00_005E60A0(0x64);
        for (i = 0; i < 5 && flag == 0; i++) {
            if (roll < weights.weight[i]) {
                switch (i) {
                case 0:
                    if (func_L00_006FDE10(0x11) != 0) {
                        pvars->pad_type = 3;
                        flag = 1;
                        pvars->item = 0x10;
                        pvars->item_extra = 0;
                    }
                    break;
                case 1:
                case 2:
                    pvars->pad_type = 3;
                    pvars->item = weapon_pad_pick_random_item(-1);
                    if (pvars->item != -1) {
                        flag = 1;
                    }
                    pvars->item_extra = 0;
                    break;
                case 3:
                    pvars->pad_type = 2;
                    flag = 1;
                    break;
                case 4:
                    pvars->pad_type = 1;
                    flag = 1;
                    break;
                }
            }
            if (flag == 0) {
                roll -= weights.weight[i];
                if (roll < 0) {
                    roll = 0;
                }
            }
        }
        if (pvars->pad_type == 3 && pvars->item == -1) {
            pvars->pad_type = 2;
        }
        if (func_00446D08(pad) == 0) {
            weapon_pad_send_setup(pad, pvars->pad_type, pvars->item, pvars->item_extra);
            pvars->set_up = 1;
        }
    }
    if (pvars->pad_type == 3) {
        if (func_L00_006FDE10(func_00446418(pvars->item)) == 0) {
            s32 next = weapon_pad_pick_random_item(pvars->item);
            if (next == pvars->item) {
                next = 0;
            }
            if (func_00446DC8(pad) == 0) {
                func_00446DF0(pad, next, 0);
            }
        }
    }
    if (pvars->pad_type == 4 && pvars->cycle_timer <= 0) {
        v = weapon_pad_pick_random_item(pvars->item);
        if (v > 0 && func_00446DC8(pad) == 0) {
            func_00446DF0(pad, v, 0);
        }
        pvars->cycle_timer = 0x258;
    }
    return 0;
}
