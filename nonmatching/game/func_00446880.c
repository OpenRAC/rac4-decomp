/* cflags: -fno-opt-stack */
/* SIZE ours 148 / disc 228.
 * The compiler reuses one indexed entry pointer and removes the saved registers, while retail forms several entry addresses and recomputes the final one.
 * venv/Scripts/python.exe -B tools/check_func.py --version us func_00446880 nonmatching/game/func_00446880.c --diff
 */
#include "common.h"

typedef struct {
    s32 values[8];
    s32 fields[10];
    s32 f48;
} Type1;

extern Type1 D_00235CD8[64];

void func_00446880(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g,
                   s32 h, const s32 *fields, s32 scale, u32 index)
{
    s32 i;
    Type1 *entry;
    s32 base;

    if (index >= 64)
        return;

    entry = &D_00235CD8[index];
    entry->values[0] = a;
    entry->values[1] = b;
    entry->values[2] = c;
    entry->values[3] = d;
    entry->values[4] = e;
    entry->values[5] = f;
    entry->values[6] = g;
    entry->values[7] = h;
    for (i = 0; i < 10; i++)
        entry->fields[i] = *fields++;

    base = scale * 45;
    entry->f48 = base + 240;
    if (b == 0 && c == 0)
        entry->f48 = base + 1;
}
