/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

extern s32 func_L00_005208E8(s32, s32, s32, s32, void *, s32);

/* Returns the modulus width in bytes, not counting a leading zero sign byte, or 0 if there is no
   modulus. */
s32 rsa_size(s32 *rsa) {
    s32 sp0;
    s32 *entry;
    s32 size;
    u8 *first;

    size = 0;
    entry = 0;
    sp0 = 0;
    func_L00_005208E8(rsa[1], 0x10, 0x10, (s32)&sp0, &entry, 0);
    if (entry != 0) {
        first = (u8 *)entry[3];
        size = entry[4];
        if (*first == 0) {
            size = size - 1;
        }
    }
    return size;
}
