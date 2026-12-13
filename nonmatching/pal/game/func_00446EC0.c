/* cflags: -fno-opt-stack */
/* PAL SCES_532.85 near miss. BYTES 5/228 (5 words differ).
 * First differing words at +0x10, +0x18, +0xC8, +0xD4.
 * Review frame layout and saved registers.
 * Reproduce with python3 tools/check_func.py --version pal func_00446EC0 nonmatching/pal/game/func_00446EC0.c --diff
 */
#include "common.h"

typedef struct {
    s32 values[8];
    s32 fields[10];
    s32 f48;
} Type1;

extern Type1 D_00235DD8[64];

void func_00446EC0(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h, const s32 *fields, s32 scale, u32 index) {
    s32 i;
    const s32 *src;
    s32 base;

    if (index >= 64)
        return;

    D_00235DD8[index].values[0] = a;
    D_00235DD8[index].values[1] = b;
    D_00235DD8[index].values[2] = c;
    D_00235DD8[index].values[3] = d;
    D_00235DD8[index].values[4] = e;
    D_00235DD8[index].values[5] = f;
    D_00235DD8[index].values[6] = g;
    D_00235DD8[index].values[7] = h;
    src = fields;
    for (i = 0; i < 10; i++)
        D_00235DD8[index].fields[i] = *src++;

    base = scale * 37;
    D_00235DD8[index].f48 = base + 200;
    if (b == 0 && c == 0)
        D_00235DD8[index].f48 = base + 1;
}
