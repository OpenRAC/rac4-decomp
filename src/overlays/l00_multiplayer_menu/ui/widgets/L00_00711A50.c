#include "common.h"

// Clear byte index of the table at +0x1464 when index is below the count +0x60.

typedef struct Type1 {
    char _p0[0x60];
    s32 f60;
    char _p64[0x1464 - 0x64];
    u8 f1464[1];
} Type1;

/* Clears the disabled flag of the choice if the index is within the count. */
void func_L00_00711A50(Type1 *row, s32 index) {
    if (index < row->f60) {
        row->f1464[index] = 0;
    }
}
