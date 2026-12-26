#include "common.h"
#include "names/levels.h"

/* Returns whether the first shown line is 0. */
s32 mp_text_box_is_at_top(void *box) {
    return *(u32*)((u8*)box + 0xB70) == 0;
}
