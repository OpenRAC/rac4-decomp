#include "common.h"
#include "names/core.h"
#include "names/game.h"

extern s32 libc_strncmp(char *, char *, s32);

typedef struct {
    u8 pad0[0x38];
    u32 name_length;
    s32 value;
} ScriptKeyword;

typedef struct {
    ScriptKeyword *entries;
    u32 count;
} ScriptKeywordTable;

/* matches a name prefix against a table and skips identifier characters */
u8 *script_match_keyword(u8 *name, ScriptKeywordTable *t, s32 *out) {
    u32 i;
    u32 best = 0;
    s32 c;
    s32 under;
    s32 dot;
    s32 dash;

    *out = -1;
    for (i = 0; i < t->count; i++) {
        if (best < t->entries[i].name_length && libc_strncmp((char *)name, (char *)&t->entries[i], t->entries[i].name_length) == 0) {
            best = t->entries[i].name_length;
            *out = t->entries[i].value;
        }
    }
    under = '_';
    dot = '.';
    dash = '-';
    for (c = *name; (u32)(c - 'A') < 26 || (u32)(c - 'a') < 26 || (u8)c == under || (u32)(c - '0') < 10 || (u8)c == dot || (u8)c == dash; c = *name) {
        name++;
    }
    return name;
}
