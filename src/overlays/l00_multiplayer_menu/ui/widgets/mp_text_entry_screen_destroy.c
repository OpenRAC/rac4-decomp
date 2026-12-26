#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern u8 mp_text_entry_screen_vtable[];
s32 mp_screen_destroy();

/* Destroys the text entry screen through the base screen destructor. */
s64 mp_text_entry_screen_destroy(char * arg0) {
    *(s32 *)(arg0+88) = (s32)mp_text_entry_screen_vtable;
    return mp_screen_destroy(arg0);
}
