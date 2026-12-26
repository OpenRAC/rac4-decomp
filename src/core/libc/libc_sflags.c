#include "common.h"
#include "names/core.h"

/* Turns the mode string of a file ("r", "w" or "a", with a plus sign) into its stream and open flags. */
s32 libc_sflags(s32 *error, const char *mode, s32 *open_flags) {
    s32 flags;
    s32 access;
    s32 extra;
    s32 value;

    switch (mode[0]) {
    case 'r':
        flags = 4;
        access = 0;
        extra = 0;
        break;
    case 'w':
        flags = 8;
        access = 1;
        extra = 0x600;
        break;
    case 'a':
        flags = 0x108;
        access = 1;
        extra = 0x208;
        break;
    default:
        *error = 22;
        return 0;
    }
    if (mode[1] == '+' || mode[2] == '+') {
        flags = 0x10;
        access = 2;
    }
    value = access | extra;
    /* FAKEMATCH: no code. On the disc error and access still live here when registers are given out: no variable is in $a0, and the value is
     * not in access's register or $v0. flow ends both lives earlier in every C form. */
    __asm__("" : "=r"(value) : "0"(value), "r"(error), "r"(access));
    *open_flags = value;
    return flags;
}
