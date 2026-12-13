/* cflags: @ee296 -Os -G0 -mno-split-addresses */
/* PAL SCES_532.85 near miss. SIZE ours 452 / disc 448. BYTES 26/452 including the unmatched tail.
 * First differing words at +0x1C, +0x190, +0x194, +0x198.
 * This version follows the void return of func_01F0C090. The outgoing frame is four bytes larger than expected.
 * Reproduce with python3 tools/check_func.py --version pal func_01EF9B50 nonmatching/pal/net/func_01EF9B50.c --diff
 */
#include "common.h"

extern s32 func_01EF3DF4(u8 *);
extern u8 D_0019D2C0[];
extern void func_01F0C090(char *, s32);
extern void func_01EFAB00(u8 *, u8 *);
extern u32 D_0016E62C;
extern void func_01EFACA0(u8 *, u8 *, s32);
extern void func_01EFA064(u8 *);
typedef s32 (*Query)(u8 *);
typedef void (*Draw)(u8 *, s32, s32, s32, s32, f32, f32, f32, f32, f32, s32, f32, f32, f32, s32, s32, s32);

s32 func_01EF9B50(u8 *arg0) {
    /* The 64-byte frame leaves one aligned slot before the saved registers at +0x20. */
    u8 scratch[4] __attribute__((aligned(16)));
    u8 *obj;
    s32 x, y, z, result;
    s32 *enabled;

    if (func_01EF3DF4(arg0)) {
        obj = **(u8 ***)(arg0 + 0x80);
        if (!obj)
            func_01F0C090(D_0019D2C0, 0x182);
        if (!*(s32 *)arg0 || !*(s32 *)(arg0 + 0xB4))
            func_01F0C090(D_0019D2C0, 0x183);
        if ((*(Query *)(*(u8 **)(arg0 + 0xB0) + 0x20))(arg0)) {
            y = *(s32 *)(arg0 + 0x130);
            x = *(s32 *)(arg0 + 0x134);
            z = *(s32 *)(arg0 + 0x138);
        } else {
            y = *(s32 *)(arg0 + 0x30);
            x = *(s32 *)(arg0 + 0x2C);
            z = *(s32 *)(arg0 + 0x12C);
        }
        (*(Draw *)(*(u8 **)obj + 0x48))(obj, *(s32 *)(arg0 + 4), x, y, z, *(f32 *)(arg0 + 0x18),
                                        *(f32 *)(arg0 + 0x1C), *(f32 *)(arg0 + 0x20), *(f32 *)(arg0 + 0x24),
                                        *(f32 *)(arg0 + 0x28), *(s32 *)(arg0 + 8), *(f32 *)(arg0 + 0x158),
                                        *(f32 *)(arg0 + 0x15C), *(f32 *)(arg0 + 0x160), *(s32 *)(arg0 + 0xA0),
                                        *(s32 *)(arg0 + 0x11C), *(s32 *)(arg0 + 0x120));
        func_01EFAB00(arg0, obj);
        if ((*(Query *)(*(u8 **)(arg0 + 0xB0) + 0x2C))(arg0)) {
            if (*(s32 *)(arg0 + 0x124)) {
                if (D_0016E62C % 30U == 0)
                    *(s32 *)(arg0 + 0x128) = !*(s32 *)(arg0 + 0x128);
                enabled = *(s32 **)(arg0 + 8);
                ++D_0016E62C;
                if (enabled)
                    func_01EFACA0(arg0, obj, *(s32 *)(arg0 + 0x128));
            } else if (*(s32 *)(arg0 + 8)) {
                func_01EFACA0(arg0, obj, 1);
            }
        }
        func_01EFA064(arg0);
    }
    result = *(s32 *)(arg0 + 0xD4);
    if (result < 0)
        func_01F0C090(D_0019D2C0, 0x1C8);
    return result;
}
