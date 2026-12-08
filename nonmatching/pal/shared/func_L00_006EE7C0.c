/* Not matched: PAL SCES_532.85.
 * Exact, but only with the function taking s32 idx.
 * Retail's caller passes the slot in $a0, while src/overlays/shared/L00_006EAB90.c declares and calls
 * the US twin func_L00_006EAC00 as (void), so this definition disagrees with that prototype.
 * Reproduce: python3 tools/check_func.py --version pal func_L00_006EE7C0 nonmatching/pal/shared/func_L00_006EE7C0.c --diff
 */
#include "common.h"
#include "vu0.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct VTable {
    u8 pad0[0x2C];
    void (*f2C)(u8 *, s32, u128 *, u128 *, s32);
} VTable;

typedef struct Ent {
    u8 pad0[0x551];
    u8 f551;
    u8 pad552[0x56C - 0x552];
    void *f56C;
    void *f570;
    u8 pad574[0x5C0 - 0x574];
} Ent;

typedef struct Moby {
    u8 pad0[0x36];
    u16 f36;
    u8 pad38[0x74 - 0x38];
    s16 f74;
    u8 pad76[0xAC - 0x76];
    u8 *fAC;
} Moby;

typedef struct Slot470 {
    u8 pad0[0x470];
} Slot470;

typedef struct Stats {
    u8 pad0[0x18];
    s32 a[3][4];
    s32 b[3][4];
    s32 c[3][4];
    u8 d[0x1C];
} Stats;

/* Player entries of D_00346BE0 (0x31F0 bytes each), read by offset as in L00_006A9A78.c. */
#define S32(p, o) (*(s32 *)((p) + (o)))
#define F32(p, o) (*(f32 *)((p) + (o)))
#define PTR(p, o) (*(u8 **)((p) + (o)))
#define VTBL(p) (*(VTable **)((p) + 0x14))
#define ENT(p) (*(Ent **)((p) + 0x2F00))
#define MOBY(p) (*(Moby **)((p) + 0x2EF0))

extern u8 D_00346BE0[];
extern VTable D_004B5A50;
extern Slot470 D_0022CB80[];
extern Ent D_001EE680[];
extern s32 D_0021EE54;
extern s32 D_0021EE58;
extern u8 D_004CF0F0[];
extern Stats D_00171DB8;
extern s32 D_00171E80[][10];
extern s32 D_00171EF8[][10];
extern s32 D_00171F70[][10];
extern s32 D_00171250[];
extern s16 D_00171BC0[];
extern u8 *D_003367B8[];
s32 D_00220740[2] = {0, 0};

extern void *func_L00_006EBB80(void *);
extern void func_L00_006FAF00(void *, u8 *, s32, void *);
extern void func_0015FA78(s32, u128 *, u128 *, s32, s32, s32, s32, u8 **, f32);
extern void func_005268D8(u8 *, s32);
extern s32 func_0015C6E8(s32);
extern void func_L00_006AFDD8(void *);
extern s32 func_00522868(u8 *, s32);

/* Sets up player p (slot idx) and registers it in D_003367B8[idx]. */
static inline void player_init(u8 *p, s32 idx) {
    s32 n;
    s32 slot;

    func_L00_006EBB80(p);
    p[0x2FEA] = idx;
    VTBL(p) = &D_004B5A50;
    VTBL(p)->f2C(p, 0, (u128 *)(p + 0xA0), (u128 *)(p + 0xB0), idx);
    p[0x2FEA] = idx;
    S32(p, 0x2F10) = idx;
    *(Slot470 **)(p + 0x2EFC) = &D_0022CB80[idx];
    slot = idx * 4;
    ENT(p) = &D_001EE680[slot];
    if (D_0021EE54 == 0 && D_0021EE58 == 1 && idx == 1 && ENT(p)->f551 != 0) {
        ENT(p) = &D_001EE680[1];
    }
    PTR(p, 0x2EEC) = D_004CF0F0;
    ENT(p)->f56C = func_L00_006FAF00;
    ENT(p)->f570 = p + 0x2FEC;
    F32(p, 0x2F04) = vec_x(*(u128 *)(p + 0xA0));
    F32(p, 0x2F08) = vec_y(*(u128 *)(p + 0xA0));
    F32(p, 0x2F0C) = vec_z(*(u128 *)(p + 0xA0));
    func_0015FA78(S32(p, 0x2F10), (u128 *)(p + 0xA0), (u128 *)(p + 0xB0), p[0x2EE4], S32(p, 0x2F14),
                  S32(p, 0x2318), slot, (u8 **)(p + 0x2F28), F32(p, 0x2E20));
    S32(PTR(PTR(p, 0x2F28), 4), 0x38) = idx;
    S32(p, 0) = idx;
    {
        s32 i;
        for (i = 0; i < 3; i++) {
            D_00171E80[i][p[0x2FEA]] = D_00171DB8.a[i][p[0x2FEA]];
            D_00171EF8[i][p[0x2FEA]] = D_00171DB8.b[i][p[0x2FEA]];
            D_00171F70[i][p[0x2FEA]] = D_00171DB8.c[i][p[0x2FEA]];
        }
    }
    if (D_00171DB8.d[p[0x2FEA]] != D_00171250[p[0x2FEA]]) {
        D_00171DB8.d[p[0x2FEA]] = D_00171250[p[0x2FEA]];
        func_005268D8(p, D_00171DB8.d[p[0x2FEA]]);
        S32(p, 0x1AE0) = 0;
    }
    S32(p, 0) = func_0015C6E8(0);
    n = D_00171BC0[8];
    if (n == 0) {
        n = 50;
    }
    F32(p, 0x2F24) = F32(p, 0x2E20) = n;
    PTR(MOBY(p)->fAC, 0xE0) = p;
    func_L00_006AFDD8(p);
    if (D_0021EE54 == 0 && D_0021EE58 == 1 && idx == 1) {
        MOBY(p)->f74 = idx;
        S32(p, 0x2F14) = 0;
        MOBY(p)->f36 |= 0x8000;
        MOBY(p)->f36 &= 0x87FF;
        func_00522868(p, 3);
    }
    if (D_00220740[idx] != 0) {
        func_00522868(p, D_00220740[idx]);
    }
    D_003367B8[idx] = p;
}

void func_L00_006EE7C0(s32 idx) {
    player_init(D_00346BE0 + idx * 0x31F0, idx);
}
