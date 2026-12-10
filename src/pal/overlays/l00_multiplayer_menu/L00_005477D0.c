/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"

/* Reference: OpenRAC/rac3-decomp d66fd792, func_L39_0050B4C0. */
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

extern PalBigInteger *func_L00_005387C8(PalBigInteger *, s32);
extern PalBigInteger *func_L00_005388D0(PalBigInteger *, const PalBigInteger *);
extern void func_L00_00538628(PalBigInteger *);
extern u64 func_0012FE48(u64, u64);
extern u64 func_L00_00539A20(u64 *, const u64 *, s32, u64);
extern s32 func_L00_00547A58(PalBigInteger *, PalBigInteger *, s32);
extern s32 func_L00_00538C70(const PalBigInteger *, const PalBigInteger *);
extern s32 func_L00_00537EF8(PalBigInteger *, const PalBigInteger *, const PalBigInteger *);

s32 func_L00_005477D0(PalBigInteger *out, const PalBigInteger *input, PalMontgomeryState *state, PalIntegerPool *pool)
{
    PalBigInteger *modulus, *value;
    u64 *divisor, *low, *high, multiplier, sum, carry;
    s32 shiftWords, words, required, i;
    s32 result = 0;

    value = &pool->records[pool->used];
    if (!func_L00_005388D0(value, input)) {
        goto finish;
    }
    modulus = &state->modulus;
    shiftWords = state->wordCount;
    words = modulus->count;
    if (shiftWords == 0 || words == 0) {
        value->count = 0;
        return 1;
    }
    required = words + shiftWords + 1;
    if ((required <= value->capacity ? value : func_L00_005387C8(value, required)) == NULL) {
        goto finish;
    }
    if ((required <= out->capacity ? out : func_L00_005387C8(out, required)) == NULL) {
        goto finish;
    }
    value->negative = input->negative ^ modulus->negative;
    divisor = modulus->words;
    low = value->words;
    high = &value->words[words];
    for (i = value->count; i < required; i++) {
        value->words[i] = 0;
    }
    value->count = required;

    carry = 0;
    multiplier = state->multiplier;
    for (i = 0; i < words; i++) {
        sum = func_L00_00539A20(low, divisor, words, func_0012FE48(low[0], multiplier));
        low++;
        sum += carry;
        carry = sum < carry;
        *high += sum;
        carry += *high < sum;
        high++;
    }
    *high = carry;
    func_L00_00538628(value);
    func_L00_00547A58(out, value, state->wordCount * 64);
    if (func_L00_00538C70(out, &state->modulus) >= 0) {
        func_L00_00537EF8(out, out, &state->modulus);
    }
    result = 1;

finish:
    return result;
}
