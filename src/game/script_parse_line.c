#include "common.h"
#include "names/game.h"

typedef struct {
    u8 pad00[0x38];
    u32 f38;
    s32 f3C;
} Word;

typedef struct {
    Word *f0;
    u32 f4;
} Words;

typedef struct {
    s32 f0;
    u8 *f4;
} ScriptReader;

/* One command of a line, with the texts that follow it. */
typedef struct {
    s32 f0;
    s32 f4;
    s32 has_number;
    f32 number;
    u8 *text;
    s32 text_size;
    u8 *name;
    s32 name_size;
    u8 *block;
    s32 block_size;
} ScriptCommand;

typedef struct {
    ScriptCommand *f0;
    u32 f4;
} ScriptCommandList;

extern u8 *text_read_line(u8 *, u8 *, u32);
extern u8 *script_match_keyword(u8 *, Words *, s32 *);
extern u8 *string_parse_float(u8 *, f32 *);

/* Whether a character can start a name. */
#define IS_LETTER(c) (((c) >= 'A' && (c) <= 'Z') || ((c) >= 'a' && (c) <= 'z') || (c) == '_')
/* Whether a character is a digit. */
#define IS_DIGIT(c) ((c) >= '0' && (c) <= '9')

/* Empties command n. */
#define CLEAR(n) \
    out->f0[n].f4 = -1; \
    out->f0[n].number = 0.0f; \
    out->f0[n].f0 = 0; \
    out->f0[n].has_number = 0; \
    out->f0[n].text = 0; \
    out->f0[n].text_size = 0; \
    out->f0[n].name = 0; \
    out->f0[n].name_size = 0; \
    out->f0[n].block = 0; \
    out->f0[n].block_size = 0;

/* Reads one line of a script: splits it into words, numbers, signs and texts, then builds the list of commands from them. */
s32 script_parse_line(ScriptReader *reader, Words *words, ScriptCommandList *out) {
    u8 line[256];
    u8 kinds[256];
    f32 values[256];
    u8 *quotes[256];
    s32 quoteSizes[256];
    u8 *names[256];
    s32 nameSizes[256];
    u8 *blocks[256];
    s32 blockSizes[256];
    s32 word;
    f32 number;
    u8 *s;
    u32 count;
    u32 i;
    s32 filled;
    s32 named;

    if (*reader->f4 == 0) {
        return 0;
    }
    s = reader->f4;
    reader->f4 = text_read_line(s, line, sizeof(line));
    count = 0;
    while (s < reader->f4) {
        while (*s == ' ') {
            s++;
        }
        if (*s == ';') {
            s++;
            while (*s != ';' && s < reader->f4) {
                s++;
            }
            if (s >= reader->f4) {
                break;
            }
            if (*s == ';') {
                s++;
            }
        }
        quotes[count] = 0;
        quoteSizes[count] = 0;
        names[count] = 0;
        nameSizes[count] = 0;
        blocks[count] = 0;
        blockSizes[count] = 0;
        if (IS_LETTER(*s)) {
            s = script_match_keyword(s, words, &word);
            if (word >= 0) {
                kinds[count] = 0;
                values[count] = word;
                count++;
            }
            continue;
        }
        if (IS_DIGIT(*s) || *s == '.' || *s == '-') {
            number = 0.0f;
            s = string_parse_float(s, &number);
            kinds[count] = 1;
            values[count] = number;
            count++;
            continue;
        }
        switch (*s) {
        case 0:
            break;
        case '(': {
            u8 *p = s + 1;

            if (IS_LETTER(*p)) {
                names[count] = p;
                while (IS_LETTER(*p) || IS_DIGIT(*p) || *p == '.' || *p == '-' || *p == ' ') {
                    p++;
                    nameSizes[count]++;
                }
            }
        }
        /* fall through */
        case ')':
            kinds[count] = 2;
            values[count] = 1.0f;
            count++;
            s++;
            break;
        case '[':
        case ']':
            kinds[count] = 2;
            values[count] = 2.0f;
            count++;
            s++;
            break;
        case '<':
        case '>':
            kinds[count] = 2;
            values[count] = 3.0f;
            count++;
            s++;
            break;
        case '"':
            kinds[count] = 3;
            quotes[count] = s + 1;
            s++;
            while (*s != '"' && *s != 0) {
                if (*s == '\\' && s[1] == '"') {
                    s += 2;
                    quoteSizes[count] += 2;
                } else {
                    s++;
                    quoteSizes[count]++;
                }
            }
            count++;
            if (*s == '"') {
                s++;
            }
            break;
        case '{':
            kinds[count] = 4;
            blocks[count] = s + 1;
            s++;
            while (*s != '}' && *s != 0) {
                s++;
                blockSizes[count]++;
            }
            count++;
            if (*s == '}') {
                s++;
            }
            break;
        default:
            s++;
            break;
        }
    }
    if (reader->f4 < s) {
        reader->f4 = s;
    }
    out->f4 = 0;
    named = 0;
    filled = 0;
    CLEAR(0)
    for (i = 0; i < count; i++) {
        switch (kinds[i]) {
        case 0:
            out->f0[out->f4].f4 = values[i];
            if (!named) {
                filled = 1;
            }
            break;
        case 1:
            out->f0[out->f4].number = values[i];
            out->f0[out->f4].has_number = 1;
            if (!named) {
                filled = 1;
            }
            break;
        case 2:
            if (named) {
                named = 0;
                out->f0[out->f4].f0 = values[i];
                filled = 1;
            } else {
                named = 1;
                out->f0[out->f4].name = names[i];
                out->f0[out->f4].name_size = nameSizes[i];
            }
            break;
        case 3:
            out->f0[out->f4].text = quotes[i];
            out->f0[out->f4].text_size = quoteSizes[i];
            if (!named) {
                filled = 1;
            }
            break;
        case 4:
            out->f0[out->f4].block = blocks[i];
            out->f0[out->f4].block_size = blockSizes[i];
            if (!named) {
                filled = 1;
            }
            break;
        }
        if (filled) {
            filled = 0;
            out->f4++;
            CLEAR(out->f4)
        }
    }
    return 1;
}
