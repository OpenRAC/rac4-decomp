/* cflags: @ee296 -Os -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct XmlParser {
    s32 f0;
    void *context;
    s32 (*element_callback)(void *, const char *, char **, s32);
    s32 (*text_callback)(void *, const char *, s32);
    s32 f10;
    char *buffer;
    s32 f18;
    s32 f1C;
    u32 state;
    u32 resume_state;
    s32 in_tag;
    s32 tag_start;
    s32 tag_kind;
    u32 attribute_capacity;
    u32 attribute_count;
    s32 f3C;
    char **attributes;
    s32 f44;
    u32 entity_length;
    char entity_name[8];
    s32 char_count;
    s32 line_count;
    s32 utf8_length;
    s32 utf8_count;
} XmlParser;

extern s32 xml_parser_grow_attributes(XmlParser *);
extern s32 libc_strcmp(const char *, const char *);
extern void *libc_memset(void *, s32, u32);
extern void *(*xml_allocate_callback[])(s32);

/* Runs a piece of XML text through the parser's state machine, checking UTF-8 and handing tags
   and character data to the callbacks. Returns 0, 1 if out of memory, or 2 on bad input. */
s32 xml_parse(XmlParser *parser, char *buf, s32 len) {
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
        if (parser->utf8_length) {
            if ((c & 0xC0) != 0x80) {
                return 2;
            }
            parser->utf8_count++;
            if (parser->utf8_count == parser->utf8_length) {
                parser->utf8_length = 0;
            }
            goto next;
        } else if (c & 0x80) {
            u8 mask;

            if ((c & 0x60) == 0x40) {
                parser->utf8_length = 2;
                mask = 0x1F;
            } else if ((c & 0x70) == 0x60) {
                parser->utf8_length = 3;
                mask = 0x0F;
            } else if ((c & 0x78) == 0x70) {
                parser->utf8_length = 4;
                mask = 0x07;
            } else if ((c & 0x7C) == 0x78) {
                parser->utf8_length = 5;
                mask = 0x03;
            } else if ((c & 0x7E) == 0x7C) {
                parser->utf8_length = 6;
                mask = 0x01;
            } else {
                return 2;
            }
            if ((c & mask) == 0) {
                return 2;
            }
            parser->utf8_count = 1;
            goto next;
        }

        switch (parser->state) {
        case 0:
            if (c == '&') {
                buf[pos] = 0;
                if (text_start < pos && parser->text_callback) {
                    err = parser->text_callback(parser->context, buf + text_start, pos - text_start);
                    if (err) {
                        return err;
                    }
                }
                parser->state = 11;
                parser->entity_length = 0;
                break;
            }
            if (c == '<') {
                if (text_start < pos && parser->text_callback) {
                    err = parser->text_callback(parser->context, buf + text_start, pos - text_start);
                    if (err) {
                        return err;
                    }
                }
                parser->in_tag = 1;
                parser->tag_start = buf - parser->buffer + pos;
                parser->state = 1;
            }
            break;
        case 1:
            parser->state = 2;
            if (c == '/') {
                parser->tag_kind = 1;
                parser->tag_start++;
                break;
            }
            if (c == '?') {
                parser->state = 27;
                break;
            }
            if (c == '!') {
                parser->state = 16;
                break;
            }
            parser->tag_kind = 0;
            break;
        case 2:
            if (c == ' ' || c == '\t' || c == '\r' || c == '\n') {
                buf[pos] = 0;
                if (parser->tag_kind == 1) {
                    parser->resume_state = 3;
                } else {
                    parser->resume_state = 4;
                }
                parser->state = 10;
                break;
            }
            if (c == '/') {
                if (parser->tag_kind == 1) {
                    return 2;
                }
                buf[pos] = 0;
                parser->tag_kind = 2;
                parser->state = 3;
                break;
            }
            if (c == '>') {
                parser->state = 3;
                again = 1;
            }
            break;
        case 3:
            if (c != '>') {
                return 2;
            }
            buf[pos] = 0;
            if (parser->element_callback) {
                char **atts;

                if (parser->attribute_count == 0) {
                    atts = NULL;
                } else {
                    atts = parser->attributes;
                }
                err = parser->element_callback(parser->context, parser->buffer + parser->tag_start + 1, atts, parser->tag_kind);
                if (err) {
                    return err;
                }
            }
            parser->attribute_count = 0;
            parser->f3C = 0;
            parser->in_tag = 0;
            parser->state = 0;
            text_start = pos + 1;
            break;
        case 4:
            if (c == '/') {
                parser->tag_kind = 2;
                parser->state = 3;
                break;
            }
            if (c == '>') {
                parser->state = 3;
                again = 1;
                break;
            }
            if (parser->attributes == NULL) {
                parser->attribute_capacity = 12;
                parser->attributes = xml_allocate_callback[0](0x60);
                if (parser->attributes == NULL) {
                    return 1;
                }
                libc_memset(parser->attributes, 0, 0x60);
                parser->attribute_count = 0;
            } else if (xml_parser_grow_attributes(parser)) {
                return 1;
            }
            parser->f3C = 1;
            parser->attributes[parser->attribute_count] = buf + pos;
            parser->state = 5;
            break;
        case 5:
            if (c == '=') {
                buf[pos] = 0;
                parser->state = 7;
            }
            break;
        case 6:
            if (c == '/') {
                parser->tag_kind = 2;
                if (xml_parser_grow_attributes(parser)) {
                    return 1;
                }
                parser->attributes[parser->attribute_count] = NULL;
                parser->state = 3;
                break;
            }
            if (c != '>') {
                parser->state = 4;
                again = 1;
                break;
            }
            if (xml_parser_grow_attributes(parser)) {
                return 1;
            }
            parser->state = 3;
            parser->attributes[parser->attribute_count] = NULL;
            again = 1;
            break;
        case 7:
            parser->attributes[parser->attribute_count + 1] = buf + pos + 1;
            if (c == '\'') {
                parser->state = 8;
                break;
            }
            if (c == '"') {
                parser->state = 9;
                break;
            }
            return 2;
        case 8:
            if (c == '\'') {
                buf[pos] = 0;
                parser->resume_state = 6;
                parser->state = 10;
                parser->attribute_count += 2;
            }
            break;
        case 9:
            if (c == '"') {
                buf[pos] = 0;
                parser->resume_state = 6;
                parser->state = 10;
                parser->attribute_count += 2;
            }
            break;
        case 10:
            if (c != ' ' && c != '\t' && c != '\r' && c != '\n') {
                parser->state = parser->resume_state;
                again = 1;
            }
            break;
        case 11:
            if (c == ';') {
                char t = '?';

                parser->entity_name[parser->entity_length] = 0;
                if (libc_strcmp(parser->entity_name, "amp") == 0) {
                    t = '&';
                } else if (libc_strcmp(parser->entity_name, "quot") == 0) {
                    t = '"';
                } else if (libc_strcmp(parser->entity_name, "apos") == 0) {
                    t = '\'';
                } else if (libc_strcmp(parser->entity_name, "lt") == 0) {
                    t = '<';
                } else if (libc_strcmp(parser->entity_name, "gt") == 0) {
                    t = '>';
                }
                buf[pos] = t;
                text_start = pos;
                parser->state = 0;
            } else {
                parser->entity_name[parser->entity_length++] = buf[pos];
                if (parser->entity_length > 7) {
                    return 2;
                }
            }
            break;
        case 12:
            if (c != '-') {
                return 2;
            }
            parser->state = 13;
            break;
        case 13:
            if (c == '-') {
                parser->state = 14;
            }
            break;
        case 14:
            if (c == '-') {
                parser->state = 15;
            } else {
                parser->state = 13;
            }
            break;
        case 15:
            if (c != '>') {
                return 2;
            }
            parser->state = 0;
            text_start = pos + 1;
            break;
        case 16:
            parser->in_tag = 0;
            if (c == '[') {
                parser->state = 18;
                break;
            }
            if (c == '-') {
                parser->state = 12;
                break;
            }
            parser->state = 17;
        case 17:
            if (c == '>') {
                parser->state = 0;
                text_start = pos + 1;
            }
            break;
        case 18:
            if (c == 'C') {
                parser->state = 19;
                break;
            }
            return 2;
        case 19:
            if (c != 'D') {
                return 2;
            }
            parser->state = 20;
            break;
        case 20:
            if (c != 'A') {
                return 2;
            }
            parser->state = 21;
            break;
        case 21:
            if (c != 'T') {
                return 2;
            }
            parser->state = 22;
            break;
        case 22:
            if (c != 'A') {
                return 2;
            }
            parser->state = 23;
            break;
        case 23:
            if (c != '[') {
                return 2;
            }
            parser->state = 24;
            text_start = pos + 1;
            break;
        case 24:
            if (c == ']') {
                parser->state = 25;
                if (parser->text_callback && text_start < pos) {
                    err = parser->text_callback(parser->context, buf + text_start, pos - text_start);
                    if (err) {
                        return err;
                    }
                }
            }
            break;
        case 25:
            if (c == ']') {
                parser->state = 26;
            } else {
                if (parser->text_callback) {
                    err = parser->text_callback(parser->context, "]", 1);
                    if (err) {
                        return err;
                    }
                }
                text_start = pos;
                parser->state = 24;
            }
            break;
        case 26:
            if (c == '>') {
                parser->state = 0;
                text_start = pos + 1;
            } else {
                if (parser->text_callback) {
                    err = parser->text_callback(parser->context, "]]", 2);
                    if (err) {
                        return err;
                    }
                }
                text_start = pos;
                parser->state = 24;
            }
            break;
        case 27:
            text_start = pos + 1;
            parser->in_tag = 0;
            if (c == '>') {
                parser->state = 0;
            }
            break;
        }
    next:
        if (!again) {
            pos++;
            parser->char_count++;
            if (c == '\n') {
                parser->line_count++;
            }
        }
    }

    err = 0;
    if (parser->text_callback && (parser->state == 0 || parser->state == 24) && text_start < pos) {
        err = parser->text_callback(parser->context, buf + text_start, pos - text_start);
    }
    return err;
}
