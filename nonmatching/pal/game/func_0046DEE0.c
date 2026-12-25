/* PAL near miss. MATCH, only with the code marked FAKEMATCH.
 * Check: python3 tools/check_func.py --version pal func_0046DEE0 nonmatching/pal/game/func_0046DEE0.c --diff */
#include "common.h"

typedef struct Object {
    u8 pad0[0x24];
    s32 f24;
    u8 pad28[0xD8];
} Object; /* 0x100 */

extern Object *D_002214F4; /* first object */
extern s32 D_002481E0[];   /* 0x1000 grid cells (list offset, entry count), then the lists of object indices */

/* Debug walk over the object grid: visits every object listed in every used cell. What was done about an
 * object without f24 is compiled out, so only the counting is left, as in func_0046DEA0. */
void func_0046DEE0(void) {
    s32 i;
    s32 cell;
    s32 count;
    s32 left;
    u16 *list;

    for (i = 0; i < 0x1000; i++) {
        cell = D_002481E0[i];
        if (cell != 0) {
            list = (u16 *)&D_002481E0[0x1000] + (cell & 0xFFFF) * 16;
            count = (cell >> 16) & 0xFF;
            if (count != 0) {
                left = count;
                do {
                    left--;
                    if (D_002214F4[*list++].f24 == 0) {
                        cell = list[left]; /* FAKEMATCH: a store that leaves no code, stands in for the compiled-out check */
                    }
                } while (left != 0);
            }
        }
    }
}
