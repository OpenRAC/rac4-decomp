/* Not matching yet: SIZE ours 664 / disc 672 (tools/try_func.py func_L15_004E3500 --diff). Not part of the build. */
#include "common.h"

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
    u8 pad0[0x69];
    u8 kind;
    u8 pad6A[0x42];
    State *state;
} Obj;

s16 D_00222108[4] = {0};
s16 D_00222116 = 0;
s32 D_0022211C = 0;
extern Three D_00222148;
extern Four D_00222158;
extern s32 func_00472560(s32);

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
    s32 ok;
    u8 kind;

    if (D_0022211C >= 0) {
        return D_0022211C;
    }
    kind = obj->kind;
    if (D_00222116 == 0 && kind == 1) {
        D_00222116 = kind;
        D_00222108[1]++;
        state->last = 3;
        return 3;
    }
    count = obj->kind == 3 ? 4 : 3;
    all = 1;
    for (i = 0; i < count; i++) {
        if (D_00222108[i] == 0) {
            all = 0;
            break;
        }
    }
    if (all) {
        for (i = 0; i < count; i++) {
            D_00222108[i] = 0;
        }
    }
    tries = 1;
    do {
        if (obj->kind == 3) {
            pick = func_00472560(4);
        } else {
            pick = func_00472560(3);
        }
        attack = obj->kind != 3 ? three.v[pick] : four.v[pick];
        if (tries < 15 && (D_00222108[pick] != 0 || state->last == attack)) {
            continue;
        }
        ok = 1;
        switch (attack) {
        case 2:
        case 5:
            ok = state->count394 < 4;
            break;
        case 7:
            ok = state->count3A4 < 4;
            break;
        case 8:
            ok = state->count3F0 < 2;
            break;
        }
        if (ok) {
            D_00222108[pick]++;
            state->last = attack;
            return attack;
        }
    } while (tries++ < 20);
    return three.v[func_00472560(3)];
}
