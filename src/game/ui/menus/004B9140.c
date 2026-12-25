/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 fill_words(void *, s32, s32);
extern s32 D_2217B8_[];
extern s32 D_2217BC_[];
extern s32 D_2217C0_[];
#define D_2217B8 (D_2217B8_[0])
#define D_2217BC (D_2217BC_[0])
#define D_2217C0 (D_2217C0_[0])

/* Clears the four controls-page records and sets each one's second word to 1. */
void func_004B9140(void) {
    char *field_8;
    char *field_4;
    s32 i;

    fill_words(&D_2217B8, 0, 0x10);
    field_8 = (char *)&D_2217C0;
    field_4 = (char *)&D_2217BC;
    i = 0;
    do {
        *(s32 *)field_4 = 1;
        i -= 1;
        *(s32 *)field_8 = 0;
        field_4 += 0x10;
        field_8 += 0x10;
    } while (i >= 0);
}
