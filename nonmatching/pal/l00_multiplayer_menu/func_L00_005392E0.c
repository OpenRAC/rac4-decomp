/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
/* SIZE ours 292 / disc 296.
 * Signed multiplication. The catalogue includes a 0xCDCDCDCD fill word
 * at 0x00539404. The 292 instruction bytes differ by 23 bytes (11 words)
 * in the operand register allocation and kernel argument scheduling.
 * python tools/check_func.py --version pal func_L00_005392E0 nonmatching/pal/l00_multiplayer_menu/func_L00_005392E0.c
 */
/* The current stock PAL catalogue comparison reports BYTES 23/292 (11 words differ). */
#include "common.h"

typedef struct {
    u64 *words;
    s32 count;
    s32 capacity;
    s32 negative;
    s32 flags;
} PalBigInteger;

typedef struct {
    s32 used;
    PalBigInteger entries[12];
    u8 unknownF4[0x14];
    s32 flags;
    s32 f10C;
} PalBigIntegerScratch;

extern s32 func_L00_00538A08(PalBigInteger *, u64);
extern PalBigInteger *func_L00_005387C8(PalBigInteger *, s32);
extern void func_L00_00539408(u64 *, const u64 *, s32, const u64 *, s32);
extern void func_L00_00538628(PalBigInteger *);
extern PalBigInteger *func_L00_005388D0(PalBigInteger *, const PalBigInteger *);

/* Multiply two limb integers, using the scratch context if the destination aliases an input. */
s32 func_L00_005392E0(PalBigInteger *destination, const PalBigInteger *left,
                      const PalBigInteger *right, PalBigIntegerScratch *scratch) {
    s32 leftCount = left->count;
    s32 rightCount = right->count;
    s32 total;
    s32 negative;
    PalBigInteger *product;

    if (leftCount == 0 || rightCount == 0) {
        func_L00_00538A08(destination, 0);
        return 1;
    }

    total = leftCount + rightCount;
    negative = right->negative ^ left->negative;
    if (destination == left || destination == right) {
        product = &scratch->entries[scratch->used + 1];
    } else {
        product = destination;
    }

    if (product->capacity < total) {
        if (func_L00_005387C8(product, total) != 0) {
            product->count = total;
        } else {
            return 0;
        }
    } else {
        if (product == 0) {
            return 0;
        }
        product->count = total;
    }
    func_L00_00539408(product->words, left->words, leftCount, right->words, rightCount);
    destination->negative = negative;
    func_L00_00538628(product);
    if (destination != product) {
        func_L00_005388D0(destination, product);
    }
    return 1;
}
