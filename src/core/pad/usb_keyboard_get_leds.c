#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

/* Stores the 5-bit field of table entry handle - 1 through leds and returns 0; returns 0x80000004 when the index is out of range. */
typedef struct {
    u8 led_bits;
    u8 pad[0x10F];
} KeyboardRecord;

typedef struct {
    u8 pad0[0x40];
    s32 keyboard_count;
    u8 pad1[0x64];
    KeyboardRecord keyboards[1];
} UsbKeyboardState;

extern UsbKeyboardState usb_input_state;

/* Stores the low five bits of the LED byte of keyboard 'handle' in *leds. Returns 0, or
   0x80000004 for a bad handle. */
s32 usb_keyboard_get_leds(s32 handle, s16 *leds) {
    s32 index;

    index = handle - 1;
    if ((usb_input_state.keyboard_count < index) || (index < 0)) {
        return 0x80000004;
    }
    *leds = ((u8 *)&usb_input_state)[(((index << 4) + index) << 4) + 0xA8] & 0x1F;
    return 0;
}
