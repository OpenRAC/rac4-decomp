#include "common.h"

extern int func_0045C850(void *q, int value);
extern int func_0045C990(char *p);
extern s32 func_004CE088(u8 *arg0);
extern s32 func_004CE428(s32 i);
extern s32 func_00505B20(void);

typedef struct {
    u8 pad0[0x8];
    s32 f8;
} Type4;

typedef struct {
    u8 pad0[0x8];
    Type4 *f8;
    u8 padC[0xC];
} Type3;

typedef struct {
    u8 pad0[0x34];
    Type3 *f34;
    u8 pad38[0x18];
    s32 f50;
    s32 f54;
    u8 pad58[0x14];
} Type2;

typedef struct {
    u8 pad0[0x210];
    Type2 f210;
    s32 f27C;
} Type1;

extern unsigned int D_00171C08[];
extern char D_23A800[];
extern Type1 D_30ECC0[];

static inline Type3 *get_entry(Type2 *sub) {
    if (sub->f54 < 0) {
        return 0;
    }
    return &sub->f34[sub->f54];
}

/* Validate the selected list item for the current context, record it if unset in D_00171C08, and enqueue it. */
void func_004CE1D0(void) {
    s32 ctx;
    Type1 *slot;
    Type2 *sub;
    Type3 *entry;
    Type4 *item;
    u32 val;

    ctx = func_00505B20();
    slot = &D_30ECC0[ctx];
    sub = &slot->f210;
    if (sub->f50 <= 0) {
        return;
    }

    entry = get_entry(sub);
    item = entry->f8;
    if (func_004CE088((u8 *)item) == 0) {
        return;
    }

    val = func_004CE428(item->f8);
    if ((D_00171C08[val >> 5] & (1 << (val & 0x1F))) == 0) {
        D_30ECC0[ctx].f27C = val;
    }
    func_0045C850(D_23A800, val);
    func_0045C990(D_23A800);
}
