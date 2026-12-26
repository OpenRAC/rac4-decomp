#include "common.h"
#include "names/levels.h"

/* Returns the text entry screen's result at +0x27C. */
s32 mp_text_entry_get_result(void *screen) {
    return *(s32 *)((u8 *)screen + 636);
}
