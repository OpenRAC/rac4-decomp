/* cflags: @divpad */
#include "common.h"
#include "pal/profile_001721E0.h"
extern Type4 D_00172160;

typedef struct Slot {
    u8 x0[0x10];
} Slot;

typedef struct Roster {
    u8 pad0[0x410];
    Slot slot[0x3B];
    s32 team[10];
    s32 rank[10];
} Roster;

extern Roster D_001E0D78;

s32 func_L00_0077AB20(s32 i);
s32 func_L00_0077AB60(s32 i);
f32 func_L00_0077A9E0(s32 ta, s32 tb, f32 a, f32 b);
f32 func_L00_0077A8C0(f32 x, f32 lo, f32 hi);

f32 func_L00_0077AB98(s32 n) {
    f32 sum;
    f32 cnt;
    f32 r;
    s32 i;
    f32 t;
    f32 res;
    u8 *g;

    if (D_001E0D78.slot[n].x0[0] != 0) {
    sum = 0.0f;
    cnt = sum;
    r = D_001E0D78.rank[n];
    for (i = 0; i < 10; i++) {
        if (n == i || func_L00_0077AB20(i) == 0) {
            continue;
        }
        if (func_L00_0077AB60(n) != func_L00_0077AB60(i)) {
            cnt += 1.0f;
        }
    }
    for (i = 0; i < 10; i++) {
        if (n == i || func_L00_0077AB20(i) == 0) {
            continue;
        }
        if (func_L00_0077AB60(n) == func_L00_0077AB60(i)) {
            continue;
        }
        t = func_L00_0077A9E0(D_001E0D78.team[n], D_001E0D78.team[i], D_001E0D78.rank[n], D_001E0D78.rank[i]);
        sum += t / cnt;
    }
    g = (u8 *)&D_00172160;
    res = func_L00_0077A8C0(r + sum, 0.0f, *(f32 *)(g + 0x166C));
    } else {
        res = 0.0f;
    }
    return res;
}
