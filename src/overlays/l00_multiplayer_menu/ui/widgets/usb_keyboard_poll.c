#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern void *libc_memset(void *, s32, s32);
extern s32 usb_keyboard_open(s32 arg0, s32 *arg1);
extern s32 usb_keyboard_read_events(s32, void *);
extern void usb_keyboard_events_to_chars(s32, void *, void *);
extern s32 usb_keyboard_claim_slot(s32, void *);
extern s32 usb_keyboard_close(s32 arg0);
extern void usb_keyboard_get_held_keys(s32, void *);
extern s32 usb_keyboard_events[];
extern s32 online_session_state_short[];

typedef struct {
    u16 unk0;
    u16 event_count;
    u8 pad[0xAC];
} KeyboardEvents;

/* Polls the USB keyboard: opens it when none is open and one is present, otherwise turns its
   events into characters and closes it if reading fails. Returns the first word of the character
   buffer. */
s32 usb_keyboard_poll(void) {
    u8 held_keys[0x20];
    u8 keyboard_info[0x10];
    KeyboardEvents events;
    s32 i;

    libc_memset(usb_keyboard_events, 0, 0x18);
    if (online_session_state_short[10] == -1) {
        if (usb_keyboard_claim_slot(0, keyboard_info) == 0) {
            usb_keyboard_open(0, &online_session_state_short[10]);
        }
    } else if (usb_keyboard_read_events(online_session_state_short[10], &events) == 0) {
        if (events.event_count != 0) {
            usb_keyboard_events_to_chars(online_session_state_short[10], &events, usb_keyboard_events);
            for (i = events.event_count; i != 0; i--) {
            }
            usb_keyboard_get_held_keys(online_session_state_short[10], held_keys);
        }
    } else {
        usb_keyboard_close(online_session_state_short[10]);
        online_session_state_short[10] = -1;
    }
    return usb_keyboard_events[0];
}
