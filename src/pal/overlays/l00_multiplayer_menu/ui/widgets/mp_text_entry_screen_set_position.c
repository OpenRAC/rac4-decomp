#include "common.h"
#include "names/pal/levels.h"

/* Store the two coordinates in the object. */
void mp_text_entry_screen_set_position(u8 *object, f32 x, f32 y)
{
    *(f32 *)(object + 0x260) = x;
    *(f32 *)(object + 0x264) = y;
}
