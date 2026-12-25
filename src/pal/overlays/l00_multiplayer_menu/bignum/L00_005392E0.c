/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* RAC3 reference: OpenRAC/rac3-decomp func_L39_004FCFD0. */
#include "pal/l00_big_integer.h"

typedef struct {
    s32 allocated;
    u8 pad04[0x14];
    PalBigInteger temporary[0];
} PalIntegerWorkspace;

extern s32 func_L00_00538A08(PalBigInteger *, u64);
extern PalBigInteger *func_L00_005387C8(PalBigInteger *, s32);
extern void func_L00_00539408(u64 *, const u64 *, s32, const u64 *, s32);
extern void func_L00_00538628(PalBigInteger *);
extern PalBigInteger *func_L00_005388D0(PalBigInteger *, const PalBigInteger *);

s32 func_L00_005392E0(PalBigInteger *output, const PalBigInteger *left, const PalBigInteger *right, PalIntegerWorkspace *workspace)
{
    s32 length;
    s32 leftLength;
    s32 rightLength;
    PalBigInteger *product;
    s32 negative;

    leftLength = left->count;
    rightLength = right->count;
    if (leftLength == 0 || rightLength == 0) {
        func_L00_00538A08(output, 0);
        return 1;
    }

    length = leftLength + rightLength;
    negative = left->negative ^ right->negative;
    if (output == left || output == right) {
        product = &workspace->temporary[workspace->allocated];
    } else {
        product = output;
    }

    if ((length <= product->capacity ? product : func_L00_005387C8(product, length)) == NULL) {
        return 0;
    }
    product->count = length;
    func_L00_00539408(product->words, left->words, leftLength, right->words, rightLength);
    output->negative = negative;
    func_L00_00538628(product);
    if (output != product) {
        func_L00_005388D0(output, product);
    }
    return 1;
}
