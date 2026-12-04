/* cflags: @divpad */
#include "common.h"

typedef struct G {
    u8 pad0[8];
    s32 x8;
    u8 padC[0x1C - 0xC];
    s32 x1C;
    s32 x20;
    u8 pad24[0x500 - 0x24];
    s32 x500[10];
    s16 h528[10][9];
    s16 h5DC[10][9];
    s16 h690[10];
    s16 h6A4[10];
    s16 h6B8[10];
    u8 pad6CC[0x71C - 0x6CC];
    u8 b71C[0x28];
    u8 b744[0x14];
    f32 f758[10];
    f32 f780[10];
    u8 pad7A8[0x860 - 0x7A8];
    s16 h860[10];
    s16 h874[10];
} G;

typedef struct Prof {
    u8 pad0[0x164];
    s32 x164[5];
    s32 x178;
} Prof;

extern G D_001E0DF8;
extern Prof D_001721E0;
extern s32 func_L00_0077FCD8(s32);
extern s32 func_L00_0077FF00(s32);
extern s32 func_L00_00780170(s32 *);

void func_L00_00780598(s32 *st, s32 *tot, s32 k, f32 val) {
    s32 w;
    s32 l;
    s32 team;
    s32 i;
    s32 j;
    s32 m;
    s32 *p;
    s32 *q;
    f32 f;

    team = D_001E0DF8.x500[k];
    w = 0;
    l = 0;
    if (D_001E0DF8.x1C != -1) {
        if (D_001E0DF8.x1C == team) {
            w = 1;
        } else {
            l = 1;
        }
    }
    if (D_001E0DF8.x20 != -1) {
        if (D_001E0DF8.x20 == k) {
            w = 1;
        } else {
            l = 1;
        }
    }
    st[3] += w;
    st[4] += l;
    st[6] += D_001E0DF8.h6A4[k];
    f = (f32)st[9];
    st[7] += D_001E0DF8.h6B8[k];
    st[8]++;
    f = f / (f32)st[8];
    f *= 100.0f;
    st[10] = 0;
    st[1] = 0;
    st[0x48] += D_001E0DF8.h860[k];
    st[0x47] += D_001E0DF8.h874[k];
    if (1.0f < f) {
        st[5] = f;
    } else {
        st[5] = 0;
    }
    i = func_L00_0077FCD8(D_001E0DF8.x8);
    tot[2] += w;
    tot[3] += l;
    for (j = 0; j < 10; j++) {
        if (func_L00_0077FF00(j) != 0 && D_001E0DF8.x500[j] == team) {
            tot[0] += D_001E0DF8.h6A4[j];
            tot[1] += D_001E0DF8.h6B8[j];
        }
    }
    p = (s32 *)(i * 4 + (u32)st);
    p[0] = val;
    p[1] += w;
    p[2] += l;
    p[3]++;
    p[4] += D_001E0DF8.h6A4[k];
    p[5] += D_001E0DF8.h6B8[k];
    switch (D_001E0DF8.x8) {
    case 0:
        st[0x17] += D_001E0DF8.b71C[k];
        break;
    case 1:
        st[0x1E] += D_001E0DF8.b744[k];
        break;
    case 2:
        break;
    case 3:
        st[0x25] += (s32)D_001E0DF8.f758[k];
        break;
    case 4:
        st[0x2C] += (s32)D_001E0DF8.f780[k];
        break;
    }
    q = st;
    for (m = 0; m < 8; m++) {
        q[0x2D] += D_001E0DF8.h528[k][m];
        q[0x2E] += D_001E0DF8.h5DC[k][m];
        q += 3;
    }
    st[0x49] += D_001E0DF8.h528[k][8];
    st[0x4A] += D_001E0DF8.h5DC[k][8];
    st[0x46] += D_001E0DF8.h690[k];
    st[2] = func_L00_00780170(st);
    for (j = 0; j < 5; j++) {
        D_001721E0.x164[j] = st[func_L00_0077FCD8(j)];
    }
    D_001721E0.x178 = st[2];
}
