/* cflags: @ee32-040921 -O2 -G0 */
/*
 * December PAL wave update. The existing draft and verdict are retained.
 *
 * Best retained candidate nonmatching/pal/net/func_01EC6650.c, BYTES 12/212. The only retail
 * differences are the ordering of a1, sltu, and a0 at +0x60..+0x68. p1 attempts explicit
 * cursor advance and changes saved-register assignment (+0x8 onwards), yielding BYTES 68/212.
 * p2 uses a subtraction range test, yielding BYTES 16/212 with a different guard at
 * +0x5C..+0x6C. Retain the prior 3/3 relocation proof. The first helper's ABI still needs
 * repair in 01EA8C68's definition and callback declaration before adopting. A source change
 * preserving the original limit comparison while postponing a0 would unblock the scheduling
 * wall.
 *
 * Reproduce from the clone root:
 * python3 tools/check_func.py --version pal func_01EC6650__pal nonmatching/pal/net/func_01EC6650.c --diff
 */
/*
 * PAL near match. Stock verdict: BYTES 12/212 (3 words differ).
 * Positional PAL relocation audit: 3/3 references agree in both carriers.
 * The input pointer advances at a different point around +0x60..+0x68.
 * The header input must contain the advertised bytes. The first helper is called once 16 bytes
 * are available, and the 16-bit field is read once 18 are available, in the PAL order.
 * PAL 01EA8C68 forwards both registers to its callback. Its legacy C definition declares void
 * parameters and still needs an ABI-compatible contract.
 * From the clone root:
 * python tools/check_func.py --version pal func_01EC6650__pal nonmatching/pal/net/func_01EC6650.c --diff
 */
#include "common.h"

extern s32 func_01EA8C68(u8 *arg0, u8 *arg1);
extern s32 func_01EA9850(u8 *arg0, u16 *arg1);
extern s32 func_01EC54F8(u8 *arg0, u8 *arg1);

s32 func_01EC6650__pal(u8 *arg0, s32 arg1, u8 *arg2, u32 arg3)
{
    s32 temp_s2;
    s32 temp_v0;
    u8 *temp_s4;
    u16 var;
    u32 lim;

    temp_s2 = *(s32 *)(arg0 + 4);
    if (temp_s2 != 1)
        return 0xCB20;
    temp_s4 = *(u8 **)(arg0 + 0x98);
    if (temp_s4 == 0)
        return 3;
    if (arg3 < 0x10)
        return 0xCB20;
    func_01EA8C68(temp_s4 + 0x10, arg2);
    lim = 0x11;
    if (arg3 <= lim)
        return 0xCB20;
    func_01EA9850(arg2 + 0x10, &var);
    *(s32 *)(temp_s4 + 0x18) = var;
    if (var == 0)
        return 0xCB20;
    *(s32 *)(temp_s4 + 4) = temp_s2;
    temp_v0 = func_01EC54F8(arg0, temp_s4);
    if (temp_v0 != 0)
        return temp_v0;
    *(s32 *)(arg0 + 8) = 6;
    return 0;
}
