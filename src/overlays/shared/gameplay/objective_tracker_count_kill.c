#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct ObjectiveTrackerVars {
    u8 pad0[4];
    s32 count;
    u8 pad8[8];
    s32 counts_kills;
    s32 required_count;
    s32 victim_class;
    s32 victim_index;
    s16 f20;
    u8 required_weapon;
    u8 required_group;
    u8 pad24;
    u8 distinct_weapons_needed;
    u8 distinct_groups_needed;
    u8 f27;
    u8 f28;
    u8 f29;
    u8 f2A;
    u8 f2B;
    u8 f2C;
    u8 pad2D;
    s16 f2E;
    u8 pad30[0x50];
    s32 weapon_mask;
    s32 distinct_weapon_mask;
    s32 distinct_group_mask;
    u8 pad8C[0x14];
    s32 hit_frames[64];
    s32 hit_keys[64];
} ObjectiveTrackerVars;

typedef struct Moby {
    u8 pad0[0x20];
    u8 state;
    u8 pad21[0x8B];
    ObjectiveTrackerVars *vars;
    u8 padB0[0xC];
    s16 class_id;
} Moby;

typedef struct Player {
    u8 pad0[0x26E4];
    s32 weapon_data;
} Player;

typedef struct Type4 {
    s32 f0;
    s32 kill_value;
} Type4;

extern s32 moby_array;
extern s32 game_frame_count;

s32 func_L00_005C8CF0(s32);
Type4 *func_L00_005EAC30(Moby *);
s32 func_L00_00702148(s32, s32);
void objective_tracker_init();

/* Counts a kill toward a class 0x2682 objective tracker when the victim, weapon and flag
   conditions in its pvars match: by plain count, victim value, per weapon, or a list of hit
   frames. In the single-run mode a miss clears the count. */
void objective_tracker_count_kill(Moby *tracker, Moby *victim, Player *hero, s32 weapon, s32 arg4, s32 arg5, s32 arg6) {
    ObjectiveTrackerVars *vars;
    s32 ok;
    s32 flag;
    s32 bits;
    s32 n;
    s32 i;
    Type4 *p;
    s32 j;
    s32 k;

    if (tracker->class_id == 0x2682) {
        vars = tracker->vars;
        if (tracker->state == 0) {
            objective_tracker_init();
        }
        ok = 1;
        if (vars->counts_kills != 0) {
            flag = 0;
            if (vars->victim_class != -1) {
                if (func_L00_005C8CF0(victim->class_id) != vars->victim_class) {
                    ok = 0;
                }
            }
            if (vars->victim_index != -1) {
                if ((((s32)victim - moby_array) >> 8) != vars->victim_index) {
                    ok = 0;
                }
            }
            if (vars->required_weapon != 0) {
                if (weapon != vars->required_weapon) {
                    ok = 0;
                }
            }
            if (vars->required_group != 0) {
                if (func_L00_00702148(hero->weapon_data, weapon) != vars->required_group) {
                    ok = 0;
                }
            }
            if (vars->distinct_weapons_needed != 0 && vars->f20 == 0) {
                n = 0;
                for (i = 1; i < 20; i++) {
                    n += (vars->distinct_weapon_mask >> i) & 1;
                }
                if (n < vars->distinct_weapons_needed) {
                    vars->distinct_weapon_mask |= 1 << weapon;
                    if (vars->count >= vars->required_count) {
                        ok = 0;
                    }
                }
            }
            if (vars->distinct_groups_needed != 0 && vars->f20 == 0) {
                n = 0;
                for (i = 1; i < 9; i++) {
                    n += (vars->distinct_group_mask >> i) & 1;
                }
                if (n < vars->distinct_groups_needed) {
                    if (vars->count >= vars->required_count) {
                        ok = 0;
                    }
                    vars->distinct_group_mask |= 1 << func_L00_00702148(hero->weapon_data, weapon);
                }
            }
            if (vars->f27 != 0 && vars->f2C != 0) {
                flag = ((vars->weapon_mask >> weapon) ^ 1) & 1;
            }
            if (vars->f28 != 0 && arg4 == 0) {
                ok = 0;
            }
            if (vars->f29 != 0 && arg5 == 0) {
                ok = 0;
            }
            if (vars->f2A != 0 && arg6 == 0) {
                ok = 0;
            }
            if (vars->f2C != 0 && (ok == 0 || flag != 0)) {
                for (k = 0; k < 64; k++) {
                    vars->hit_frames[k] = -1;
                }
                vars->count = 0;
            }
            if (ok != 0) {
                if (vars->f20 != 0 || vars->f2B != 0) {
                    for (j = 0; j < 64; j++) {
                        if (vars->hit_frames[j] == -1) {
                            if (vars->distinct_groups_needed == 0 || func_L00_00702148(hero->weapon_data, weapon) != 0) {
                                vars->hit_frames[j] = game_frame_count;
                            }
                            if (vars->distinct_groups_needed != 0 && func_L00_00702148(hero->weapon_data, weapon) != 0) {
                                vars->hit_keys[j] = func_L00_00702148(hero->weapon_data, weapon);
                            } else if (vars->distinct_weapons_needed != 0) {
                                vars->hit_keys[j] = weapon;
                            }
                            break;
                        }
                    }
                } else if (vars->f27 != 0 && vars->f2C == 0) {
                    for (i = 0; i < 20; i++) {
                        if (vars->hit_frames[i] == -1) {
                            vars->hit_frames[i] = 0;
                        }
                        if (i == weapon) {
                            vars->hit_frames[i]++;
                        }
                    }
                } else if (vars->f2E != 0) {
                    p = func_L00_005EAC30(victim);
                    if (p != 0) {
                        vars->count += p->kill_value;
                    }
                } else {
                    vars->count++;
                }
                vars->weapon_mask |= 1 << weapon;
            }
        }
    }
}
