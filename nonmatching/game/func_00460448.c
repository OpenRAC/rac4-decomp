/* Not matching yet: SIZE ours 72 / disc 80. The loop body is close, but entry uses a zero-test branch and different registers.
 * Check: venv/Scripts/python.exe -B tools/check_func.py --version us func_00460448 nonmatching/game/func_00460448.c --diff
 */
#include "common.h"

typedef struct {
    s32 key;
    s32 first, second, third;
} LookupEntry;

extern LookupEntry D_003D7EB8[];
s32 D_0021EF18 = 0;

/* Find the first nonzero matching entry in this column. */
s32 func_00460448(s32 key)
{
    s32 value = 0;
    s32 i = 0;
    s32 count = D_0021EF18;

    if (i < count) {
        const LookupEntry *entry = D_003D7EB8;
        do {
            if (entry->key == key) {
                value = entry->second;
            }
            ++entry;
            ++i;
            if (value) {
                break;
            }
        } while (i < count);
    }
    return value;
}
