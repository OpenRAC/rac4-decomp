#include "common.h"
#include "names/levels.h"
s32 mp_text_is_hidden(s32);                     /* extern */

/* Calls `mp_text_is_hidden` with the fourth argument and discards the result. */
void func_L00_0077D1E8(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    mp_text_is_hidden(arg3);
}
