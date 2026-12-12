#include "common.h"

extern void *func_L00_005DEBD0(s32, s32, s32);
extern void func_L00_0061F798(s32, s32);
extern void func_L01_005241D8(s32);
extern s32 func_L01_00584068();
extern s32 func_L01_005864C8(void);
extern s32 D_0021DE10;
extern u8 D_1F87F0[];
s32 D_0021EBD8 = 0;
extern s32 D_0021E824;
extern s32 D_0021E828;
extern u8 *D_00222D14;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
} Type1;

typedef struct {
    s32 f0;
    s32 (*f4)(u8 *);
} Type2;

/* Dispatches the selected action when the current entry permits it. */
s32 func_L01_00586540(void) {
    Type1 *p;
    Type2 *q;
    Type2 *r;
    Type2 *r2;
    s32 i;
    u8 *o;
    u8 *s;
    s32 slot;
    s32 flags = D_1F87F0[D_0021EBD8 * 12 + ((D_0021DE10 - 1) % 20) * 0x304 + 8];

    if ((flags >> 2) & 1) return 0;
    if ((D_0021DE10 == 1 || D_0021DE10 == 0x15) && D_0021EBD8 == 1) return 0;
    slot = D_0021EBD8;
    p = (Type1 *)func_L01_00584068(slot);
    if (p == 0) goto L00586734;
    i = p->f4;
    if (i != -1) {
        if (D_0021E824 == 0 && (u32)D_0021E828 < 2 && func_L01_005864C8()) {
            func_L00_0061F798(0, 3);
        }
        func_L01_005241D8(i);
        return 1;
    }
    {
        s32 j = p->f8;
        if (j == i) goto L00586734;
        o = D_00222D14 + j * 0x100;
    }
    q = func_L00_005DEBD0(*(s16 *)(o + 0xBC), 0x13, 0xC);
    r = func_L00_005DEBD0(*(s16 *)(o + 0xBC), 0x14, 8);
    if (q == 0) goto L00586734;
    if (q->f4 == 0) return 0;
    if (r == 0) return 0;
    if (r->f4 == 0) return 0;
    if (r->f4(o) != 0) return 0;
    r2 = 0;
    if (*(s16 *)(o + 0xBC) == 0xF6E) {
        r2 = func_L00_005DEBD0(0xF6E, 0, 8);
    }
    s = *(u8 **)(o + 0xAC);
    if (r2 != 0 && r2->f4 != 0 && !r2->f4(o)) return 0;
    if (D_0021E824 == 0 && (u32)D_0021E828 < 2 && *(s32 *)(s + 0x6C) != 0xA0 && func_L01_005864C8()) {
        func_L00_0061F798(0, 3);
    }
    q->f4(o);
    return 1;
L00586734:
    return 0;
}
