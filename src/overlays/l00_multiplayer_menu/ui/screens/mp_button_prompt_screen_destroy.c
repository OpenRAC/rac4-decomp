#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern u8 mp_button_prompt_screen_vtable[];
s32 mp_screen_destroy();

/* Restores the prompt screen's table pointer and runs the base screen destructor. */
s64 mp_button_prompt_screen_destroy(char * screen) {
    *(s32 *)(screen+88) = (s32)mp_button_prompt_screen_vtable;
    return mp_screen_destroy(screen);
}
