/* PAL version of func_L01_006ACC90: frame counts for 50 Hz. */
#include "common.h"
#include "vu0.h"

typedef struct Type1 {
    s32 f0;
    u8 pad4[0x1C];
    u8 f20[0xF0];
    s32 f110;
    u8 pad114[0xDC];
    vu0_q f1F0;
    vu0_q f200;
    vu0_q f210;
    vu0_q f220;
    u8 pad230[0x40];
    vu0_q f270;
    vu0_q f280;
    u8 f290[0x10];
    u8 f2A0[0x10];
    s32 f2B0;
    u8 pad2B4[0xC];
    s32 f2C0;
    u8 pad2C4[0x10];
    s32 f2D4;
    s32 f2D8;
    s16 f2DC;
    u8 pad2DE[6];
    s16 f2E4;
    u8 pad2E6[0xE];
    s32 f2F4;
    u8 pad2F8[0x2C];
    s32 f324;
    u8 pad328[8];
    s32 f330;
    s32 f334;
    u8 pad338[8];
} Type1;

typedef struct Type2 {
    u8 pad0[0x218];
    s32 f218;
} Type2;

typedef struct Type3 {
    s32 f0;
    u8 pad4[0xD];
    u8 f11;
    u8 pad12[0x1E];
    s32 f30;
    u8 pad34[0x14];
    s32 f48;
} Type3;

typedef struct Type4 {
    s32 f0;
} Type4;

s32 D_002208F4 = 0;
extern Type4 D_L01_0021E8A4;
extern s32 D_L01_0037F428[];
extern u8 D_L01_0037B320[];
extern Type2 D_001721E0[];
extern void *func_00476F40(void *);
extern void *func_L01_006B3AB0(void *arg0);
extern s32 func_L01_006ACBE8(void *arg0);
extern void func_L01_006ACC28(void *arg0);
extern void func_0047F490(void *arg0, s32 arg1);
extern void func_0054C578(void *arg0, void *arg1, s32 arg2);

// Allocate the next 0x340-byte object for arg1, link it to arg1 and to its slot entry, and copy arg1's fields.
void *func_L01_006B21C8(void *arg0, void *arg1) {
    u8 *self;
    s32 idx;
    u8 *entry;
    Type1 *node;
    Type2 *base;
    Type3 *v;

    self = arg1;
    idx = func_L01_006ACBE8(arg0);
    entry = (u8 *)D_L01_0037F428[idx];
    node = (Type1 *)func_L01_006B3AB0(D_L01_0037B320 + D_002208F4 * 0x340);
    *(s32 *)(self + 0x90) = (s32)node;
    *(s32 *)((u8 *)node + 0x324) = (s32)entry;
    {
        s32 next = D_002208F4 + 1;
        node->f2DC = idx;
        node->f2B0 = (s32)self;
        node->f0 = next | 0x2000000;
    }
    node->f2E4 = *(u16 *)(self + 0xB2);
    if (D_L01_0021E8A4.f0 == 1) {
        func_0047F490(self, 0xA);
        node->f2D4 = *(s32 *)(entry + 0x10);
    } else {
        func_0047F490(self, 0);
        node->f2D4 = 0x32;
        *(s32 *)(*(u8 **)(self + 0xAC) + 0x10) = 0;
    }
    node->f2D8 = *(s32 *)(entry + 0xC);
    node->f270 = *(vu0_q *)(self + 0x10);
    node->f280 = *(vu0_q *)(self + 0xF0);
    node->f110 = (s32)(entry + 0x60);
    node->f210 = *(vu0_q *)(self + 0x10);
    node->f220 = *(vu0_q *)(self + 0xF0);
    node->f1F0 = *(vu0_q *)(self + 0x10);
    {
        vu0_q t = *(vu0_q *)(self + 0xF0);
        qzero_f4((u8 *)node + 0x290);
        node->f200 = t;
    }
    qzero_f4((u8 *)node + 0x2A0);
    base = D_001721E0;
    node->f2F4 = 0;
    node->f2C0 = base->f218;
    func_0054C578(node->f20, self + 0x10, base->f218);
    *(s32 *)((u8 *)node + 0x330) = 0;
    *(s32 *)((u8 *)node + 0x334) = 0;
    D_002208F4 = D_002208F4 + 1;
    func_L01_006ACC28(entry);
    v = (Type3 *)func_00476F40(self);
    if (v != 0) {
        v->f11 = 0;
        v->f48 = 6;
        v->f30 = 0;
        v->f0 = 0;
    }
    return node;
}
