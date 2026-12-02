/* cflags: -Os -G0 */
/* PAL SCES_532.85 near miss.
 * BYTES 16/140 (12 words differ). The original record pointer and loop counter use opposite saved registers.
 * The two call relocations match.
 * Compacts five strings out of 24-byte slots, skips a self-copy and counts every terminating NUL. The earlier
 * US near draft at 8/140 inverted the condition that selects the current slot. The PAL movz selects it when 4
 * < index is false, which holds in every iteration. The measured candidate uses -Os.
 * Run python3 tools/check_func.py --version pal func_L00_0077A358
 * nonmatching/pal/l00_multiplayer_menu/func_L00_0077A358.c --diff.
 */
#include "common.h"

extern char *func_0011A9EC(char *dst, const char *src);
extern s32 func_0011AB04(const char *text);

s32 func_L00_0077A358(char *record)
{
    char *out = record + 4;
    s32 index = 0;
    s32 offset = 4;

    do {
        const char *source = index <= 4 ? record + offset : NULL;

        if (source != out) {
            func_0011A9EC(out, source);
        }
        index++;
        offset += 0x18;
        out += func_0011AB04(out) + 1;
    } while (index < 5);

    return out - record;
}
