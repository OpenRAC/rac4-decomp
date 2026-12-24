/* cflags: @ee296 -Os -G0 */
#include "common.h"

typedef struct Parser {
    s32 f0;
    void *f4;
    s32 (*f8)(void *, const char *, char **, s32);
    s32 (*fC)(void *, const char *, s32);
    s32 f10;
    char *f14;
    s32 f18;
    s32 f1C;
    u32 f20;
    u32 f24;
    s32 f28;
    s32 f2C;
    s32 f30;
    u32 f34;
    u32 f38;
    s32 f3C;
    char **f40;
    s32 f44;
    u32 f48;
    char f4C[8];
    s32 f54;
    s32 f58;
    s32 f5C;
    s32 f60;
} Parser;

extern s32 func_01EE415C(Parser *);
extern s32 func_0011A8A0(const char *, const char *);
extern void *func_0011A518(void *, s32, u32);
extern void *(*D_0016AC68[])(s32);

/* Runs a piece of XML text through the parser's state machine and hands tags and character data to its callbacks. */
s32 func_01EE4204(Parser *p, char *buf, s32 len) {
    s32 err;
    s32 pos = 0;
    s32 old = 0;
    s32 again;
    u8 c;

    while (pos < len) {
        again = 0;
        c = buf[pos];
        if (c == 0 || c == 0xFE || c == 0xFF) {
            return 2;
        }
        if (p->f5C) {
            if ((c & 0xC0) != 0x80) {
                return 2;
            }
            p->f60++;
            if (p->f60 == p->f5C) {
                p->f5C = 0;
            }
            goto next;
        } else if (c & 0x80) {
            u8 mask;

            if ((c & 0x60) == 0x40) {
                p->f5C = 2;
                mask = 0x1F;
            } else if ((c & 0x70) == 0x60) {
                p->f5C = 3;
                mask = 0x0F;
            } else if ((c & 0x78) == 0x70) {
                p->f5C = 4;
                mask = 0x07;
            } else if ((c & 0x7C) == 0x78) {
                p->f5C = 5;
                mask = 0x03;
            } else if ((c & 0x7E) == 0x7C) {
                p->f5C = 6;
                mask = 0x01;
            } else {
                return 2;
            }
            if ((c & mask) == 0) {
                return 2;
            }
            p->f60 = 1;
            goto next;
        }

        switch (p->f20) {
        case 0:
            if (c == '&') {
                buf[pos] = 0;
                if (old < pos && p->fC) {
                    err = p->fC(p->f4, buf + old, pos - old);
                    if (err) {
                        return err;
                    }
                }
                p->f20 = 11;
                p->f48 = 0;
                break;
            }
            if (c == '<') {
                if (old < pos && p->fC) {
                    err = p->fC(p->f4, buf + old, pos - old);
                    if (err) {
                        return err;
                    }
                }
                p->f28 = 1;
                p->f2C = buf - p->f14 + pos;
                p->f20 = 1;
            }
            break;
        case 1:
            p->f20 = 2;
            if (c == '/') {
                p->f30 = 1;
                p->f2C++;
                break;
            }
            if (c == '?') {
                p->f20 = 27;
                break;
            }
            if (c == '!') {
                p->f20 = 16;
                break;
            }
            p->f30 = 0;
            break;
        case 2:
            if (c == ' ' || c == '\t' || c == '\r' || c == '\n') {
                buf[pos] = 0;
                if (p->f30 == 1) {
                    p->f24 = 3;
                } else {
                    p->f24 = 4;
                }
                p->f20 = 10;
                break;
            }
            if (c == '/') {
                if (p->f30 == 1) {
                    return 2;
                }
                buf[pos] = 0;
                p->f30 = 2;
                p->f20 = 3;
                break;
            }
            if (c == '>') {
                p->f20 = 3;
                again = 1;
            }
            break;
        case 3:
            if (c != '>') {
                return 2;
            }
            buf[pos] = 0;
            if (p->f8) {
                char **atts;

                if (p->f38 == 0) {
                    atts = NULL;
                } else {
                    atts = p->f40;
                }
                err = p->f8(p->f4, p->f14 + p->f2C + 1, atts, p->f30);
                if (err) {
                    return err;
                }
            }
            p->f38 = 0;
            p->f3C = 0;
            p->f28 = 0;
            p->f20 = 0;
            old = pos + 1;
            break;
        case 4:
            if (c == '/') {
                p->f30 = 2;
                p->f20 = 3;
                break;
            }
            if (c == '>') {
                p->f20 = 3;
                again = 1;
                break;
            }
            if (p->f40 == NULL) {
                p->f34 = 12;
                p->f40 = D_0016AC68[0](0x60);
                if (p->f40 == NULL) {
                    return 1;
                }
                func_0011A518(p->f40, 0, 0x60);
                p->f38 = 0;
            } else if (func_01EE415C(p)) {
                return 1;
            }
            p->f3C = 1;
            p->f40[p->f38] = buf + pos;
            p->f20 = 5;
            break;
        case 5:
            if (c == '=') {
                buf[pos] = 0;
                p->f20 = 7;
            }
            break;
        case 6:
            if (c == '/') {
                p->f30 = 2;
                if (func_01EE415C(p)) {
                    return 1;
                }
                p->f40[p->f38] = NULL;
                p->f20 = 3;
                break;
            }
            if (c != '>') {
                p->f20 = 4;
                again = 1;
                break;
            }
            if (func_01EE415C(p)) {
                return 1;
            }
            p->f20 = 3;
            p->f40[p->f38] = NULL;
            again = 1;
            break;
        case 7:
            p->f40[p->f38 + 1] = buf + pos + 1;
            if (c == '\'') {
                p->f20 = 8;
                break;
            }
            if (c == '"') {
                p->f20 = 9;
                break;
            }
            return 2;
        case 8:
            if (c == '\'') {
                buf[pos] = 0;
                p->f24 = 6;
                p->f20 = 10;
                p->f38 += 2;
            }
            break;
        case 9:
            if (c == '"') {
                buf[pos] = 0;
                p->f24 = 6;
                p->f20 = 10;
                p->f38 += 2;
            }
            break;
        case 10:
            if (c != ' ' && c != '\t' && c != '\r' && c != '\n') {
                p->f20 = p->f24;
                again = 1;
            }
            break;
        case 11:
            if (c == ';') {
                char t = '?';

                p->f4C[p->f48] = 0;
                if (func_0011A8A0(p->f4C, "amp") == 0) {
                    t = '&';
                } else if (func_0011A8A0(p->f4C, "quot") == 0) {
                    t = '"';
                } else if (func_0011A8A0(p->f4C, "apos") == 0) {
                    t = '\'';
                } else if (func_0011A8A0(p->f4C, "lt") == 0) {
                    t = '<';
                } else if (func_0011A8A0(p->f4C, "gt") == 0) {
                    t = '>';
                }
                buf[pos] = t;
                old = pos;
                p->f20 = 0;
            } else {
                p->f4C[p->f48++] = buf[pos];
                if (p->f48 > 7) {
                    return 2;
                }
            }
            break;
        case 12:
            if (c != '-') {
                return 2;
            }
            p->f20 = 13;
            break;
        case 13:
            if (c == '-') {
                p->f20 = 14;
            }
            break;
        case 14:
            if (c == '-') {
                p->f20 = 15;
            } else {
                p->f20 = 13;
            }
            break;
        case 15:
            if (c != '>') {
                return 2;
            }
            p->f20 = 0;
            old = pos + 1;
            break;
        case 16:
            p->f28 = 0;
            if (c == '[') {
                p->f20 = 18;
                break;
            }
            if (c == '-') {
                p->f20 = 12;
                break;
            }
            p->f20 = 17;
        case 17:
            if (c == '>') {
                p->f20 = 0;
                old = pos + 1;
            }
            break;
        case 18:
            if (c == 'C') {
                p->f20 = 19;
                break;
            }
            return 2;
        case 19:
            if (c != 'D') {
                return 2;
            }
            p->f20 = 20;
            break;
        case 20:
            if (c != 'A') {
                return 2;
            }
            p->f20 = 21;
            break;
        case 21:
            if (c != 'T') {
                return 2;
            }
            p->f20 = 22;
            break;
        case 22:
            if (c != 'A') {
                return 2;
            }
            p->f20 = 23;
            break;
        case 23:
            if (c != '[') {
                return 2;
            }
            p->f20 = 24;
            old = pos + 1;
            break;
        case 24:
            if (c == ']') {
                p->f20 = 25;
                if (p->fC && old < pos) {
                    err = p->fC(p->f4, buf + old, pos - old);
                    if (err) {
                        return err;
                    }
                }
            }
            break;
        case 25:
            if (c == ']') {
                p->f20 = 26;
            } else {
                if (p->fC) {
                    err = p->fC(p->f4, "]", 1);
                    if (err) {
                        return err;
                    }
                }
                old = pos;
                p->f20 = 24;
            }
            break;
        case 26:
            if (c == '>') {
                p->f20 = 0;
                old = pos + 1;
            } else {
                if (p->fC) {
                    err = p->fC(p->f4, "]]", 2);
                    if (err) {
                        return err;
                    }
                }
                old = pos;
                p->f20 = 24;
            }
            break;
        case 27:
            old = pos + 1;
            p->f28 = 0;
            if (c == '>') {
                p->f20 = 0;
            }
            break;
        }
    next:
        if (!again) {
            pos++;
            p->f54++;
            if (c == '\n') {
                p->f58++;
            }
        }
    }

    err = 0;
    if (p->fC && (p->f20 == 0 || p->f20 == 24) && old < pos) {
        err = p->fC(p->f4, buf + old, pos - old);
    }
    return err;
}
