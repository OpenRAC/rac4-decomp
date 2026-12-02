/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
/* SIZE ours 488 / disc 516. Uses two entries from the temporary pool, multiplies or squares the input and reduces the product. Register allocation and failure exits differ.
 * Reproduce with tools/check_func.py --version pal func_L00_005475C8.
 */
/* Reproduce with python3 tools/check_func.py --version pal func_L00_005475C8
 * nonmatching/pal/l00_multiplayer_menu/func_L00_005475C8.c --diff. */
/* The current stock PAL catalogue comparison reports SIZE ours 488 / disc 520. */
#include "common.h"

typedef struct {
    u64 *words;
    s32 count;
    s32 capacity;
    s32 negative;
    s32 flags;
} PalBigInteger;

typedef struct {
    u8 pad00[8];
    s32 wordCount;
    u8 pad0C[0x14];
    PalBigInteger modulus;
    u8 pad34[0x14];
    u64 multiplier;
} PalMontgomeryState;

typedef struct {
    s32 used;
    PalBigInteger records[1];
} PalIntegerPool;

extern PalBigInteger *func_L00_005382C8(PalBigInteger *, s32);
extern PalBigInteger *func_L00_005388D0(PalBigInteger *, const PalBigInteger *);
extern void func_L00_00538128(PalBigInteger *);
extern void func_L00_00547D68(u64 *, const u64 *, s32, u64 *);
extern void func_L00_00538F08(u64 *, const u64 *, s32, const u64 *, s32);
extern void func_L00_00547CF0(u64 *, u64 *, u64 *, s32, u64);
extern u64 func_0012FE48(u64, u64);
extern u64 func_L00_00539520(u64 *, const u64 *, s32, u64);
extern void func_L00_00547A58(PalBigInteger *, PalBigInteger *, s32);
extern s32 func_L00_00538C70(const PalBigInteger *, const PalBigInteger *);
extern void func_L00_005379F8(PalBigInteger *, const PalBigInteger *, const PalBigInteger *);

s32 func_L00_005475C8(PalBigInteger *out, const PalBigInteger *left, const PalBigInteger *right, PalMontgomeryState *state, PalIntegerPool *pool)
{
    s32 words = state->wordCount;
    s32 size = words * 2;
    s32 i;
    s32 success = 0;
    PalBigInteger *product = &pool->records[pool->used];
    PalBigInteger *scratch = &pool->records[pool->used + 1];

    pool->used += 2;
    if ((product->capacity < size ? func_L00_005382C8(product, size) : product) == NULL) {
        goto done;
    }
    if ((out->capacity < size ? func_L00_005382C8(out, size) : out) == NULL) {
        goto done;
    }
    if (left == right) {
        if ((scratch->capacity < size ? func_L00_005382C8(scratch, size) : scratch) == NULL) {
            goto done;
        }
        func_L00_00547D68(product->words, left->words, left->count, scratch->words);
    } else {
        func_L00_00538F08(product->words, left->words, left->count, right->words, right->count);
    }
    for (i = left->count + right->count; i < size; i++) {
        product->words[i] = 0;
    }
    product->count = size;
    product->negative = 0;
    success = 1;
    func_L00_00547CF0(out->words, product->words, state->modulus.words, words, state->multiplier);
    out->negative = 0;
    out->count = words;
    func_L00_00538128(out);

done:
    pool->used -= 2;
    return success;
}
