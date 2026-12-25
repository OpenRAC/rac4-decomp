#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x26E4];
    u8 *f26E4;
} Player;

extern s32 game_state;
extern s32 game_frame_count;
extern u8 D_0021DE1C[8];
extern s32 pending_game_state;
extern s32 player_bolts[];
extern s16 D_00171B50[];
extern s32 D_003DD7F0[];
extern Player *hero_list[];
extern s32 func_0045CB50(void);
extern void func_0045C598(s32, s32, void *);
extern s32 challenges_all_completed(void);
extern s32 func_004FC518(void);
extern Player *local_hero_get(s32);
extern s32 weapon_get_level(u8 *, s32);
extern s32 func_00548DA0(u8 *, s32);
extern s32 omega_mod_is_owned(u8 *, s32);

/* Awards one of six goals once its condition holds and shows its message; 1 if the player has it. `known` skips the
   test when it points to a flag that is set; `waiting` is set where the condition does not hold yet. */
s32 func_004FCE78(s32 goal, s32 *known, s32 *waiting) {
    s32 slot;
    s32 i;
    s32 weapons;
    s32 count;

    if (func_0045CB50() == 0 || game_frame_count < 5 || pending_game_state == 2 || pending_game_state == 1 || game_state == 2 ||
        game_state == 1) {
        return 0;
    }
    for (slot = 0; slot < 6; slot++) {
        if (goal == D_003DD7F0[slot] && ((D_0021DE1C[4] >> slot) & 1)) {
            return 1;
        }
    }
    if (known != NULL && *known != 0) {
        return 1;
    }
    if (waiting != NULL && *waiting != 0) {
        return 0;
    }
    switch (goal) {
    case 0x26FA:
        weapons = 0;
        for (i = 2; i < 11; i++) {
            if (func_00548DA0(local_hero_get(0)->f26E4, i)) {
                weapons++;
            }
        }
        count = 0;
        if (func_00548DA0(local_hero_get(0)->f26E4, 15)) {
            weapons++;
        }
        for (i = 1; i < 9; i++) {
            if (omega_mod_is_owned(local_hero_get(0)->f26E4, i)) {
                count++;
            }
        }
        if (weapons < 10 || count < 8) {
            return 0;
        }
        D_0021DE1C[4] |= 1;
        func_0045C598(0x352A, 2, NULL);
        return 1;
    case 0x26FB:
        count = 0;
        for (i = 2; i < 11; i++) {
            if (weapon_get_level(hero_list[0]->f26E4, i) >= 10) {
                count++;
            }
        }
        if (weapon_get_level(local_hero_get(0)->f26E4, 15) >= 10) {
            count++;
        }
        if (count < 10) {
            return 0;
        }
        D_0021DE1C[4] |= 2;
        func_0045C598(0x352B, 2, NULL);
        return 1;
    case 0x26FC:
        if (D_00171B50[0] > 100) {
            D_0021DE1C[4] |= 4;
            func_0045C598(0x352C, 2, NULL);
            return 1;
        }
        if (waiting != NULL) {
            *waiting = 1;
        }
        return 0;
    case 0x26FD:
        if (player_bolts[0] >= 400000) {
            D_0021DE1C[4] |= 8;
            func_0045C598(0x352D, 2, NULL);
            return 1;
        }
        if (waiting != NULL) {
            *waiting = 1;
        }
        return 0;
    case 0x26FE:
        if (challenges_all_completed()) {
            D_0021DE1C[4] |= 0x10;
            func_0045C598(0x352E, 2, NULL);
            return 1;
        }
        if (waiting != NULL) {
            *waiting = 1;
        }
        return 0;
    case 0x2716:
        if (func_004FC518() >= 445) {
            D_0021DE1C[4] |= 0x20;
            func_0045C598(0x352F, 2, NULL);
            return 1;
        }
        if (waiting != NULL) {
            *waiting = 1;
        }
        return 0;
    }
    return 0;
}
