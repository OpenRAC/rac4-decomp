/* cflags: */
/* C from the PAL source src/pal/overlays/l00_multiplayer_menu/ui/screens/mp_four_toggle_screen_label.c (same code), renamed to the US addresses retail uses. */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

s32 mp_four_toggle_label_text_ids = 30135;

/* Returns entry index of the table starting at `mp_four_toggle_label_text_ids`, the label of an option on the
   four-option screen. */
s32 mp_four_toggle_screen_label(s32 index)
{
    return *(s32 *)((u32)&mp_four_toggle_label_text_ids + ((u32)index << 2));
}
