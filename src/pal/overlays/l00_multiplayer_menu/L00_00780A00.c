/* cflags: @divpad */
#include "common.h"

extern u8 *D_002234A4;
typedef struct Prof {
    u8 pad0[0x34];
    s32 x34;
    u8 pad38[0x160 - 0x38];
    u8 x160[4];
    s32 x164[5];
    s32 x178;
} Prof;

extern Prof D_001721E0;
extern s32 func_L00_00777640(void *, s32, s32, s32 *);
extern s32 func_L00_0077FCD8(s32);
extern s32 func_L00_00780170(s32 *);
extern s32 func_L00_00777490(void *, s32, s32 *);
extern void func_0015BC80(void *, s32);

void func_L00_00780A00(void) {
    s32 st[100];
    void *h;
    s32 i;
    s32 j;
    s32 ok;
    f32 f;
    f32 k;

    h = *(void **)(D_002234A4 + 0x50);
    if (func_L00_00777640(h, D_001721E0.x34, 0, st) == 0) {
        return;
    }
    if (st[10] < 0x100) {
        return;
    }
    i = func_L00_0077FCD8(st[10] - 0x100);
    st[i + 2]++;
    st[i + 3]++;
    st[4]++;
    st[9]++;
    st[8]++;
    f = (f32)st[9] / (f32)st[8] * 100.0f;
    if (1.0f < f) {
        st[5] = f;
    } else {
        st[5] = 0;
    }
    k = 1.0f;
    if (f < k) {
        k = 0.998f;
    } else if (f < 2.0f) {
        k = 0.996f;
    } else if (f < 4.0f) {
        k = 0.99f;
    } else if (f < 10.0f) {
        k = 0.95f;
    } else {
        k = 0.9f;
    }
    st[i] = st[i] * k;
    st[2] = func_L00_00780170(st);
    st[10] = 0;
    ok = func_L00_00777490(h, 0, st);
    for (j = 0; j < 5; j++) {
        D_001721E0.x164[j] = st[func_L00_0077FCD8(j)];
    }
    D_001721E0.x178 = st[2];
    if (ok != 0) {
        func_0015BC80(D_001721E0.x160, 1);
    }
}
