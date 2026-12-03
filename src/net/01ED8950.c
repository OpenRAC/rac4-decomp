/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern s32 D_00199030[];

typedef struct { u64 v; } __attribute__((packed)) Unal64;

typedef struct Obj {
    u16 f0;
    u8 pad2[6];
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    s32 f18;
} Obj;

typedef struct Arg1 {
    Obj *f0;
    s32 f4;
} Arg1;

typedef struct Arg0 {
    void *f0;
    u8 pad4[8];
    s32 fC;
} Arg0;

// Runs the entry callbacks of arg1 cnt times, stepping the offset by unit; 1 when all succeed.
static inline s32 func_01ED8950_run(Arg1 *arg1, void *base, s32 cnt, u32 unit) {
    Obj *obj;
    s32 n;
    u64 sp;

    *(Unal64 *)&sp = *(Unal64 *)arg1;
    for (n = 0; n < cnt; n++) {
        obj = arg1->f0;
        if (((s32 (*)(s32, s32))obj->fC)(arg1->f4, obj->f8) == 0) {
            ((void (*)(Arg1 *))D_00199030[0])(arg1);
            return 0;
        }
        if (((s32 (*)(s32, void *, s32))arg1->f0->f14)(1, base, ((s32 *)&sp)[1]) == 0) {
            return 0;
        }
        ((s32 *)&sp)[1] += unit;
    }
    return 1;
}

// Sets bit f0 of arg0->fC when the table at arg1 accepts its entries; returns -0x15 otherwise.
s32 func_01ED8950(Arg0 *arg0, Arg1 *arg1) {
    Obj *obj;
    u16 bit;
    s32 cnt;
    void *base;
    u32 unit;
    u32 mask;

    if (arg0 == NULL) {
        return -0x15;
    }
    obj = arg1->f0;
    bit = obj->f0;
    mask = 0xFFFFFFFFU >> ~bit;
    if (bit == 0xFFFF) {
        return -0x15;
    }
    if (arg0->fC & ~mask) {
        return -0x15;
    }
    cnt = obj->f18;
    base = arg0->f0;
    unit = obj->f10;
    if (cnt >= 2) {
        unit = unit / cnt;
    }
    if (func_01ED8950_run(arg1, base, cnt, unit) == 0) {
        return -0x15;
    }
    arg0->fC |= 1 << bit;
    return 0;
}
