/* cflags: @ee296 -O2 -G0 -fno-strict-aliasing */
/* Not matched: PAL SCES_532.85.
 * BYTES 20/584 (20 words differ).
 * Register allocation and one branch form: the byte-packing loop uses a1/a0/v1/a2 where retail has a2/a1/a0/v1, the empty
 * count loop ends with bnel where retail has bne, and v0/v1 swap around `e->f100 = arg0->f10`.
 * Reproduce: python3 tools/check_func.py --version pal func_001536E8 nonmatching/pal/core/func_001536E8.c --diff
 */
#include "common.h"

typedef struct {
    u8 b[12];
    u16 fC;
    u16 fE;
} Item;

typedef struct {
    u8 pad0[4];
    s16 f4;
    u8 pad6[0xA];
    s32 f10;
    u8 pad14[8];
    s32 f1C;
    u8 f20;
    u8 f21;
    u8 pad22[2];
    u16 f24;
    u16 f26;
    Item items[10];
    Item fC8;
    u64 fD8;
    u8 fE0[0x20];
    s32 f100;
    u8 f104[0xC];
} Entry;

typedef struct {
    u8 pad0[0x2C];
    s32 f2C;
    u8 pad30[0x10];
    s32 f40;
    s32 f44;
    u8 pad48[0x18];
    s32 f60;
    u8 pad64[0xC];
    u64 f70;
    s32 f78;
    s32 f7C;
    u64 (*f80)(void);
    s32 f84;
    Entry e[4];
} Type1;

extern Type1 D_1BCC28;

typedef struct {
    u8 pad0[6];
    s16 f6;
    u8 pad8[2];
    u8 fA;
    u8 fB;
    s32 fC;
    u32 f10;
    u8 f14[8];
} Pkt;

extern char D_001A44C0[];
extern void func_00126BC0(s32);
extern s32 func_00126BE0(s32);
extern void func_00153558(Entry *, Pkt *);
extern s32 func_00153330(Entry *, Pkt *);
extern s32 func_00153448(Entry *, Pkt *);
extern void func_0011A370(u8 *, u8 *, s32);
extern s32 func_0011D920(s8 *arg0, s8 *arg1, ...);
extern void func_0011A5D0(u8 *, u8 *);

/* Appends the number n, formatted, to the text in list. */
static inline void append_number(u8 *list, s32 n) {
    u8 text[0x70];

    func_0011D920((s8 *)text, (s8 *)D_001A44C0, n);
    func_0011A5D0(list, text);
}

s32 func_001536E8(Pkt *arg0) {
    u8 list[0xD0];
    Entry *e;
    u8 *bits;
    s32 i;
    s32 j;
    s32 row;
    s32 bit;
    u32 count;

    for (i = 0; i < D_1BCC28.f40; i++) {
        if (D_1BCC28.e[i].f4 == arg0->f6) {
            break;
        }
    }
    if (i >= D_1BCC28.f40) {
        return 0x80000000;
    }
    e = &D_1BCC28.e[i];
    if (arg0->fC != 0) {
        e->f10 = arg0->fC;
        return arg0->fC;
    }
    if (arg0->f14[2] == 1) {
        arg0->f10 = 0;
        e->f10 = 0x8000000C;
        return 0x8000000C;
    }
    func_00126BE0(D_1BCC28.f2C);
    func_00153558(e, arg0);
    e->f20 = arg0->fA;
    e->f21 = arg0->fB;
    count = 0;
    for (j = 0; j < 6; j++) {
        if (arg0->f14[j + 2] != 0) {
            arg0->f14[count++] = arg0->f14[j + 2];
        }
    }
    arg0->f10 = count;
    for (i = 0; i < arg0->f10; i++) {
    }
    e->f10 = func_00153330(e, arg0);
    e->f10 = func_00153448(e, arg0);
    func_0011A370(e->f104, arg0->f14, arg0->f10);
    e->f100 = arg0->f10;
    func_00126BC0(D_1BCC28.f2C);
    list[0] = 0;
    for (row = 0; row < 0x20; row++) {
        for (bit = 0; bit < 8; bit++) {
            if ((e->fE0[row] >> bit) & 1) {
                append_number(list, row * 8 + bit);
            }
        }
    }
    return e->f10;
}
