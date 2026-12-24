/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"

typedef struct {
    u64 *words;
    s32 count;
    s32 capacity;
    s32 negative;
    s32 flags;
} BigInteger;

typedef struct {
    u8 pad00[8];
    s32 wordCount;
    u8 pad0C[0x14];
    BigInteger modulus;
    u8 pad34[0x14];
    u64 multiplier;
} MontgomeryState;

typedef struct {
    s32 used;
    BigInteger records[1];
} IntegerPool;

extern BigInteger *func_L00_005382C8(BigInteger *, s32);
extern BigInteger *func_L00_005383D0(BigInteger *, const BigInteger *);
extern void func_L00_00538128(BigInteger *);
extern u64 func_0012FE48(u64, u64);
extern u64 func_L00_00539520(u64 *, const u64 *, s32, u64);
extern s32 func_L00_00547558(BigInteger *, BigInteger *, s32);
extern s32 func_L00_00538770(const BigInteger *, const BigInteger *);
extern s32 func_L00_005379F8(BigInteger *, const BigInteger *, const BigInteger *);

/* Montgomery multiplication: writes input times the state's factor mod its modulus to out. */
s32 func_L00_005472D0(BigInteger *out, const BigInteger *input, MontgomeryState *state, IntegerPool *pool)
{
    BigInteger *modulus, *value;
    u64 *divisor, *low, *high, multiplier, sum, carry;
    s32 shiftWords, words, required, i;
    s32 result = 0;

    value = &pool->records[pool->used];
    if (!func_L00_005383D0(value, input)) {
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
    if ((required <= value->capacity ? value : func_L00_005382C8(value, required)) == NULL) {
        goto finish;
    }
    if ((required <= out->capacity ? out : func_L00_005382C8(out, required)) == NULL) {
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
        sum = func_L00_00539520(low, divisor, words, func_0012FE48(low[0], multiplier));
        low++;
        sum += carry;
        carry = sum < carry;
        *high += sum;
        carry += *high < sum;
        high++;
    }
    *high = carry;
    func_L00_00538128(value);
    func_L00_00547558(out, value, state->wordCount * 64);
    if (func_L00_00538770(out, &state->modulus) >= 0) {
        func_L00_005379F8(out, out, &state->modulus);
    }
    result = 1;

finish:
    return result;
}
