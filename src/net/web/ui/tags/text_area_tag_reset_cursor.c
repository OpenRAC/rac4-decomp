/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

// Resets the object's state words and sets its two offsets from +0x18/+0x1C.
void text_area_tag_reset_cursor(u8 *arg0) {
    *(s32 *)(arg0 + 0xC8) = 0;
    *(f32 *)(arg0 + 0x104) = *(f32 *)(arg0 + 0x18) + 7.0f;
    *(s32 *)(arg0 + 0xD4) = 0;
    *(f32 *)(arg0 + 0x108) = *(f32 *)(arg0 + 0x1C) - 2.0f;
    *(s32 *)(arg0 + 0xD8) = 0;
    *(s32 *)(arg0 + 0xCC) = 0;
    *(s32 *)(arg0 + 0xD0) = 0;
    *(s32 *)(arg0 + 0xF4) = 0;
    *(s32 *)(arg0 + 0xF8) = 0;
    *(s32 *)(arg0 + 0xF0) = 0;
    *(s32 *)(arg0 + 0xFC) = 1;
    *(s32 *)(arg0 + 0x10C) = 0;
    *(s32 *)(arg0 + 0xDC) = 0;
    *(s32 *)(arg0 + 0xE0) = 0;
    *(s32 *)(arg0 + 0xE4) = 0;
    *(s32 *)(arg0 + 0x114) = 1;
    *(s32 *)(arg0 + 0xE8) = 0;
    *(s32 *)(arg0 + 0xEC) = 0;
    *(s32 *)(arg0 + 0x11C) = 0;
    *(s32 *)(arg0 + 0x120) = 0;
}
