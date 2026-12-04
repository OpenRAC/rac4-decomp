/* PAL SCES_532.85 near miss.
 * BYTES 1/88. At offset 0x28, addu uses the scaled index as rs instead of the table base. The two operand orders compile identically.
 * Reproduce: python3 tools/check_func.py --version pal func_004CBF90 nonmatching/pal/game/func_004CBF90.c --diff
 */
#include "common.h"

extern void func_004CB038(s32, s32);
extern s32 D_0030E9DC[];
extern u8 D_001719C8[];
extern s32 D_0021FACC;

void func_004CBF90(s32 arg0) {
    u8 *base;
    s32 scaled;

    if (arg0 != 0) {
        base = D_001719C8;
        scaled = D_0030E9DC[0];
        scaled <<= 5;
        base += scaled;
        D_0021FACC = *(s32 *)(base + 0x4C);
        func_004CB038(2, 0);
        return;
    }
    func_004CB038(1, 0);
}
