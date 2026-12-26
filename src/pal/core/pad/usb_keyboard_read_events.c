/* cflags: @ee296 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 b[12];
    u16 action;
    u16 fE;
} UsbKeyEvent;

typedef struct {
    u8 pad0[4];
    s16 device_id;
    u8 pad6[0xA];
    s32 error;
    u8 pad14[8];
    s32 state;
    u8 f20;
    u8 f21;
    u8 pad22[2];
    u16 f24;
    u16 event_count;
    UsbKeyEvent events[10];
    UsbKeyEvent last_event;
    u64 next_repeat_time;
    u8 held_keys[0x20];
    s32 f100;
    u8 f104[0xC];
} UsbKeyboard;

typedef struct {
    u8 pad0[0x2C];
    s32 lock_sema;
    u8 pad30[0x10];
    s32 max_keyboards;
    s32 f44;
    u8 pad48[0x18];
    s32 repeat_enabled;
    u8 pad64[0xC];
    u64 repeat_interval;
    s32 repeat_delay;
    s32 f7C;
    u64 (*get_time)(void);
    s32 f84;
    UsbKeyboard e[4];
} UsbInputState;

typedef struct {
    u16 f0;
    u16 count;
    UsbKeyEvent items[1];
} UsbKeyEventList;

extern UsbInputState usb_input_state;
extern void signal_sema(s32);
extern s32 wait_sema(s32);
extern s32 usb_keyboard_is_modifier_key(void *arg0);
extern void usb_keyboard_clear_events(u8 *a0);

/* Copies the queued key events of keyboard 'handle' to out and empties the queue; with nothing
   queued, repeats the last pressed key (action 3) once the repeat delay has passed. Returns 0 or
   an error code. */
s32 usb_keyboard_read_events(s32 handle, UsbKeyEventList *out) {
    UsbKeyboard *keyboard;
    s32 status;
    u64 now;
    s32 i;

    handle--;
    if (handle > usb_input_state.max_keyboards || handle < 0 || out == NULL) {
        return 0x80000004;
    }
    keyboard = &usb_input_state.e[handle];
    switch (keyboard->state) {
    case 4:
        status = 1;
        break;
    case 1:
    case 2:
        status = 0x8000000F;
        break;
    case 6:
        status = 0x80000006;
        break;
    default:
        status = 0x80000000;
        break;
    }
    if (status != 1) {
        return status;
    }
    if (keyboard->error != 0) {
        return keyboard->error;
    }
    now = usb_input_state.get_time();
    wait_sema(usb_input_state.lock_sema);
    out->count = keyboard->event_count;
    if (keyboard->event_count != 0) {
        for (i = 0; i < keyboard->event_count; i++) {
            out->items[i] = keyboard->events[i];
        }
        keyboard->last_event = keyboard->events[keyboard->event_count - 1];
        keyboard->next_repeat_time = now + usb_input_state.repeat_delay;
    } else if (usb_input_state.repeat_enabled != 0 && keyboard->last_event.action == 1 && now >= keyboard->next_repeat_time
               && usb_keyboard_is_modifier_key(&keyboard->last_event) == 0) {
        out->items[0] = keyboard->last_event;
        out->count = 1;
        out->items[0].action = 3;
        keyboard->next_repeat_time = now + usb_input_state.repeat_interval;
    }
    out->f0 = 0;
    usb_keyboard_clear_events((u8 *)keyboard);
    signal_sema(usb_input_state.lock_sema);
    return 0;
}
