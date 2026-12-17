/* cflags: @divpad */
#include "common.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct {
    f32 lo;
    f32 hi;
} Range;

typedef struct {
    u128 q[3];
} Block48;

typedef struct {
    u8 pad0[0x24];
    f32 x24;
} Class;

extern f32 func_004725D8(f32, f32);
extern u8 *func_0046B930(s32, s32);
extern void func_L01_0047ED00(s32);
extern s32 func_L01_0047EE10(u8 *);
extern void func_00479580(u8 *, u32);
extern void func_00473A88(u8 *, s32, s32);
extern void func_00453718(void *destination, const void *source, u32 bytes);
extern void func_L01_0043FD28(u8 *, u128, s32);
extern void func_0046C718(u8 *, s32, u8 *);
extern void func_004706F0(u8 *);
extern Range D_00221558;
extern Range D_00221560;

static inline void copy48(Block48 *d, Block48 *s) {
    *d = *s;
}

typedef struct {
    u8 pad0[0x40];
    u8 flags[4];
} MVars;

u8 *func_L01_0043FFE8(u8 *src, u8 *owner, u128 pos, s32 arg3, f32 arg4) {
    u8 *m;
    u8 *vars;
    u8 *mv;
    f32 *p;
    s32 i;
    s32 j;

    m = func_0046B930(0x20AB, 0x210);
    if (m == 0) {
        return 0;
    }
    if (src == 0) {
        return 0;
    }
    vars = *(u8 **)(src + 0xAC);
    m[0x30] = src[0x30];
    mv = *(u8 **)(m + 0xAC);
    *(u16 *)(m + 0x32) = *(u16 *)(src + 0x32);
    m[0x23] = src[0x23];
    *(s32 *)(m + 0x60) = *(s32 *)(src + 0x60);
    m[0x31] = 1;
    *(u16 *)(m + 0x34) |= 4;
    *(s32 *)(m + 0xB8) = *(s32 *)(owner + 0x2EF0);
    func_L01_0047ED00(*(s32 *)(vars + 0x64));
    *(s32 *)(mv + 0x94) = func_L01_0047EE10(m);
    func_00479580(m, *(s32 *)(m + 0x60));
    func_00473A88(m, 4, -1);
    *(f32 *)(m + 0x70) = (*(Class **)(m + 0x24))->x24 * (*(f32 *)(src + 0x70) / (*(Class **)(src + 0x24))->x24);
    *(u128 *)(m + 0x10) = *(u128 *)(src + 0x10);
    *(u128 *)(mv + 0xB0) = pos;
    *(u16 *)(mv + 0x48) = *(u16 *)(vars + 0x44);
    *(f32 *)(mv + 0x90) = arg4;
    *(s32 *)(mv + 0x98) = arg3;
    *(u16 *)(mv + 0x4A) = 0;
    func_00453718(mv, vars, 0x40);
    copy48((Block48 *)(m + 0xC0), (Block48 *)(src + 0xC0));
    func_L01_0043FD28(m, *(u128 *)(mv + 0xB0), 1);
    p = (f32 *)(mv + 0x60);
    for (i = 0; i < 4; i++) {
        p[4] = (f32)i * 0.25f;
        p[8] = func_004725D8(D_00221558.lo, D_00221558.hi) * 0.016666668f;
        p[0] = func_004725D8(D_00221560.lo, D_00221560.hi);
        p++;
    }
    for (j = 0; j < 4; j++) {
        ((MVars *)mv)->flags[j] = 1;
        if (mv[0x111 + j * 0x40] == 0) {
            func_0046C718(m, j, mv + 0x110 + j * 0x40);
        }
    }
    func_004706F0(m);
    *(f32 *)(m + 0xC) = *(f32 *)(src + 0xC);
    return m;
}
