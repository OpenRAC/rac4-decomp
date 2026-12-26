#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 libc_sscanf(void *, const char *, ...);
extern u8 mp_channel_single_id_parse_format[];
extern u8 mp_channel_id_pair_parse_format[];

// Classify a two-letter prefix of the text: 'CY' gives 1, 'CR' 4, 'CC' 2, 'H' 6
// and anything else 8; the text after the prefix goes to `libc_sscanf` with one
// of two buffers (`mp_channel_id_pair_parse_format` for 'CC', (const char *)`mp_channel_single_id_parse_format` for the others).
s32 mp_channel_name_parse(s32 unused, u8 *text, u32 *out1, u32 *out2) {
    s32 result = 8;
    u8 first = text[0];
    if (first == 0x43) {
        u8 second = text[1];
        if (second == 0x59) {
            result = 1;
            libc_sscanf(text + 2, (const char *)mp_channel_single_id_parse_format, out1);
        } else if (second == 0x52) {
            result = 4;
            libc_sscanf(text + 2, (const char *)mp_channel_single_id_parse_format, out1);
        } else if (second == first) {
            result = 2;
            libc_sscanf(text + 2, (const char *)mp_channel_id_pair_parse_format, out1, out2);
        }
    } else if (first == 0x48) {
        result = 6;
        libc_sscanf(text + 2, (const char *)mp_channel_single_id_parse_format, out1);
    }
    return result;
}
