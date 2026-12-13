/* cflags: -fno-opt-stack */
/* PAL SCES_532.85 near miss. BYTES 20/400 (20 words differ).
 * First differing words at +0x4, +0x8, +0x10, +0x18.
 * Review frame layout and saved registers.
 * Reproduce with python3 tools/check_func.py --version pal func_L01_004294C8 nonmatching/pal/shared/func_L01_004294C8.c --diff
 */
#include "common.h"
typedef int Q128 __attribute__((mode(TI)));

extern u8 *func_0046C1F0(s32 arg0, s32 arg1);
extern void func_00470FD0(void *);
extern s32 func_004E2EF0(s32, s32, void *);

u8 *func_L01_004294C8(u8 *obj, Q128 *pos, Q128 *rot, u8 flag, s32 e, s32 f, s32 g, s32 h, s32 i, s32 j) {
    u8 *m;
    u8 *st;

    m = func_0046C1F0(0x1B10, 0x80);
    if (m != 0) {
        if (flag) {
            func_004E2EF0(0, 0, m);
        } else {
            func_004E2EF0(1, 0, m);
        }
        *(s32 *)(obj + 0x98) = 0;
        *(u16 *)(obj + 0x34) = (*(u16 *)(obj + 0x34) & 0xEFFF) | 0x42;
        m[0x30] = 0xFF;
        *(u8 **)(m + 0xB8) = obj;
        *(s16 *)(m + 0x32) = 0;
        m[0x31] = 0;
        st = *(u8 **)(m + 0xAC);
        *(Q128 *)(m + 0x10) = *(Q128 *)(obj + 0x10);
        st[0x2E] = e;
        st[0x2F] = f;
        *(s16 *)(st + 0x2C) = h;
        *(s32 *)(st + 0x20) = i;
        *(s32 *)(st + 0x24) = j;
        if (flag) {
            st[0x30] = 1;
        }
        if (*(u16 *)(obj + 0x34) & 1) {
            obj[0x23] = 0;
            *(u16 *)(obj + 0x34) &= 0xFFFE;
            *(s16 *)(st + 0x2A) = *(s16 *)(st + 0x2C);
            *(Q128 *)(obj + 0x10) = *pos;
            *(Q128 *)(obj + 0xF0) = *rot;
            *(s16 *)(st + 0x28) = 1;
        } else {
            *(s16 *)(st + 0x2A) = g;
            *(Q128 *)st = *pos;
            *(Q128 *)(st + 0x10) = *rot;
            *(s16 *)(st + 0x28) = 0;
        }
        func_00470FD0(obj);
    } else {
        *(Q128 *)(obj + 0x10) = *pos;
        *(Q128 *)(obj + 0xF0) = *rot;
    }
    return m;
}
