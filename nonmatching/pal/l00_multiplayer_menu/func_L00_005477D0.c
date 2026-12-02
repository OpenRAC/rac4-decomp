/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
/* SIZE ours 548 / disc 556. Reduces a copied integer in place before shifting it into the result. Carry-loop scheduling and temporary allocation differ.
 * Reproduce with tools/check_func.py --version pal func_L00_005477D0.
 */
/* Reproduce with python3 tools/check_func.py --version pal func_L00_005477D0
 * nonmatching/pal/l00_multiplayer_menu/func_L00_005477D0.c --diff. */
/* The current stock PAL catalogue comparison reports SIZE ours 548 / disc 560. */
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

s32 func_L00_005477D0(PalBigInteger *out, const PalBigInteger *input, PalMontgomeryState *state, PalIntegerPool *pool)
{
    PalBigInteger *value = &pool->records[pool->used];
    PalBigInteger *modulus;
    s32 words;
    s32 required;
    s32 i;
    u64 *low;
    u64 *high;
    u64 *divisor;
    u64 carry = 0;
    u64 multiplier;

    if (func_L00_005388D0(value, input) == NULL) {
        return 0;
    }
    modulus = &state->modulus;
    words = modulus->count;
    if (state->wordCount == 0 || words == 0) {
        value->count = 0;
        return 1;
    }
    required = words + state->wordCount + 1;
    if ((value->capacity < required ? func_L00_005382C8(value, required) : value) == NULL) {
        return 0;
    }
    if ((out->capacity < required ? func_L00_005382C8(out, required) : out) == NULL) {
        return 0;
    }
    value->negative = input->negative ^ modulus->negative;
    low = value->words;
    high = low + words;
    divisor = modulus->words;
    for (i = value->count; i < required; i++) {
        value->words[i] = 0;
    }
    value->count = required;
    multiplier = state->multiplier;
    for (i = words; i > 0; --i) {
        u64 adjustment = func_L00_00539520(low, divisor, words, func_0012FE48(*low, multiplier));
        u64 sum = adjustment + carry;
        u64 next = *high + sum;
        carry = (sum < carry) + (next < sum);
        *high++ = next;
        low++;
    }
    *high = carry;
    func_L00_00538128(value);
    func_L00_00547A58(out, value, state->wordCount << 6);
    if (func_L00_00538C70(out, modulus) >= 0) {
        func_L00_005379F8(out, out, &state->modulus);
    }
    return 1;
}
