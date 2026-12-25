/* cflags: @ee296 -Os -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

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

extern s32 xml_parser_grow_attributes(Parser *);
extern s32 libc_strcmp(const char *, const char *);
extern void *libc_memset(void *, s32, u32);
extern void *(*D_0016AC68[])(s32);

/* Runs a piece of XML text through the parser's state machine, checking UTF-8 and handing tags
   and character data to the callbacks. Returns 0, 1 if out of memory, or 2 on bad input. */
s32 xml_parse(Parser *parser, char *buf, s32 len) {
    s32 err;
    s32 pos = 0;
    s32 text_start = 0;
    s32 again;
    u8 c;

    while (pos < len) {
        again = 0;
        c = buf[pos];
        if (c == 0 || c == 0xFE || c == 0xFF) {
            return 2;
        }
        if (parser->f5C) {
            if ((c & 0xC0) != 0x80) {
                return 2;
            }
            parser->f60++;
            if (parser->f60 == parser->f5C) {
                parser->f5C = 0;
            }
            goto next;
        } else if (c & 0x80) {
            u8 mask;

            if ((c & 0x60) == 0x40) {
                parser->f5C = 2;
                mask = 0x1F;
            } else if ((c & 0x70) == 0x60) {
                parser->f5C = 3;
                mask = 0x0F;
            } else if ((c & 0x78) == 0x70) {
                parser->f5C = 4;
                mask = 0x07;
            } else if ((c & 0x7C) == 0x78) {
                parser->f5C = 5;
                mask = 0x03;
            } else if ((c & 0x7E) == 0x7C) {
                parser->f5C = 6;
                mask = 0x01;
            } else {
                return 2;
            }
            if ((c & mask) == 0) {
                return 2;
            }
            parser->f60 = 1;
            goto next;
        }

        switch (parser->f20) {
        case 0:
            if (c == '&') {
                buf[pos] = 0;
                if (text_start < pos && parser->fC) {
                    err = parser->fC(parser->f4, buf + text_start, pos - text_start);
                    if (err) {
                        return err;
                    }
                }
                parser->f20 = 11;
                parser->f48 = 0;
                break;
            }
            if (c == '<') {
                if (text_start < pos && parser->fC) {
                    err = parser->fC(parser->f4, buf + text_start, pos - text_start);
                    if (err) {
                        return err;
                    }
                }
                parser->f28 = 1;
                parser->f2C = buf - parser->f14 + pos;
                parser->f20 = 1;
            }
            break;
        case 1:
            parser->f20 = 2;
            if (c == '/') {
                parser->f30 = 1;
                parser->f2C++;
                break;
            }
            if (c == '?') {
                parser->f20 = 27;
                break;
            }
            if (c == '!') {
                parser->f20 = 16;
                break;
            }
            parser->f30 = 0;
            break;
        case 2:
            if (c == ' ' || c == '\t' || c == '\r' || c == '\n') {
                buf[pos] = 0;
                if (parser->f30 == 1) {
                    parser->f24 = 3;
                } else {
                    parser->f24 = 4;
                }
                parser->f20 = 10;
                break;
            }
            if (c == '/') {
                if (parser->f30 == 1) {
                    return 2;
                }
                buf[pos] = 0;
                parser->f30 = 2;
                parser->f20 = 3;
                break;
            }
            if (c == '>') {
                parser->f20 = 3;
                again = 1;
            }
            break;
        case 3:
            if (c != '>') {
                return 2;
            }
            buf[pos] = 0;
            if (parser->f8) {
                char **atts;

                if (parser->f38 == 0) {
                    atts = NULL;
                } else {
                    atts = parser->f40;
                }
                err = parser->f8(parser->f4, parser->f14 + parser->f2C + 1, atts, parser->f30);
                if (err) {
                    return err;
                }
            }
            parser->f38 = 0;
            parser->f3C = 0;
            parser->f28 = 0;
            parser->f20 = 0;
            text_start = pos + 1;
            break;
        case 4:
            if (c == '/') {
                parser->f30 = 2;
                parser->f20 = 3;
                break;
            }
            if (c == '>') {
                parser->f20 = 3;
                again = 1;
                break;
            }
            if (parser->f40 == NULL) {
                parser->f34 = 12;
                parser->f40 = D_0016AC68[0](0x60);
                if (parser->f40 == NULL) {
                    return 1;
                }
                libc_memset(parser->f40, 0, 0x60);
                parser->f38 = 0;
            } else if (xml_parser_grow_attributes(parser)) {
                return 1;
            }
            parser->f3C = 1;
            parser->f40[parser->f38] = buf + pos;
            parser->f20 = 5;
            break;
        case 5:
            if (c == '=') {
                buf[pos] = 0;
                parser->f20 = 7;
            }
            break;
        case 6:
            if (c == '/') {
                parser->f30 = 2;
                if (xml_parser_grow_attributes(parser)) {
                    return 1;
                }
                parser->f40[parser->f38] = NULL;
                parser->f20 = 3;
                break;
            }
            if (c != '>') {
                parser->f20 = 4;
                again = 1;
                break;
            }
            if (xml_parser_grow_attributes(parser)) {
                return 1;
            }
            parser->f20 = 3;
            parser->f40[parser->f38] = NULL;
            again = 1;
            break;
        case 7:
            parser->f40[parser->f38 + 1] = buf + pos + 1;
            if (c == '\'') {
                parser->f20 = 8;
                break;
            }
            if (c == '"') {
                parser->f20 = 9;
                break;
            }
            return 2;
        case 8:
            if (c == '\'') {
                buf[pos] = 0;
                parser->f24 = 6;
                parser->f20 = 10;
                parser->f38 += 2;
            }
            break;
        case 9:
            if (c == '"') {
                buf[pos] = 0;
                parser->f24 = 6;
                parser->f20 = 10;
                parser->f38 += 2;
            }
            break;
        case 10:
            if (c != ' ' && c != '\t' && c != '\r' && c != '\n') {
                parser->f20 = parser->f24;
                again = 1;
            }
            break;
        case 11:
            if (c == ';') {
                char t = '?';

                parser->f4C[parser->f48] = 0;
                if (libc_strcmp(parser->f4C, "amp") == 0) {
                    t = '&';
                } else if (libc_strcmp(parser->f4C, "quot") == 0) {
                    t = '"';
                } else if (libc_strcmp(parser->f4C, "apos") == 0) {
                    t = '\'';
                } else if (libc_strcmp(parser->f4C, "lt") == 0) {
                    t = '<';
                } else if (libc_strcmp(parser->f4C, "gt") == 0) {
                    t = '>';
                }
                buf[pos] = t;
                text_start = pos;
                parser->f20 = 0;
            } else {
                parser->f4C[parser->f48++] = buf[pos];
                if (parser->f48 > 7) {
                    return 2;
                }
            }
            break;
        case 12:
            if (c != '-') {
                return 2;
            }
            parser->f20 = 13;
            break;
        case 13:
            if (c == '-') {
                parser->f20 = 14;
            }
            break;
        case 14:
            if (c == '-') {
                parser->f20 = 15;
            } else {
                parser->f20 = 13;
            }
            break;
        case 15:
            if (c != '>') {
                return 2;
            }
            parser->f20 = 0;
            text_start = pos + 1;
            break;
        case 16:
            parser->f28 = 0;
            if (c == '[') {
                parser->f20 = 18;
                break;
            }
            if (c == '-') {
                parser->f20 = 12;
                break;
            }
            parser->f20 = 17;
        case 17:
            if (c == '>') {
                parser->f20 = 0;
                text_start = pos + 1;
            }
            break;
        case 18:
            if (c == 'C') {
                parser->f20 = 19;
                break;
            }
            return 2;
        case 19:
            if (c != 'D') {
                return 2;
            }
            parser->f20 = 20;
            break;
        case 20:
            if (c != 'A') {
                return 2;
            }
            parser->f20 = 21;
            break;
        case 21:
            if (c != 'T') {
                return 2;
            }
            parser->f20 = 22;
            break;
        case 22:
            if (c != 'A') {
                return 2;
            }
            parser->f20 = 23;
            break;
        case 23:
            if (c != '[') {
                return 2;
            }
            parser->f20 = 24;
            text_start = pos + 1;
            break;
        case 24:
            if (c == ']') {
                parser->f20 = 25;
                if (parser->fC && text_start < pos) {
                    err = parser->fC(parser->f4, buf + text_start, pos - text_start);
                    if (err) {
                        return err;
                    }
                }
            }
            break;
        case 25:
            if (c == ']') {
                parser->f20 = 26;
            } else {
                if (parser->fC) {
                    err = parser->fC(parser->f4, "]", 1);
                    if (err) {
                        return err;
                    }
                }
                text_start = pos;
                parser->f20 = 24;
            }
            break;
        case 26:
            if (c == '>') {
                parser->f20 = 0;
                text_start = pos + 1;
            } else {
                if (parser->fC) {
                    err = parser->fC(parser->f4, "]]", 2);
                    if (err) {
                        return err;
                    }
                }
                text_start = pos;
                parser->f20 = 24;
            }
            break;
        case 27:
            text_start = pos + 1;
            parser->f28 = 0;
            if (c == '>') {
                parser->f20 = 0;
            }
            break;
        }
    next:
        if (!again) {
            pos++;
            parser->f54++;
            if (c == '\n') {
                parser->f58++;
            }
        }
    }

    err = 0;
    if (parser->fC && (parser->f20 == 0 || parser->f20 == 24) && text_start < pos) {
        err = parser->fC(parser->f4, buf + text_start, pos - text_start);
    }
    return err;
}
