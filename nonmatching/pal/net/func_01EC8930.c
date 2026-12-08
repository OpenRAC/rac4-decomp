/* cflags: @ee32-040921 -O2 -G0 */
/* PAL SCES_532.85 near draft.
 * SIZE ours 352 / disc 372.
 * Keeps one division, the 0x50-byte frame and the three consumed inputs to 01EC78E8. The
 * shorter size remains due to division and branch scheduling. The dispatcher must guarantee
 * two readable bytes and four when the length is greater than two. The 01EC78C8 declaration
 * and diagnostic data placement need reconciliation.
 * Relocation bindings and private interfaces still require independent verification.
 * Reproduce: python3 tools/check_func.py --version pal func_01EC8930 nonmatching/pal/net/func_01EC8930.c --diff
 */
#include "common.h"

typedef struct {
    s32 f0;
    u32 f4;
    s32 f8;
    u8 pad0C[0x64];
    u32 f70;
    u32 f74;
    u8 pad78[0x24];
    s32 f9C;
    s32 fA0;
    s32 (*fA4)(s32, s32, s32, s32, s32);
} Type1;

extern char D_00197BB8[];
extern void func_0011D6C8(s32 arg0);
extern s32 func_01EA9850(u8 *arg0, u16 *arg1);
extern s32 func_01EC78E8(u32 arg0, u8 arg1, u8 arg2);
extern s32 func_01EC51F8(u32 arg0);
extern s32 func_01EC78C8(s32 arg0);
extern s32 func_01EC52E0(s32 arg0);
extern s32 func_01EC5328(Type1 *arg0);

/* Processes the session version record and selects the next state. */
s32 func_01EC8930(Type1 *arg0, s32 arg1, u8 *arg2, u32 arg3)
{
    u16 next;
    u16 value;
    u8 major;
    u32 minor;
    u32 radix = 100;
    u8 *cursor = arg2 + 2;
    s32 result;

    func_01EA9850(arg2, &value);
    major = value / radix;
    minor = value % radix;
    result = (u8)func_01EC78E8(arg0->f4, major, minor);
    if (result == 0) {
        arg0->f8 = 11;
        if (arg0->fA4 != NULL) {
            u32 id = arg0->f0;
            arg0->fA4(arg0->fA0, 0, 0, 0, 3);
            if (func_01EC51F8(id) == 0)
                return 0xCB23;
        }
        return 0;
    }
    arg0->f70 = major * radix + minor;
    if (arg3 >= 3) {
        func_01EA9850(cursor, &next);
        arg0->f74 = next;
    }
    if (func_01EC78C8(arg0->f0) != 0) {
        if (arg0->f74 == 1) {
            result = func_01EC52E0(arg0->f9C);
            if (result != 0)
                return result;
            arg0->f8 = 3;
        } else {
            func_0011D6C8((s32)D_00197BB8);
            return 0xCB33;
        }
    } else {
        result = func_01EC5328(arg0);
        if (result != 0)
            return result;
        arg0->f8 = 4;
    }
    return 0;
}
