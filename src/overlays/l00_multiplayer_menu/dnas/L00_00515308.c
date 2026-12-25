/* cflags: @ee296 @eeas -O2 -G0 */
#include "common.h"
#include "dnas.h"

/* the library's driver: driver(block, k1, k2, k3) (include/dnas.h) */
extern void func_L00_004F9150(s32, s32, s32, u32);
extern u8 D_00498C48;
extern s32 func_L00_004F11E8(u8 *);

/* Reads the acknowledgement from data and checks the length; returns it, or -106 on a mismatch. */
s32 func_L00_00515308(u8 *data, s32 length) {
    u8 *cursor = data + func_L00_004F11E8(data);
    s32 n;

    if (D_00498C48) {
        DNAS_BEGIN(func_L00_00515308, 0, func_L00_004F9150);
        DNAS_END(func_L00_00515308, 0, func_L00_004F9150);
    }
    n = cursor - data;
    if (length != n) return -0x6A;
    return n;
}
