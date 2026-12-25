/* cflags: -mvu0-use-vf0-vf12 */
#include "common.h"
#include "names/game.h"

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

s16 D_00222108[4] = {0};
s16 D_00222116 = 0;
s32 D_0022211C = -1;
extern Three D_00222148;
extern Four D_00222158;
extern s32 rand_below(s32);

/* Picks the next attack at random among the three (four for kind 3) on offer, using every one
   once before any repeats and not the same twice in a row while it can. */
s32 func_L15_004E3500(Obj *obj) {
    State *state = obj->state;
    Three three = D_00222148;
    Four four = D_00222158;
    s32 count;
    s32 all;
    s32 i;
    s32 tries;
    s32 pick;
    s32 attack;
    Kind kind;
    s32 first;
    s32 j;

    if (D_0022211C >= 0) {
        return D_0022211C;
    }
    kind.value = obj->kind;
    if (D_00222116 == 0 && (first = kind.value) == 1) {
        D_00222116 = first;
        D_00222108[1]++;
        state->last = 3;
        return 3;
    }
    count = kind.value == 3 ? 4 : 3;
    all = 1;
    for (i = 0; i < count; i++) {
        if (D_00222108[i] == 0) {
            all = 0;
            break;
        }
    }
    if (all) {
        for (j = 0; j < count; j++) {
            D_00222108[j] = 0;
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
        if (tries < 15 && (D_00222108[pick] != 0 || state->last == attack)) {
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
        D_00222108[pick]++;
        state->last = attack;
        return attack;
    } while (tries++ < 20);
    return three.v[rand_below(3)];
}
