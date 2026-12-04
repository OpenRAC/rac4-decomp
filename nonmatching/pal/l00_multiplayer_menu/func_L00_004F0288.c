/* cflags: @ee296 -O2 -G0 */
/* PAL SCES_532.85. BYTES 12/152 (5 words). Split-address register, branch-likely instruction and status-store scheduling differ.
 * Reproduce with python3 tools/check_func.py --version pal func_L00_004F0288 nonmatching/pal/l00_multiplayer_menu/func_L00_004F0288.c --diff
 */
#include "common.h"

extern char *func_0011AFC8(char *, char *, s32);
extern s32 D_004885AC[];
extern u8 D_004885B0[];
extern u8 D_004887B4[];

s32 func_L00_004F0288(s32 mode, char *name, u16 value)
{
    u8 *state;
    s8 last;

    if (name == NULL || value == 0) {
        return -11;
    }
    if (D_004885AC[0] == 0) {
        return -8;
    }
    if (mode == 1) {
        state = D_004887B4;
        func_0011AFC8(state, name, 0x200);
        state -= 0x204;
        last = ((s8 *)state)[0x403];
        *(u16 *)(state + 0x408) = value;
        if (last != 0) {
            return -5;
        }
        *(s32 *)(state + 0x404) = mode;
    } else {
        *(s32 *)(D_004885B0 + 0x404) = 0;
    }
    return 0;
}
