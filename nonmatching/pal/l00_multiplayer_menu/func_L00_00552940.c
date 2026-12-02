/* cflags: @ee29 -O2 -G0 */
/* BYTES 18/44 (6 words differ). Resolves values tagged with bit 0x80 through the method table. Six words differ in address and return scheduling.
 * Reproduce with tools/check_func.py --version pal func_L00_00552940.
 */
/* Reproduce with python3 tools/check_func.py --version pal func_L00_00552940
 * nonmatching/pal/l00_multiplayer_menu/func_L00_00552940.c --diff. */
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
