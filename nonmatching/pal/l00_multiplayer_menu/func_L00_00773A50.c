/* Not matching yet. BYTES 46/156 (26 words differ).
 * The mode and context registers are exchanged. The fallback branch and callee signature need review.
 * Reproduce with
 * python tools/check_func.py --version pal func_L00_00773A50 nonmatching/pal/l00_multiplayer_menu/func_L00_00773A50.c --diff
 */
#include "common.h"
#include "pal/global_002234A4.h"

typedef struct {
    u8 pad0[0x10];
    s32 x10;
    s32 x14;
} Ctx;

extern s32 D_00172818[];
extern s32 func_L00_00774290(u8 *);

/* Maps a profile code onto the menu result fields, or returns whether the code was 3. */
s32 func_L00_00773A50(u8 *st) {
    s32 code;
    s32 mapped;
    Ctx *c;
    s32 ok;

    code = D_00172818[0];
    ok = 1;
    c = D_002234A4;
    if (code == 5) {
        mapped = 0x3B;
    } else if (code == 2) {
        mapped = 0x3C;
    } else if (code == 4) {
        mapped = 0x3D;
    } else if (code == 6) {
        mapped = 0x3E;
    } else if (code == 7) {
        mapped = 0x33;
    } else {
        if (code == 3) {
            ok = 0;
        }
        goto done;
    }
    c->x10 = mapped;
    if (c->x14 == 0) {
        c->x14 = mapped;
    }
    func_L00_00774290(st);
    ok = 0;
done:
    return ok;
}
