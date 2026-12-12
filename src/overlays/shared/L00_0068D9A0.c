/* cflags: -mno-split-addresses */
/*
 * SIZE ours 432 / disc 456. Packet pointer accesses and conditional display calls are scheduled differently.
 * Check: venv/Scripts/python.exe -B tools/check_func.py --version us func_L00_0068D9A0 nonmatching/shared/func_L00_0068D9A0.c --diff
 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x62];
    s8 f62;
    u8 pad63[4];
    u8 f67;
    u16 f68;
    u8 pad6A[0x22];
    u8 f8C;
} Type1;

Type1 *D_002202F8 = 0;
u8 D_00223102 = 0;
extern u8 D_00223101[], D_00223100[], D_00223103[], D_00223110[];
extern vu0_q D_0022C9C0[];
extern void *D_00223084;
extern u32 *D_00222EE0;

extern s32 func_0046D408(s32, s32);
extern void func_L00_0068CCE0(vu0_q, vu0_q *);
extern void func_L00_0068D170(void);
extern void func_L00_0068D478(void);
extern void func_L00_0068BEE0(s64 **, s32);
extern void func_004F8778(void *, s32, s32, s32, s32, s32, u32, s32);

/* Update the display effect and emit its optional overlay packet. */
void func_L00_0068D9A0(void) {
    Type1 *state;
    if (!func_0046D408(0x2022, 0x50)) {
        func_L00_0068CCE0(D_0022C9C0[0], D_0022C9C0 + 2);
        func_L00_0068D170();
        func_L00_0068D478();
    }
    state = D_002202F8;
    if (state->f62 >= 0) {
        u32 color = (D_00223102 << 16) | (D_00223101[0] << 8) | D_00223100[0];
        func_004F8778(D_00223084, 0x100, 0x100, state->f67 != 0,
                     0, D_00223103[0], color, -1);
    }
    if (D_00223110[0] && D_002202F8->f68) {
        s64 *start = (s64 *)(D_00222EE0 + 4);
        s64 *write = start;
        s32 i;
        u32 count;
        *write++ = 0x1000000000000008UL;
        *write++ = 0xE;
        for (i = 0; i < 2; ++i) {
            func_L00_0068BEE0(&write, i);
        }
        count = (u32)((u8 *)write - (u8 *)start) >> 4;
        D_00222EE0[0] = 0x10000000 | count;
        D_00222EE0[1] = 0;
        D_00222EE0[2] = 0;
        D_00222EE0[3] = 0x50000000 | count;
        D_00222EE0 += count * 4 + 4;
        func_004F8778(D_00223084, 0x100, 0xD0, D_002202F8->f8C != 0,
                     1, 0x80, 0x808080, 0xFFFF);
    }
}
