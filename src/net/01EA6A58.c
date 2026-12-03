/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct {
    u16 key;
    u16 f2;
} Ent;

typedef struct {
    s32 f0;
    u32 f4;
    Ent *f8;
} Tbl;

typedef struct {
    u8 pad0[0x40C];
    Tbl *f40C;
    u8 pad410[0x474 - 0x410];
    s32 f474;
    u8 pad478[0x4A0 - 0x478];
    s32 f4A0;
} Obj;

typedef struct {
    u8 pad0[0x14];
    s32 (*f14)(s32, u16 *);
    u8 pad18[0x80 - 0x18];
    s32 (*f80)(s32, s32, u8, u8 *, s32, u16 *, s32, u16);
} Ops;

extern Ops *D_00167F3C[];
extern void func_0011A518(void *, s32, s32);

/* Scans arg0's table for the key the +0x14 callback gives, sets a bitmap bit per hit and flushes each 0x3F8-entry run through the +0x80 callback. */
void func_01EA6A58(Obj *arg0, s32 arg1)
{
    u8 bits[0x80];
    u16 key;
    u16 i;
    s32 open;
    s32 start;
    u8 idx;
    s32 d;
    s32 q;

    if (arg0->f4A0 == 0 || arg0->f40C->f0 == 0) {
        return;
    }
    func_0011A518(bits, 0, 0x7F);
    idx = 0;
    start = 0;
    open = 0;
    if (D_00167F3C[0]->f14(arg0->f474, &key) != 0) {
        return;
    }
    for (i = 0; i < arg0->f40C->f4; i++) {
        if (arg0->f40C->f8[i].key == key) {
            if (!open) {
                start = i;
                open = 1;
            }
            d = i - start;
            q = d / 8;
            idx = q;
            bits[idx] |= 1 << (d - q * 8);
        }
        if (open && i == start + 0x3F7) {
            open = 0;
            if (D_00167F3C[0]->f80(arg0->f474, start, idx + 1, bits, 0xB, &key, 1, arg1) != 0) {
                return;
            }
            func_0011A518(bits, 0, 0x7F);
        }
    }
    if (open) {
        D_00167F3C[0]->f80(arg0->f474, start, idx + 1, bits, 0xB, &key, 1, arg1);
    }
}
