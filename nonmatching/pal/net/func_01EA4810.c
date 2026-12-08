/* cflags: @ee296 -O2 -G0 */
/*
 * PAL near match. SIZE ours 152 / disc 148.
 *
 * An extra move transfers the selected result from the argument register into the return register.
 * 1/1 checked references match at their offsets; 0 displacement or address-pair differences.
 *
 * Reproduce from the clone root after copying this file:
 * python tools/check_func.py --version pal func_01EA4810 nonmatching/pal/net/func_01EA4810.c --diff
 */
#include "common.h"

extern s32 func_01EA0668(u32 size);

/* Returns or allocates an indexed entry in the supplied table. */
s32 func_01EA4810(s32 *table, u32 index, s32 *out)
{
    s32 result = 0x17;
    s32 *slot;

    if (out != NULL) {
        *out = 0;
        if (index < 256) {
            result = 0xA;
            if (table != NULL) {
                slot = &table[index];
                if (*slot == 0) {
                    s32 entry = func_01EA0668(0x2C);
                    result = 0x16;
                    *slot = entry;
                    if (entry == 0) {
                        return result;
                    }
                }
                result = 0;
                *out = table[index];
            }
        }
    }
    return result;
}
