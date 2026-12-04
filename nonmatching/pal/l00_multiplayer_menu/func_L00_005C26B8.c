/* PAL SCES_532.85 near miss.
 * BYTES 13/168 (7 words differ). The mapping result uses a different register and the low-byte store is
 * scheduled differently. Both call relocations match.
 * Reads big-endian pairs until a zero word, maps each through canonical func_L00_005C12E8 and emits the
 * mapped high byte when bit 15 is set. Emits the low byte and appends NUL. The other call initializes the
 * marker table via func_L00_005C2000.
 * Run python3 tools/check_func.py --version pal func_L00_005C26B8
 * nonmatching/pal/l00_multiplayer_menu/func_L00_005C26B8.c --diff from the
 * official clone.
 */
#include "common.h"

extern void func_L00_005C2000(void);
extern s32 func_L00_005C12E8(s16 code);

void func_L00_005C26B8(const u8 *source, u8 *destination)
{
    s32 length = 0;
    s32 mapped;

    func_L00_005C2000();
    while ((source[0] | source[1]) != 0) {
        u8 *out;
        s32 encoded = source[0];
        encoded <<= 8;
        encoded |= source[1];
        mapped = func_L00_005C12E8((s16)encoded);
        out = destination + length;
        if (mapped & 0x8000) {
            length++;
            *out = mapped >> 8;
        }
        destination[length] = mapped;
        length++;
        source += 2;
    }
    destination[length] = 0;
}
