/* C adapted from rac3-decomp func_003AA028 (NTSC-U func_003A9EE0, commit 403f30a9) */
#include "common.h"
#include "names/game_data.h"

typedef struct { u32 a, b, c, d; } Type1;
extern Type1 *display_list_cursor;
/* Appends a DMA tag with the interrupt bit set, adding x to the tag word. */
void func_004E8298(u32 x) {
    Type1 *tag = display_list_cursor++;
    tag->a = x + 0x90000000;
    tag->b = 0; tag->c = 0; tag->d = 0;
}
