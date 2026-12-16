/* cflags: -fno-opt-stack */
#include "common.h"

typedef struct {
    u8 pad[0x34];
    char *locale;
} Reent;

extern u32 func_0011AB04(char *);
extern s32 func_0011A8A0(char *, char *);
extern char D_00192690[];
extern char D_00192698[];
extern char D_001926A0[];
/* JIS decoder tables: [state][char class] */
extern s32 D_00163F00[][9];
extern s32 D_001640B0[][9];

// Decodes one C-SJIS, C-EUCJP, C-JIS or single-byte character of s into *pwc; returns its length, 0 or -1.
s32 func_0011EFF8__pal(Reent *r, s32 *pwc, u8 *s, u32 n, s32 *state) {
    s32 discard;
    u8 *t = s;

    if (pwc == 0) {
        pwc = &discard;
    }
    if (s != 0 && n == 0) {
        return -1;
    }
    if (r->locale == 0 || func_0011AB04(r->locale) <= 1) {
    } else if (!func_0011A8A0(r->locale, D_00192690)) {
        s32 char1 = *t;
        if (s == 0) {
            return 0;
        }
        if ((char1 >= 0x81 && char1 <= 0x9F) || (char1 >= 0xE0 && char1 <= 0xEF)) {
            s32 char2 = t[1];
            if (n <= 1) {
                return -1;
            }
            if ((char2 >= 0x40 && char2 <= 0x7E) || (char2 >= 0x80 && char2 <= 0xFC)) {
                *pwc = (*t << 8) + t[1];
                return 2;
            }
            return -1;
        }
    } else if (!func_0011A8A0(r->locale, D_00192698)) {
        s32 char1 = *t;
        if (s == 0) {
            return 0;
        }
        if (char1 >= 0xA1 && char1 <= 0xFE) {
            s32 char2 = t[1];
            if (n <= 1) {
                return -1;
            }
            if (char2 >= 0xA1 && char2 <= 0xFE) {
                *pwc = (*t << 8) + t[1];
                return 2;
            }
            return -1;
        }
    } else if (!func_0011A8A0(r->locale, D_001926A0)) {
        s32 curr_state;
        s32 action;
        s32 ch;
        u8 *ptr;
        u32 i;
        s32 curr_ch;

        if (s == 0) {
            *state = 0;
            return 1;
        }
        curr_state = *state == 0 ? 0 : 3;
        ptr = t;
        for (i = 0; i < n; ++i) {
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
            action = D_001640B0[curr_state][ch];
            curr_state = D_00163F00[curr_state][ch];
            switch (action) {
            case 5:
                break;
            case 6:
                *state = 0;
                *pwc = 0;
                return i;
            case 0:
                *state = 0;
                *pwc = *ptr;
                return i + 1;
            case 1:
                *state = 0;
                *pwc = (*ptr << 8) + ptr[1];
                return i + 1;
            case 2:
                *state = 1;
                *pwc = (*ptr << 8) + ptr[1];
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
    if (s == 0) {
        return 0;
    }
    *pwc = *t;
    if (*t == '\0') {
        return 0;
    }
    return 1;
}
