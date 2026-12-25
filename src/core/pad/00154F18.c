#include "common.h"
#include "names/resident_data.h"

/* Stores the 5-bit field of table entry handle - 1 through leds and returns 0; returns 0x80000004 when the index is out of range. */
typedef struct {
    u8 f0;
    u8 pad[0x10F];
} Type1;

typedef struct {
    u8 pad0[0x40];
    s32 f40;
    u8 pad1[0x64];
    Type1 fA8[1];
} Type2;

extern Type2 usb_input_state;

/* Stores the low five bits of the LED byte of keyboard 'handle' in *leds. Returns 0, or
   0x80000004 for a bad handle. */
s32 func_00154F18(s32 handle, s16 *leds) {
    s32 index;

    index = handle - 1;
    if ((usb_input_state.f40 < index) || (index < 0)) {
        return 0x80000004;
    }
    *leds = ((u8 *)&usb_input_state)[(((index << 4) + index) << 4) + 0xA8] & 0x1F;
    return 0;
}
