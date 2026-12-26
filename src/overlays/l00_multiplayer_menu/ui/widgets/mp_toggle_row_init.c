#include "common.h"
#include "names/core.h"
#include "names/levels.h"

typedef struct {
    u8 pad[0x60];
    s32 value_element;
    u8 first_text[8];
    u8 second_text[8];
} MpToggleRow;

typedef struct {
    u8 pad[0x40];
    s32 value_element;
    u8 first_text[8];
    u8 second_text[8];
} MpToggleRowDesc;

extern void mp_widget_init(MpToggleRow *arg0, MpToggleRowDesc *arg1);
extern void libc_strncpy(void *dst, void *src, s32 len);

/* Fills a multiplayer menu entry from the lobby player list and copies both player-name strings into it. */
void mp_toggle_row_init(MpToggleRow *arg0, MpToggleRowDesc *arg1) {
    mp_widget_init(arg0, arg1);
    arg0->value_element = arg1->value_element;
    libc_strncpy(arg0->first_text, arg1->first_text, 7);
    libc_strncpy(arg0->second_text, arg1->second_text, 7);
}
