/*
 * PAL SCES_532.85 near miss. This file is outside the build.
 *
 * Stock verdict: BYTES 248/364 (76 words differ).
 *
 * Stopped at 8 checks. p8.c is the best valid candidate, BYTES 248/364 (76 words differ).
 * Level_01 is the comparison placement and the catalogue lists 13 overlay placements. p1
 * through p7 used the wrong record-state offset (absolute 0x98 instead of 0x94), so their byte
 * distances are not usable. p8's nested view corrects the position-relative offset to 0x64,
 * retains the 0xA0 record stride, and matches the existing caller declaration with Moby *.
 *
 * Separating the position/entry views recovers the resident saved position pointer, but
 * current output loads arguments and advances the record pointer before the 0x54 branch.
 * Retail advances the position pointer in the annulled delay slots of the two skip branches
 * and advances the record pointer at the loop backedge. Initial base and the saved-register
 * order mismatch at 0x08-0x34. The random-range calls have the expected scalar float
 * signature. The last effect argument group passes color 0x10003F00, a packed value in the
 * integer color register, with texture 0xB and style 1. A C traversal naturally keeping the
 * nested position pointer live and updating it on each skip edge could recover the branch
 * shape and align the effect instructions.
 *
 * Reproduce from the clone root:
 * python3 tools/check_func.py --version pal func_L01_003ECAA8 nonmatching/pal/shared/func_L01_003ECAA8.c --diff
 */
#include "common.h"

typedef struct Moby Moby;

typedef struct {
    f32 f0[4];
    u8 f10[0x4C];
    Moby *f5C;
    u8 f60[4];
    s32 f64;
    u8 f68[8];
} Type2;

typedef struct {
    u8 f0[0x30];
    Type2 f30;
} Type1;

extern Type1 D_L01_00394490[];
extern void func_L01_003ECC18(Moby *, Type1 *);
extern f32 func_004725D8(f32, f32);
extern void func_004536B8(const f32 *, s32, u32, s32, f32, f32, f32);

/* Draws three randomly sized effects at initialized records for this object. */
void func_L01_003ECAA8(Moby *arg0)
{
    Type1 *entry = D_L01_00394490;
    s32 i;
    for (i = 2; i >= 0; --i, ++entry) {
        Type2 *position = &entry->f30;
        if (position->f5C == arg0) {
            func_L01_003ECC18(arg0, entry);
            if (position->f64 == 0) {
                func_004536B8(position->f0, 0x31, 0x3F007F00U, 1, func_004725D8(0.125f, 0.25f) * 5.0f, 1.25f, 0.0f);
                func_004536B8(position->f0, 0x31, 0x5F7F7F7FU, 1, func_004725D8(0.0625f, 0.125f) * 5.0f, 1.24f, 0.0f);
                func_004536B8(position->f0, 0xB, 0x10003F00U, 1, func_004725D8(0.15f, 0.35f) * 5.0f, 1.23f, 0.0f);
            }
        }
    }
}
