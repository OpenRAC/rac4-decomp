/* cflags: @ee29 -O1 -G0 */
/* PAL SCES_532.85 near miss. BYTES 13/44 (5 words differ).
 * Bit 0x80 selects a table entry using the low nibble. A tagged result
 * sign-extends the entry's low word. Untagged values are returned unchanged.
 * The compiler extends the index and uses a narrow load for the entry.
 * No relocations. Reproduce with python3 tools/check_func.py --version pal
 * func_L00_00552940 nonmatching/pal/l00_multiplayer_menu/func_L00_00552940.c --diff.
 */
#include "common.h"

typedef struct {
    u8 pad00[0x48];
    u64 aliases[16];
} PalRuntimeAliases;

s64 func_L00_00552940(const PalRuntimeAliases *context, s32 unused, s64 value)
{
    if (value & 0x80) {
        return (s32)context->aliases[value & 0xF];
    }
    return value;
}
