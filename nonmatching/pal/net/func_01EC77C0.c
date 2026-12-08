/* cflags: @ee32-040921 -O2 -G0 */
/* PAL SCES_532.85 near draft.
 * BYTES 13/184 (11 words differ).
 * The saved buffer and output registers are exchanged, and the packed pair loads are reversed.
 * The caller must provide a writable output slot and an input satisfying the advertised
 * extent. The pack layout and callee declarations still need reconciliation.
 * Relocation bindings and private interfaces still require independent verification.
 * Reproduce: python3 tools/check_func.py --version pal func_01EC77C0 nonmatching/pal/net/func_01EC77C0.c --diff
 */
#include "common.h"

typedef struct {
    s32 f0;
    s32 f4;
} Type1;

typedef struct {
    s32 f0;
    u8 pad04[0xC];
    Type1 f10 __attribute__((packed));
    s32 f18;
    u8 *f1C;
} Type2;

extern s32 func_01EA7740(u8 *arg0, s32 arg1, s32 arg2, s32 *arg3);
extern s32 func_01EA7830(u8 *arg0, Type1 arg1, s32 arg2, s32 arg3, s32 arg4, s32 *arg5);
extern u32 func_01EC76F8(u8 *arg0, u32 arg1, u32 arg2);

/* Dispatches the buffer according to the connection kind. */
s32 func_01EC77C0(Type2 *arg0, s32 arg1, u32 arg2, s32 *arg3)
{
    s32 result;
    u32 count;

    *arg3 = 0;
    if (arg0->f0 == 0) {
        count = arg2 > 0x1000 ? 0x1000 : arg2;
        result = func_01EA7740(arg0->f1C, arg1, count, arg3);
        goto checked;
    }
    if (arg0->f0 != 1)
        return 4;

    count = func_01EC76F8((u8 *)arg1, arg2, 0x248);
    if (count != 0) {
        result = func_01EA7830(arg0->f1C, arg0->f10, arg0->f18, arg1, count, arg3);
        goto checked;
    }
    goto zero;

checked:
    if (result != 0)
        return result;
zero:
    return 0;
}
