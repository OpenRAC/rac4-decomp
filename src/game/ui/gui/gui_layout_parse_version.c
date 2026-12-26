#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"
extern char str_hbn_beg[];
extern s32 libc_strncmp(const void *, const void *, u32);

/* Returns the version string after a 7-byte prefix as packed decimal digits, or 0 when the
   prefix or a character does not fit. */
u32 gui_layout_parse_version(const u8 *header)
{
    u32 result = 0;
    s32 shift = 5;
    s32 i;
    if (libc_strncmp(str_hbn_beg, header, 7) == 0) {
        header += 7;
        for (i = 0; i < 9; i++) {
            u8 digit;
            if (shift < 0)
                break;
            if (header[i] == '.')
                continue;
            digit = header[i] - '0';
            if (digit < 10) {
                result |= (u32)digit << (shift * 4);
                shift--;
            } else {
                result = 0;
                break;
            }
        }
    }
    return result;
}
