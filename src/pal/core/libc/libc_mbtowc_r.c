/* cflags: -fno-opt-stack */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad[0x34];
    char *locale;
} Reent;

extern u32 libc_strlen(char *);
extern s32 libc_strcmp(char *, char *);
extern char D_00192690[];
extern char D_00192698[];
extern char D_001926A0[];
/* JIS decoder tables: [state][char class] */
extern s32 libc_jis_state_table[][9];
extern s32 libc_jis_action_table[][9];

/* Decodes one multibyte character (Shift-JIS, EUC-JP, JIS or single byte, by locale) into pwc.
   Returns its length, 0 at the terminator, or -1 if invalid. */
s32 libc_mbtowc_r(Reent *reent, s32 *wide_out, u8 *string, u32 max_bytes, s32 *state) {
    s32 discard;
    u8 *t = string;

    if (wide_out == 0) {
        wide_out = &discard;
    }
    if (string != 0 && max_bytes == 0) {
        return -1;
    }
    if (reent->locale == 0 || libc_strlen(reent->locale) <= 1) {
    } else if (!libc_strcmp(reent->locale, D_00192690)) {
        s32 char1 = *t;
        if (string == 0) {
            return 0;
        }
        if ((char1 >= 0x81 && char1 <= 0x9F) || (char1 >= 0xE0 && char1 <= 0xEF)) {
            s32 char2 = t[1];
            if (max_bytes <= 1) {
                return -1;
            }
            if ((char2 >= 0x40 && char2 <= 0x7E) || (char2 >= 0x80 && char2 <= 0xFC)) {
                *wide_out = (*t << 8) + t[1];
                return 2;
            }
            return -1;
        }
    } else if (!libc_strcmp(reent->locale, D_00192698)) {
        s32 char1 = *t;
        if (string == 0) {
            return 0;
        }
        if (char1 >= 0xA1 && char1 <= 0xFE) {
            s32 char2 = t[1];
            if (max_bytes <= 1) {
                return -1;
            }
            if (char2 >= 0xA1 && char2 <= 0xFE) {
                *wide_out = (*t << 8) + t[1];
                return 2;
            }
            return -1;
        }
    } else if (!libc_strcmp(reent->locale, D_001926A0)) {
        s32 curr_state;
        s32 action;
        s32 ch;
        u8 *ptr;
        u32 i;
        s32 curr_ch;

        if (string == 0) {
            *state = 0;
            return 1;
        }
        curr_state = *state == 0 ? 0 : 3;
        ptr = t;
        for (i = 0; i < max_bytes; ++i) {
            curr_ch = t[i];
            switch (curr_ch) {
            case 0x1B:
                ch = 0;
                break;
            case '$':
                ch = 1;
                break;
            case '@':
                ch = 3;
                break;
            case '(':
                ch = 2;
                break;
            case 'B':
                ch = 4;
                break;
            case 'J':
                ch = 5;
                break;
            case '\0':
                ch = 6;
                break;
            default:
                if (curr_ch >= 0x21 && curr_ch <= 0x7E) {
                    ch = 7;
                } else {
                    ch = 8;
                }
            }
            action = libc_jis_action_table[curr_state][ch];
            curr_state = libc_jis_state_table[curr_state][ch];
            switch (action) {
            case 5:
                break;
            case 6:
                *state = 0;
                *wide_out = 0;
                return i;
            case 0:
                *state = 0;
                *wide_out = *ptr;
                return i + 1;
            case 1:
                *state = 0;
                *wide_out = (*ptr << 8) + ptr[1];
                return i + 1;
            case 2:
                *state = 1;
                *wide_out = (*ptr << 8) + ptr[1];
                return (ptr - t) + 2;
            case 3:
            case 4:
                ptr = t + i + 1;
                break;
            case 7:
            default:
                return -1;
            }
        }
        return -1;
    }
    if (string == 0) {
        return 0;
    }
    *wide_out = *t;
    if (*t == '\0') {
        return 0;
    }
    return 1;
}
