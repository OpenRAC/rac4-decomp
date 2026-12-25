#include "common.h"

typedef struct {
    u8 pad00[0x18];
    s32 a;
    u8 pad1C[0xC];
    s32 b;
    u8 pad2C[0xC];
    s32 c;
    u8 pad3C[0xC];
    s32 d;
    u8 pad4C[0xC];
    s32 e;
    u8 pad5C[0xC];
    s32 f;
    u8 pad6C[0xC];
    s32 g;
    u8 pad7C[0xC];
    s32 h;
    u8 pad8C[0xC];
    s32 i;
    u8 pad9C[0xC];
    u8 j;
    u8 padA9[0xB];
    u8 k;
} Options;

typedef struct {
    s32 a[8];
    s32 b[8];
    s32 c[8];
    s32 d[8];
    s32 e[8];
    s32 f[8];
    s32 g[8];
    s32 h[8];
    s32 i[8];
    u8 j[8];
    u8 k[8];
    s32 l;
    s32 m;
    s32 n;
    s32 o;
} Defaults;

extern Options D_00171D38;
extern Defaults D_001DFAB0;

/* Gives all eight players the options of the first one. */
void func_0045CB88(void) {
    s32 i;

    for (i = 0; i < 8; i++) {
        D_001DFAB0.a[i] = D_00171D38.a;
        D_001DFAB0.b[i] = D_00171D38.b;
        D_001DFAB0.c[i] = D_00171D38.c;
        D_001DFAB0.d[i] = D_00171D38.d;
        D_001DFAB0.e[i] = D_00171D38.e;
        D_001DFAB0.f[i] = D_00171D38.f;
        D_001DFAB0.g[i] = D_00171D38.g;
        D_001DFAB0.h[i] = D_00171D38.h;
        D_001DFAB0.i[i] = D_00171D38.i;
        D_001DFAB0.j[i] = D_00171D38.j;
        D_001DFAB0.k[i] = D_00171D38.k;
    }
    D_001DFAB0.l = -1;
    D_001DFAB0.m = -1;
    D_001DFAB0.n = -1;
    D_001DFAB0.o = -1;
}
