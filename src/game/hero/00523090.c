#include "common.h"

/* Tells whether the state number is one of the listed ones; the object is not looked at. */
s32 func_00523090(void *object, s32 id)
{
    if (id == 0 || id == 6 || id == 7 || id == 5 || id == 8 || id == 11 || id == 19 || id == 20 || id == 23 ||
        id == 24 || id == 25 || id == 28 || id == 29 || id == 30 || id == 105 || id == 106 || id == 107 ||
        id == 108 || id == 32 || id == 110 || id == 111 || id == 36 || id == 37 || id == 38 || id == 50 ||
        id == 54 || id == 57 || id == 71 || id == 73 || id == 74 || id == 76 || id == 68 || id == 64 ||
        id == 78 || id == 66 || id == 86 || id == 87 || id == 101 || id == 91 || id == 92 || id == 93 ||
        id == 94 || id == 95 || id == 65 || id == 96 || id == 97) {
        return 1;
    }
    return 0;
}
