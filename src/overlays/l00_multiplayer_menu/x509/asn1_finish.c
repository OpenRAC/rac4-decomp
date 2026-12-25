/* cflags: @ee29 -O2 -G0 -Wuninitialized */
#include "common.h"
#include "names/levels.h"

s32 asn1_check_infinite_end(void *, s64);

/* Checks that a decode ended cleanly: sets error 9 for a missing end of contents or 8 for
   leftover or negative length, returning 0; else 1. */
s32 asn1_Finish(void *context)
{
    s32 result;
    s32 state;

    if (*(s32 *)((u8 *)context + 0xC) == 0x21) {
        goto check_field;
    }
    goto check_value;
check_field:
    if (*(s32 *)((u8 *)context + 4) == 0) {
        goto check_callback;
    }
    goto check_value;
check_callback:
    if (asn1_check_infinite_end(context, *(s64 *)((u8 *)context + 0x18)) == 0) {
        goto select_nine;
    }
    goto check_value;
select_nine:
    state = 9;
    goto store_state;
check_value:
    result = 1;
    if (*(s64 *)((u8 *)context + 0x18) != 0) {
        if (!(*(s32 *)((u8 *)context + 0xC) & 1)) {
            state = 8;
            result = 0;
            *(s32 *)((u8 *)context + 8) = state;
            return result;
        } else {
            result = 1;
            if (*(s64 *)((u8 *)context + 0x18) >= 0) {
                return result;
            } else {
                state = 8;
                result = 0;
                *(s32 *)((u8 *)context + 8) = state;
                return result;
            }
        }
    }
    goto done;
store_state:
    result = 0;
    *(s32 *)((u8 *)context + 8) = state;
done:
    return result;
}
