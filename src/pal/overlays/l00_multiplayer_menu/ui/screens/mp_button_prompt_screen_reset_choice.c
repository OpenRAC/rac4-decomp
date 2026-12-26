#include "common.h"
#include "names/pal/levels.h"

/* Set only the field observed in this object method. */
typedef struct Type1 {
    u8 pad0[0x260];
    s32 f260;
} Type1;

void mp_button_prompt_screen_reset_choice(Type1 *object) {
    object->f260 = 0x200;
}
