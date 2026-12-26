/* cflags: */
/* C from the PAL source src/pal/overlays/l00_multiplayer_menu/ui/screens/mp_menu_set_map_images.c (same code), renamed to the US addresses retail uses. */
#include "common.h"
#include "common.h"
#include "pal/menu_labels.h"
#include "pal/multiplayer_menu.h"
#include "names/levels.h"
extern void mp_screen_set_image(void *menu, s32 message, s32 mode, s32 flags, u32 extra);

/* Map a menu identifier to a pair of messages and submit both. */
static inline void submit_menu_message_pair(void *menu, s32 identifier) {
    s32 first;
    s32 second;

    switch (identifier) {
    case -1:
        first = 8;
        second = 9;
        break;
#define SET_MESSAGES(id, index) \
    case id:                    \
        first = 0xA + 2 * (index); \
        second = 0xB + 2 * (index); \
        break;
        PAL_MENU_LABELS(SET_MESSAGES)
#undef SET_MESSAGES
    default:
        return;
    }
    mp_screen_set_image(menu, first, 1, 0x2A, 0x28);
    mp_screen_set_image(menu, second, 2, 3, 0xFFFFFFFF);
}

/* Sets the two images of a menu for the given map identifier; unknown identifiers change
   nothing. */
void mp_menu_set_map_images(void *menu, s32 screen_id) {
    submit_menu_message_pair(menu, screen_id);
}
