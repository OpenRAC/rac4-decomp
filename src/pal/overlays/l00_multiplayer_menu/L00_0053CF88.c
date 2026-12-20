/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* C adapted from OpenRAC/rac3-decomp func_L39_00500C78. */
#include "common.h"

extern void *func_L00_004FACD8(s32 size);
extern void func_L00_004FB228(void *p);
extern void func_L00_004F84C8(s32, s32, s32, s32, s32);
extern s32 func_0011AB04(const char *);
extern s32 func_0011AE00(const char *, const char *, s32);
extern char *func_0011AFC8(char *, const char *, s32);
extern void *memcpy(void *, const void *, s32);

typedef struct S {
    s32 unk0;
    s32 count;
    char **names;
    s32 *values;
    s32 capacity;
} S;

s32 func_L00_0053CF88(void *p0, s32 a1, s32 value) {
    S *self = p0;
    char *str = (char *)a1;
    char *cur;
    char *tok;
    char *start;
    s32 len;
    s32 i;
    char **names;
    s32 *values;

    if (str == 0 || func_0011AB04(str) == 0) {
        return 0;
    }
    cur = str;
    tok = cur;
    for (;;) {
        goto test;
    adv:
        cur++;
    test:
        if (*cur != ':' && *cur != 0) {
            goto adv;
        }
        start = tok;
        len = cur - start;
        tok = cur + 1;
        if (len == 0) {
            continue;
        }
        for (i = 0; i < self->count; i++) {
            func_0011AE00(self->names[i], start, len);
        }
        if (self->capacity < self->count + 1) {
            self->capacity += 10;
            names = func_L00_004FACD8(self->capacity * 4);
            values = func_L00_004FACD8(self->capacity * 4);
            if (names == 0 || values == 0) {
                func_L00_004F84C8(0xB, 0xD5, 0x21, 0, 0);
                return 0;
            }
            memcpy(names, self->names, (self->capacity - 10) * 4);
            memcpy(values, self->values, (self->capacity - 10) * 4);
            if (self->names != 0) {
                func_L00_004FB228(self->names);
            }
            if (self->values != 0) {
                func_L00_004FB228(self->values);
            }
            self->names = names;
            self->values = values;
        }
        self->values[self->count] = value;
        self->names[self->count] = func_L00_004FACD8(len + 1);
        if (self->names[self->count] == 0) {
            return 0;
        }
        func_0011AFC8(self->names[self->count], start, len);
        self->names[self->count][len] = 0;
        self->count++;
        if (*cur == 0) {
            break;
        }
        goto adv;
    }
    return 1;
}
