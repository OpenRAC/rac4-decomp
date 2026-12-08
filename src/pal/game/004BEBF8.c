#include "common.h"

typedef struct {
    s32 (*fn0)(s32, s32, s32);
    s32 pad4;
    s32 (*fn8)(void);
} Type1;

typedef struct {
    u8 pad0[0x18];
    void (*fn18)(void);
} Type2;

typedef struct {
    u8 pad0[2];
    u8 unk2;
    u8 pad3;
    s32 unk4;
    s32 unk8;
} Type3;

typedef struct {
    s32 pad0;
    s32 pad4;
    Type3 *unk8;
    u8 padC[0xC];
} Type4;

typedef struct {
    u8 pad0[0x34];
    Type4 *unk34;
    u8 pad38[0x1C];
    s32 unk54;
} Type5;

extern void func_0045CA60(s32 arg0, s32 arg1, s32 arg2);
extern void func_0046A290(s32 arg0);
extern void *func_0046D428(s32 arg0, s32 arg1, s32 arg2);
extern void func_00498CF8(void);
extern void func_004BDD90(void);
extern s32 func_004BFCC8(u32 a);
extern s32 D_0021DE98;
extern s32 D_0021EE54;
extern s32 D_0021EE58;
extern char D_0030B358[];

static inline void func_004BEBF8_a(s32 mode, s32 arg) {
    Type1 *p;

    p = func_0046D428(0x208A, 0, 0x14);
    if (p == NULL) {
        p = func_0046D428(0x2766, 0, 0x14);
    }
    if (p != NULL && p->fn0 != NULL && p->fn8 != NULL && p->fn8() != 0) {
        p->fn0(mode, arg, 1);
    } else {
        func_0045CA60(mode, 1, arg);
    }
}

static inline void func_004BEBF8_b(s32 arg) {
    Type2 *p;

    p = func_0046D428(0x20A3, 0x10, 0x1C);
    if (p != NULL && p->fn18 != NULL) {
        p->fn18();
    }
    func_0046A290(arg);
}

/* Takes the current entry of the list at D_0030B358 + 0x1EC and its record; the mode is 1, or 0x15 when
   D_0021EE54 == 0 and D_0021EE58 == 1. Depending on record flags +2 and +8 and D_0021DE98 % 20, calls
   the 0x208A (or 0x2766) object callback or func_0045CA60, func_0045CA60(mode, 1, -1), or the 0x20A3
   callback and func_0046A290; func_00498CF8 first when flag +2 is clear; func_004BDD90 last. */
void func_004BEBF8(void) {
    char *page;
    Type5 *rec;
    s32 idx;
    Type4 *ent;
    Type3 *e;
    s32 mode;
    s32 sel;
    s32 id;
    s32 val;

    page = D_0030B358;
    rec = (Type5 *)(page + 0x1EC);
    idx = rec->unk54;
    if (idx < 0) {
        ent = NULL;
    } else {
        ent = &rec->unk34[idx];
    }
    mode = 1;
    e = ent->unk8;
    if (D_0021EE54 == 0) {
        if (D_0021EE58 == 1) {
            mode = 0x15;
        }
    }
    sel = D_0021DE98 % 20;
    if (e->unk8 != 0) {
        id = mode;
    } else {
        id = e->unk4;
    }
    if (e->unk8 != 0) {
        val = func_004BFCC8(e->unk4);
    } else {
        val = 0;
    }
    if (e->unk2 != 0) {
        if (e->unk8 == 0) {
            func_004BEBF8_a(id, val);
            func_004BDD90();
        } else if (sel != 1) {
            func_0045CA60(id, 1, -1);
            func_004BDD90();
        } else {
            func_004BEBF8_b(val);
            func_004BDD90();
        }
        return;
    }
    if (sel == 1) {
        func_00498CF8();
        func_004BEBF8_b(val);
        func_004BDD90();
        return;
    }
    func_00498CF8();
    func_004BEBF8_a(id, val);
    func_004BDD90();
}
