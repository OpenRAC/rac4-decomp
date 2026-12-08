/* cflags: -O2 -G0 -fno-opt-stack */
/* PAL SCES_532.85 near miss. BYTES 4/80 (4 words differ).
 * The saved argument and return address use exchanged stack slots in the
 * prologue and epilogue. The score holds in all 13 PAL placements.
 *
 * The call to func_L01_003E7AA8 resolves in all copies. For the callback
 * stored at object +0xA8, compare the HI16/LO16 reference at function
 * offsets +0x24 and +0x2C with the func_L01_003EA5F0 row of
 * config/pal/functions.tsv. In every level the callback is at the
 * wrapper's address plus 0x50 and agrees with that row.
 *
 * The stock PAL checker resolves these function-address HI16/LO16 pairs
 * through its numeric or data-symbol lookup. It accepts both references
 * for level 01 and reports the 12 shifted callback addresses. Supplying
 * the per-level callback destinations to PalChecker.data_places under
 * (level_NN, func_L01_003EA5F0) resolves 26/26 references in the
 * object produced by the command below.
 *
 * Reproduce the byte comparison from the clone root with
 * python3 tools/check_func.py --version pal func_L01_003EA5A0 nonmatching/pal/shared/func_L01_003EA5A0.c --diff
 */
#include "common.h"

typedef struct {
    u8 pad[0x44];
    s32 f44;
} Type1;
typedef struct Type2 Type2;
struct Type2 {
    u8 pad[0xA8];
    void (*fA8)(Type2 *);
    Type1 *fAC;
};
extern Type2 *func_L01_003E7AA8(const void *, const void *, s32, void *, const void *, s32, s32, s32, s32);
extern void func_L01_003EA5F0(Type2 *);

Type2 *func_L01_003EA5A0(const void *a, const void *b, s32 c, void *d, const void *e, s32 f, s32 g, s32 h, s32 i)
{
    Type2 *object = func_L01_003E7AA8(a, b, c, d, e, 1, g, h, i);
    if (object == NULL) {
        return NULL;
    }
    {
        Type1 *data = object->fAC;
        object->fA8 = func_L01_003EA5F0;
        data->f44 = i;
    }
    return object;
}
