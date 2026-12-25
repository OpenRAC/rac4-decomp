/* cflags: @ee29 -O2 -G8 */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern u8 menu_charset_loaded;
extern u8 menu_charset_byte_swapped;
extern u16 *menu_charset_table;

/* Returns the 16-bit character code at the given index of the loaded table, byte-swapped when
   the swap flag is set, or 0 when no table is loaded. */
s16 mp_keyboard_read_code(s32 index) {
    s32 code = 0;
    u16 entry;

    if (menu_charset_loaded != 0) {
        entry = menu_charset_table[index];
        code = (s16)entry;
        if (menu_charset_byte_swapped != 0) {
            code = ((code & 0xFF) << 8) | ((u32)entry << 16 >> 24);
        }
    }
    return code;
}
