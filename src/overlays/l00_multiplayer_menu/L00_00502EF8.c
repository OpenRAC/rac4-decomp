/* cflags: @ee29 @eeas -O2 -G8 */
/* C adapted from rac3 func_L39_004C70F8 (L39); names from relocations vs retail. */
#include "common.h"


typedef struct { void *f0; void *f4; } E_004C70F8;
typedef struct { s32 f0; u8 *f4; } T3C_004C70F8;
typedef struct { void *f0; } T4_004C70F8;
typedef struct { char _p0[4]; void *f4; } T22_004C70F8;
typedef struct {
    s32 f0;
    void *f4;
    char _p8[0x40 - 0x8];
    E_004C70F8 f40[1];
} O_004C70F8;
typedef struct {
    char _p0[0x68];
    void *f68;
} O68_004C70F8;
typedef struct {
    char _p0[0x90];
    void *f90;
    void *f94;
} TB0_004C70F8;
typedef struct {
    char _p0[0x158];
    s32 f158;
    char _p15C[0x168 - 0x15C];
    s32 f168;
} T54_004C70F8;
typedef struct {
    char _p0[0x3C];
    T3C_004C70F8 *f3C;
    char _p40[0x54 - 0x40];
    T54_004C70F8 *f54;
    char _p58[0xB0 - 0x58];
    void *fB0;
    s32 fB4;
    char _pB8[0xE8 - 0xB8];
    s64 fE8;
    char _pF0[0x120 - 0xF0];
    s64 f120;
} S_004C70F8;
extern long func_L00_00527340(void *, s32, s32, s32, long, s32 *);
extern void func_L00_004F84C8(s32, s32, s32, s32, s32);
extern void func_L00_00505D50(void *, s32, s32);
extern void *func_L00_00508028(s32);
extern void *func_L00_004F7A78(s32, u8 **, u64);
extern s32 func_L00_005081E0(void *, void *);
extern void *func_L00_004FF3D8(void *, void *);
extern s32 func_L00_00527640(s64);
extern void *func_L00_004FF228(void);
extern void func_L00_004FF298(void *);
extern void *func_L00_004F7BE0(void *);
extern s32 func_L00_00507E18(void *);
extern s32 func_L00_00527598(void *, void *);
extern void func_004F7AC0(void *);
extern void func_L00_004F79A0(void *);
extern void func_L00_00508310(void *, void (*)(void *));
s32 func_L00_00502EF8(S_004C70F8 *a) {
    s32 out;
    s64 r;
    s32 ret;
    T22_004C70F8 *l22;
    void *l20;
    u8 *cur;
    u8 *p;
    u64 total;
    u64 chunk;
    u64 i;
    s32 err;
    O_004C70F8 *obj;
    void *h;
    E_004C70F8 *slot;
    s32 off;
    E_004C70F8 *tab;

    ret = -1;
    l20 = 0;
    l22 = 0;
    chunk = 0x19000;
    r = func_L00_00527340(a, 0x1130, 0x1131, -1, a->f120 ? a->f120 : chunk, &out);
    if (out == 0) {
        return r;
    }
    if (a->f54->f158 == 0xC) {
        a->f54->f168 = 1;
        return 1;
    }
    if (a->f54->f158 != 0xB) {
        err = 0xA;
        func_L00_004F84C8(20, 0x90, 0x72, 0, 0);
        goto fail;
    }
    p = a->f3C->f4;
    l22 = func_L00_00508028(0);
    if (l22 == 0) {
        func_L00_004F84C8(20, 0x90, 0x21, 0, 0);
        goto cleanup;
    }
    total = ((u64)p[0] << 16) | ((u64)p[1] << 8) | p[2];
    p += 3;
    if (total + 3 != r) {
        err = 0x32;
        func_L00_004F84C8(20, 0x90, 0x9F, 0, 0);
        goto fail;
    }
    for (i = 0; i < total; i += 3 + chunk) {
        chunk = ((u64)p[0] << 16) | ((u64)p[1] << 8) | p[2];
        p += 3;
        if (total < chunk + i + 3) {
            err = 0x32;
            func_L00_004F84C8(20, 0x90, 0x87, 0, 0);
            goto fail;
        }
        cur = p;
        l20 = func_L00_004F7A78(0, &cur, chunk);
        if (l20 == 0) {
            err = 0x2A;
            func_L00_004F84C8(20, 0x90, 0x80D, 0, 0);
            goto fail;
        }
        if (cur != p + (s32)chunk) {
            err = 0x32;
            func_L00_004F84C8(20, 0x90, 0x87, 0, 0);
            goto fail;
        }
        if (func_L00_005081E0(l22, l20) == 0) {
            func_L00_004F84C8(20, 0x90, 0x21, 0, 0);
            goto cleanup;
        }
        l20 = 0;
        p = cur;
    }
    h = func_L00_004FF3D8(a, l22);
    if (a->fB4 != 0 && h == 0) {
        err = func_L00_00527640(a->fE8);
        func_L00_004F84C8(20, 0x90, 0x86, 0, 0);
        goto fail;
    }
    obj = func_L00_004FF228();
    if (obj == 0) {
        goto cleanup;
    }
    if (((TB0_004C70F8 *)a->fB0)->f90 != 0) {
        func_L00_004FF298(((TB0_004C70F8 *)a->fB0)->f90);
    }
    ((TB0_004C70F8 *)a->fB0)->f90 = obj;
    ((O68_004C70F8 *)obj)->f68 = l22;
    l20 = ((T4_004C70F8 *)l22->f4)->f0;
    l22 = 0;
    h = func_L00_004F7BE0(l20);
    if (h == 0 || func_L00_00507E18(h) != 0) {
        l20 = 0;
        err = 2;
        func_L00_004F84C8(20, 0x90, 0xEF, 0, 0);
        goto fail;
    }
    err = func_L00_00527598(l20, h);
    if (err < 0) {
        l20 = 0;
        err = 2;
        func_L00_004F84C8(20, 0x90, 0xF7, 0, 0);
        goto fail;
    }
    obj->f0 = err;
    func_004F7AC0(l20);
    tab = obj->f40;
    off = err * 8;
    slot = (E_004C70F8 *)((char *)tab + off);
    if (slot->f0 != 0) {
        func_L00_004F79A0(slot->f0);
    }
    slot->f0 = l20;
    obj->f4 = (char *)obj + (off + 0x40);
    if (a->fB0 != 0 && ((TB0_004C70F8 *)a->fB0)->f94 != 0) {
        func_L00_004F79A0(((TB0_004C70F8 *)a->fB0)->f94);
    }
    func_004F7AC0(l20);
    ret = 1;
    ((TB0_004C70F8 *)a->fB0)->f94 = l20;
    l20 = 0;
    goto cleanup;
fail:
    func_L00_00505D50(a, 2, err);
cleanup:
    if (l20 != 0) {
        func_L00_004F79A0(l20);
    }
    if (l22 != 0) {
        func_L00_00508310(l22, func_L00_004F79A0);
    }
    return ret;
}
