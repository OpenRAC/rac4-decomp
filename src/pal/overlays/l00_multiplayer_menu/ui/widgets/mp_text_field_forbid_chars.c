#include "common.h"
#include "names/pal/levels.h"
/* Ported from rac3-decomp's func_L39_00685AE0 (src/levels/39_multiplayer_menu/L39_00684488.c, GPL-3.0), the same code in both games. */

typedef s32 (*FnVcall_006826C0)(void *, s32, s32);
/* Forbids every character of the string through the field's method. */
void mp_text_field_forbid_chars(u8 *field, u8 *chars) {
    u8 *p;
    if (chars != 0 && *chars != 0) {
        p = chars;
        do {
            (*(void (**)(u8 *, s32))(*(u8 **)(field + 0x58) + 252))(field, *p);
            p++;
        } while (chars != 0 && *p != 0);
    }
}
