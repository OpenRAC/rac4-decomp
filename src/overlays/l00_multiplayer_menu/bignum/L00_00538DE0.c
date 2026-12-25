/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
#include "common.h"
#include "names/levels.h"

typedef struct {
    u64 *words;
    s32 count;
    s32 capacity;
    s32 negative;
    s32 flags;
} BigNum;

typedef struct {
    s32 allocated;
    u8 pad04[0x14];
    BigNum temporary[0];
} Workspace;

extern s32 func_L00_00538508(BigNum *, u64);
extern BigNum *bn_expand(BigNum *, s32);
extern void func_L00_00538F08(u64 *, const u64 *, s32, const u64 *, s32);
extern void bn_fix_top(BigNum *);
extern BigNum *bn_copy(BigNum *, const BigNum *);

/* Multiplies two big numbers into output, using a workspace number when output is also an operand.
 * Returns 1, or 0 when the product cannot grow. */
s32 func_L00_00538DE0(BigNum *output, const BigNum *left, const BigNum *right, Workspace *workspace)
{
    s32 length;
    s32 leftLength;
    s32 rightLength;
    BigNum *product;
    s32 negative;

    leftLength = left->count;
    rightLength = right->count;
    if (leftLength == 0 || rightLength == 0) {
        func_L00_00538508(output, 0);
        return 1;
    }

    length = leftLength + rightLength;
    negative = left->negative ^ right->negative;
    if (output == left || output == right) {
        product = &workspace->temporary[workspace->allocated];
    } else {
        product = output;
    }

    if ((length <= product->capacity ? product : bn_expand(product, length)) == NULL) {
        return 0;
    }
    product->count = length;
    func_L00_00538F08(product->words, left->words, leftLength, right->words, rightLength);
    output->negative = negative;
    bn_fix_top(product);
    if (output != product) {
        bn_copy(output, product);
    }
    return 1;
}
