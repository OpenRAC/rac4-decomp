#include "common.h"
#include "names/levels.h"

/* Sets the word at 0x260 to 0x200. */
void mp_button_prompt_screen_reset_choice(u8 *object) {
    *(s32 *)(object + 0x260) = 0x200;
}
