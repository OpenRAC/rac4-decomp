#include "common.h"
#include "names/levels.h"

/* Stores the text pointer and returns 0. */
s32 mp_text_line_set_text_pointer(void *line, s32 text) {
    *(s32*)((u8*)line + 0x5c) = text; return 0;
}
