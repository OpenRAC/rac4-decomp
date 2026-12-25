#include "common.h"
#include "names/game.h"

s32 fill_words(void *, s32, s32);
extern s32 D_30D188_[];
#define D_30D188 (D_30D188_[0])

/* Zeroes the 0x13AC-byte menu record at D_0030D188, probably the vendor's. */
void func_004C8328(void) {
    fill_words(&D_30D188, 0, 0x13AC);
}
