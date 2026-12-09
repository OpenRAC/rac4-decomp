/* cflags: -mno-split-addresses */
#include "common.h"

typedef int u128 __attribute__((mode(TI)));

void func_0047B110(u128 value, s32 count, f32 first, f32 second);
extern u128 D_221F10[];
extern s32 D_221F30[];
extern f32 D_221F34[];
extern f32 D_221F38[];

/* Hand the 128-bit value at D_221F10, the word at D_221F30 and the two constants to func_0047B110. */
void func_004F48B8(void) {
    func_0047B110(D_221F10[0], D_221F30[0], D_221F34[0], D_221F38[0]);
}
