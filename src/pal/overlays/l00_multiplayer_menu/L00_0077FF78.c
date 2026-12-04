/* cflags: @divpad */
#include "common.h"
#include "pal/profile_001721E0.h"

typedef struct Slot {
    u8 x0[0x10];
} Slot;

typedef struct Roster {
    u8 pad0[0x410];
    Slot slot[0x3B];
    s32 team[10];
    s32 rank[10];
} Roster;

extern Roster D_001E0DF8;

s32 func_L00_0077FF00(s32 i);
s32 func_L00_0077FF40(s32 i);
f32 func_L00_0077FDC0(s32 ta, s32 tb, f32 a, f32 b);
f32 func_L00_0077FCA0(f32 x, f32 lo, f32 hi);

f32 func_L00_0077FF78(s32 n) {
    f32 sum;
    f32 cnt;
    f32 r;
    s32 i;
    f32 t;
    f32 res;
    u8 *g;

    if (D_001E0DF8.slot[n].x0[0] != 0) {
    sum = 0.0f;
    cnt = sum;
    r = D_001E0DF8.rank[n];
    for (i = 0; i < 10; i++) {
        if (n == i || func_L00_0077FF00(i) == 0) {
            continue;
        }
        if (func_L00_0077FF40(n) != func_L00_0077FF40(i)) {
            cnt += 1.0f;
        }
    }
    for (i = 0; i < 10; i++) {
        if (n == i || func_L00_0077FF00(i) == 0) {
            continue;
        }
        if (func_L00_0077FF40(n) == func_L00_0077FF40(i)) {
            continue;
        }
        t = func_L00_0077FDC0(D_001E0DF8.team[n], D_001E0DF8.team[i], D_001E0DF8.rank[n], D_001E0DF8.rank[i]);
        sum += t / cnt;
    }
    g = (u8 *)&D_001721E0;
    res = func_L00_0077FCA0(r + sum, 0.0f, *(f32 *)(g + 0x166C));
    } else {
        res = 0.0f;
    }
    return res;
}
