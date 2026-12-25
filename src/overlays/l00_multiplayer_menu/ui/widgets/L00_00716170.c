#include "common.h"
typedef struct {
    u8 pad[0x68];
    s32 count;
    s32 items[1];
} Type716170;
extern s32 func_0069EA18(s32, s32, s32);
/* Passes two words to every line element and returns whether any accepted them. */
s32 func_L00_00716170(Type716170 *box, s32 first, s32 second) {
    s32 result = 0;
    s32 i;
    for (i = 0; i < box->count; i++) {
        result |= func_0069EA18(box->items[i], first, second) != 0;
    }
    return result;
}
