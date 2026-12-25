/* cflags: */
/* Same code as func_L00_007099F0 (catalogue fingerprint), renamed to the US addresses retail uses. */
#include "common.h"

s32 D_00220A0C = 0;
s32 D_00220A18 = 0;
s32 D_00220A1C = 0;

/* Pops the head of the list and pushes it onto the free list. */
s32 func_L00_00709A20(void) {
    s32 head = D_00220A18;

    if (head != 0) {
        D_00220A18 = *(s32 *)((u8 *)head + 0x19C);
        if (D_00220A18 == 0) {
            D_00220A1C = 0;
        }
        *(s32 *)((u8 *)head + 0x19C) = D_00220A0C;
        D_00220A0C = head;
    }
    return head;
}
