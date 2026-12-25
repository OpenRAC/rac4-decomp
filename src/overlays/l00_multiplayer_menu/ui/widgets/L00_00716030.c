#include "common.h"
typedef struct {
    u8 pad[0x68];
    s32 count;
    s32 items[1];
} Type716030;
extern s32 func_L00_0069C988(s32, f32);
extern void func_L00_007162A0(Type716030 *);
/* Passes a float to every line element and rewraps the text if any accepted it; returns whether
   any did. */
s32 func_L00_00716030(Type716030 *box, f32 value) {
    s32 result = 0;
    s32 i;
    for (i = 0; i < box->count; i++) {
        result |= func_L00_0069C988(box->items[i], value) != 0;
    }
    if (result == 1) {
        func_L00_007162A0(box);
    }
    return result;
}
