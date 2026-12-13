/* cflags: -fno-opt-stack */
/* PAL SCES_532.85 near miss. BYTES 20/364 (20 words differ).
 * First differing words at +0x4, +0xC, +0x10, +0x18.
 * Review frame layout and saved registers.
 * Reproduce with python3 tools/check_func.py --version pal func_L01_00434378 nonmatching/pal/shared/func_L01_00434378.c --diff
 */
#include "vu0.h"

extern void func_00453E20(u8 *, s32, s32);
extern u8 *func_0046C1F0(s32 arg0, s32 arg1);
extern void func_0047C2F0(void *, void *);
extern s32 func_L01_004340D0(u8 *arg0, u8 *arg1, s32 arg2);
extern void func_L01_004342B0(u8 *, s32, s32, s32, vu0_q *, u8 *, u8 *);

u8 *func_L01_00434378(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8) {
    vu0_q buf;
    u8 *obj;
    u8 *data;
    s32 size;

    size = (arg3 << 7) + 0x100;
    obj = func_0046C1F0(0x2018, size);
    if (obj != 0) {
        data = *(u8 **)(obj + 0xAC);
        func_0047C2F0(obj, 0);
        func_00453E20(data, 0, size);
        *(s16 *)(data + 0) = arg2;
        data[4] = arg3;
        data[5] = 1;
        *(s32 *)(data + 0x1C) = arg8;
        data[6] = 1;
        if (arg4 != 0) {
            data[7] = 0;
            data[8] = 0;
            data[9] = 0;
            data[10] = 0;
            data[11] = 0;
        } else {
            data[7] = 1;
            data[10] = 2;
            data[11] = 6;
            data[8] = 0;
            data[9] = 0;
        }
        func_L01_004340D0(obj, data, arg5);
        func_L01_004342B0(data + 0x40, arg6, arg0, 0, &buf, data + 0x20, data + 0x14);
        *(vu0_q *)(obj + 0x10) = buf;
        func_L01_004342B0(data + 0x40, arg7, arg1, 1, &buf, data + 0x30, data + 0x18);
    }
    return obj;
}
