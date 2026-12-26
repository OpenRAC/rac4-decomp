#include "common.h"
#include "pal/menu_labels.h"
#include "names/levels.h"
extern void mp_screen_set_image(void *, s32, s32, s32, u32);

// Map a weapon-style id onto one message, then submit four fixed follow-ups.
void mp_join_set_map_images(void *arg0, s32 arg1) {
    s32 message;

    switch (arg1) {
    case -1:
        message = 0x27;
        break;
#define SET_MESSAGES(id, index) case id: message = 0x2C + (index); break;
        PAL_MENU_LABELS(SET_MESSAGES)
#undef SET_MESSAGES
    default:
        return;
    }
    mp_screen_set_image(arg0, message, 1, 0x10, 0xF);
    mp_screen_set_image(arg0, 0x28, 2, 0xA, 0xFFFFFFFF);
    mp_screen_set_image(arg0, 0x28, 2, 7, 0xFFFFFFFF);
    mp_screen_set_image(arg0, 0x28, 2, 5, 0xFFFFFFFF);
    mp_screen_set_image(arg0, 0x28, 2, 3, 0xFFFFFFFF);
}
