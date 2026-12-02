#include "common.h"

typedef int u128 __attribute__((mode(TI)));
typedef struct {
    u128 d[0x5C];
} Type1;
extern void func_005D72F8(s32, s32);
extern void func_L00_005BCAE0(void *, s32, s32);
extern void func_L00_006068B0();
extern s32 D_0021DE10;
extern s32 D_0021DDB4;
extern s32 D_0021E814;
extern s32 D_0021EBD8;
extern s32 D_1711D0[];
extern u8 *D_222D14;
extern u8 *D_222D2C;
extern u8 *D_3660F8[];
extern Type1 D_397320[];

// Rebinds the object pool entries of type 0x2120 to a fresh 0x5C0-byte block copied from their owner's buffer.
void func_L01_00456190(void) {
    u8 *p;
    u8 *s0;
    u8 *o;
    u8 *rec;
    u8 *buf;
    s32 i;
    s32 st;

    st = D_0021DE10;
    if (st == 1 || st == 0x15) {
        if (D_0021EBD8 == 8 || D_0021DDB4 == 2 || D_0021DDB4 == 1 || D_0021E814 == 2 || D_0021E814 == 1) {
            for (p = D_222D14; p < D_222D2C; p += 0x100) {
                if (*(s16 *)(p + 0xBC) != 0x2120) {
                    continue;
                }
                s0 = *(u8 **)(p + 0xAC);
                if (*(s32 *)(s0 + 0x48) == 0 || *(s32 *)(s0 + 0x4C) != 0 || p[0x20] >= 0xE) {
                    continue;
                }
                func_L00_006068B0(*(void **)(*(u8 **)(s0 + 0x48) + 0x2F00));
                func_L00_005BCAE0(*(u8 **)(*(u8 **)(s0 + 0x48) + 0x2F00) + 0x354, 0, 0x1C);
                *(u128 *)(*(u8 **)(s0 + 0x48) + 0x120) = 0;
                i = 0;
                o = D_3660F8[0];
                do {
                    if (o != 0) {
                        *(s16 *)(o + 0x3BA) = 0x1E;
                        func_005D72F8(*(s32 *)(o + 0x2F10), 0x1E);
                    }
                    i++;
                    o = D_3660F8[i];
                } while (i < 10);
                buf = *(u8 **)(*(u8 **)(s0 + 0x48) + 0x2F00);
                *(u8 **)(s0 + 0x4C) = buf;
                D_397320[s0[0x3C]] = *(Type1 *)buf;
                *(Type1 **)(*(u8 **)(s0 + 0x48) + 0x2F00) = &D_397320[s0[0x3C]];
                rec = *(u8 **)(s0 + 0x48);
                s0[0x3E] = *(u8 *)&D_1711D0[*(s32 *)(rec + 0x2F10)];
                if (D_1711D0[*(s32 *)(rec + 0x2F10)] == 0) {
                    D_1711D0[*(s32 *)(rec + 0x2F10)] = 1;
                }
            }
        }
    }
}
