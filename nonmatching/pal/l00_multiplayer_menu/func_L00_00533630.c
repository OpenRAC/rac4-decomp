/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
/* SIZE 196/204. Folds uppercase ASCII before searching the operation list. The candidate needs a different branch and register schedule in the byte loop.
 * Reproduce with tools/check_func.py --version pal func_L00_00533630 on this file. */
/* Reproduce with python3 tools/check_func.py --version pal func_L00_00533630
 * nonmatching/pal/l00_multiplayer_menu/func_L00_00533630.c --diff. */
#include "common.h"

typedef struct {
    const s8 *name;
} PalNamedOperation;

extern s32 func_L00_00533988(const s8 *, const s8 *);

s32 func_L00_00533630(const PalNamedOperation **out, const PalNamedOperation **ops, const u8 *name)
{
    s8 lower[0x30];
    u32 i = 0;

    for (; name[i] != 0; ++i) {
        u8 c = name[i];
        if ((u8)(c - 'A') <= 'Z' - 'A') {
            c += 'a' - 'A';
        }
        lower[i] = c;
    }
    lower[i] = 0;

    for (; *ops != NULL; ++ops) {
        s32 result = func_L00_00533988((*ops)->name, lower);
        if (result == 0) {
            *out = *ops;
            return result;
        }
    }
    return 0x217;
}

/* December 8 PAL follow-up.
 * SIZE ours 196 / disc 204.
 * The alternate conditional fold yielded BYTES 121/204 and changed the frame, range test and
 * compare schedule. The simpler retained size miss is preferred. Prove that the three producer
 * pointers each terminate within 47 bytes for the 48-byte stack buffer.
 */

/* Reproduce: python3 tools/check_func.py --version pal func_L00_00533630 nonmatching/pal/l00_multiplayer_menu/func_L00_00533630.c --diff */
