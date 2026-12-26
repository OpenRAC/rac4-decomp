#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s16 charset_to_ucs2_char_mp(s32 arg0);
extern s32 mp_charset_direct_code_base;
u8 charset_loaded = 0;
s32 charset_table_length = 0;
s32 mp_charset_direct_code_count = 0;
s32 mp_charset_result_offset = 0;

/* Finds the first position at or after `mp_charset_direct_code_base` where character occurs in the text; returns it, or 0x20 if none. */
s32 ucs2_to_charset_char_mp(s16 character) {
    s32 limit;
    s32 a1;
    s32 s0;
    s32 s1;
    s32 m1 = -1;
    s32 s3;
    s32 t;
    if (charset_loaded == 0) {
        return character & 0xFF;
    }
    s3 = m1;
    a1 = 0;
    limit = (charset_table_length < mp_charset_direct_code_count) ? charset_table_length : mp_charset_direct_code_count;
    s1 = mp_charset_direct_code_base;
    if (limit > 0) {
        do {
            s3 = ((a1 ^ character) == 0) ? character : s3;
            a1++;
        } while (s3 < 0 && a1 < limit);
    }
    s0 = limit;
    if (s3 < 0 && s0 < charset_table_length) {
        do {
            t = charset_to_ucs2_char_mp(s0);
            if ((t & 0xFFFF) >= mp_charset_direct_code_count) {
                switch (s1 & 0xFF) {
                case 0:
                case 0x25:
                case 0x5C:
                    s1++;
                    break;
                }
                if (t == character) {
                    s3 = s1 + mp_charset_result_offset;
                }
                s1++;
            }
            s0++;
        } while (s3 < 0 && s0 < charset_table_length);
    }
    return (m1 < s3) ? s3 : 0x20;
}
