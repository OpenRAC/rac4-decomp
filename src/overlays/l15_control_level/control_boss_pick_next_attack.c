/* cflags: -mvu0-use-vf0-vf12 */
#include "common.h"
#include "names/game.h"
#include "names/level_15.h"
#include "names/levels.h"

typedef struct {
    s32 v[3];
} Three;

typedef struct {
    s32 v[4];
} Four;

typedef struct {
    u8 pad0[0x214];
    s32 last;
    u8 pad218[0x17C];
    s32 count394;
    u8 pad398[0xC];
    s32 count3A4;
    u8 pad3A8[0x48];
    s32 count3F0;
} State;

typedef struct {
    u8 value;
} Kind;

typedef struct {
    u8 pad0[0x69];
    u8 kind;
    u8 pad6A[0x42];
    State *state;
} Obj;

s16 control_boss_attack_use_counts[4] = {0};
s16 control_boss_first_attack_done = 0;
s32 control_boss_forced_attack = -1;
extern Three control_boss_three_attack_choices;
extern Four control_boss_four_attack_choices;
extern s32 rand_below(s32);

/* Picks the next attack at random among the three (four for kind 3) on offer, using every one
   once before any repeats and not the same twice in a row while it can. */
s32 control_boss_pick_next_attack(Obj *obj) {
    State *state = obj->state;
    Three three = control_boss_three_attack_choices;
    Four four = control_boss_four_attack_choices;
    s32 count;
    s32 all;
    s32 i;
    s32 tries;
    s32 pick;
    s32 attack;
    Kind kind;
    s32 first;
    s32 j;

    if (control_boss_forced_attack >= 0) {
        return control_boss_forced_attack;
    }
    kind.value = obj->kind;
    if (control_boss_first_attack_done == 0 && (first = kind.value) == 1) {
        control_boss_first_attack_done = first;
        control_boss_attack_use_counts[1]++;
        state->last = 3;
        return 3;
    }
    count = kind.value == 3 ? 4 : 3;
    all = 1;
    for (i = 0; i < count; i++) {
        if (control_boss_attack_use_counts[i] == 0) {
            all = 0;
            break;
        }
    }
    if (all) {
        for (j = 0; j < count; j++) {
            control_boss_attack_use_counts[j] = 0;
        }
    }
    tries = 1;
    do {
        if (obj->kind == 3) {
            pick = rand_below(4);
        } else {
            pick = rand_below(3);
        }
        attack = obj->kind == 3 ? four.v[pick] : three.v[pick];
        if (tries < 15 && (control_boss_attack_use_counts[pick] != 0 || state->last == attack)) {
            continue;
        }
        switch (attack) {
        case 2:
        case 5:
            if (state->count394 >= 4) {
                continue;
            }
            break;
        case 7:
            if (state->count3A4 >= 4) {
                continue;
            }
            break;
        case 8:
            if (state->count3F0 >= 2) {
                continue;
            }
            break;
        }
        control_boss_attack_use_counts[pick]++;
        state->last = attack;
        return attack;
    } while (tries++ < 20);
    return three.v[rand_below(3)];
}
