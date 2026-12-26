/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern s32 libc_printf(const char *fmt, ...);
extern s32 headset_status_word[];
extern s32 headset_sema[];
extern char str_lg_aud_enum_hint_invalid_parameter[];

/* Takes the pointer stored in `headset_status_word`, copies the value it points to into *arg0 and clears it. */
s32 headset_take_enum_hint(s32 *arg0) {
    if (headset_sema[0] == -1) {
        return 0x8000000A;
    }
    if (arg0 == NULL) {
        libc_printf(str_lg_aud_enum_hint_invalid_parameter);
        return 0x80000004;
    }
    *arg0 = *(s32 *)headset_status_word[0];
    *(s32 *)headset_status_word[0] = 0;
    return 0;
}
