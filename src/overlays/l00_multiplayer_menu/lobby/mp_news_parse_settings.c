#include "common.h"
#include "names/levels.h"
/* Ported from rac3-decomp's func_L39_006DE688 (src/levels/39_multiplayer_menu/L39_006DC228.c, GPL-3.0), the same code in both games. */

void text_from_utf8_n_mp(void *, void *, s32);
void mp_news_apply_setting(s32 arg0, s32 arg1);
/* Parses the key and value lines that follow a 25-byte marker in a settings message and applies
   each pair. */
void mp_news_parse_settings(u8 *text) {
    u8 key[0x100];
    u8 value[0x100];
    u8 *start;
    u8 *scan;
    s32 key_length;
    s32 value_length;
    start = text + 0x19;
    scan = start;
    do {
        key_length = 0;
        while (start - text < 1000 && (*start == ' ' || *start == '\n' || *start == '\t')) {
            start++;
        }
        for (; scan - text < 1000 && *scan != 0; scan++) {
            if (*scan == '=' || *scan == ' ' || *scan == '\t') {
                key_length = scan - start;
                if (key_length >= 0x100) {
                    key_length = 0xFF;
                }
                text_from_utf8_n_mp(key, start, key_length);
                key[key_length] = 0;
                while (scan - text < 1000 && (*scan == ' ' || *scan == '=' || *scan == '\t')) {
                    scan++;
                }
                start = scan;
                break;
            }
        }
        if (key_length == 0) {
            return;
        }
        value_length = 0;
        for (; start - text < 1000 && *start != 0; start++) {
            if (*start == '\n' || start - text == 999) {
                value_length = start - scan;
                if (value_length >= 0x100) {
                    value_length = 0xFF;
                }
                text_from_utf8_n_mp(value, scan, value_length);
                value[value_length] = 0;
                mp_news_apply_setting((s32)key, (s32)value);
                while (start - text < 1000 && (*start == ' ' || *start == '\n')) {
                    start++;
                }
                scan = start;
                break;
            }
        }
    } while (value_length != 0);
}
