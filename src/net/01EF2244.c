/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"

typedef struct {
    char *key;
    char *value;
} Param;

extern void func_0011A518(void *, s32, s32);
extern s32 func_01F0682C(char *, char *, s32);
extern void func_01F0C090(char *, s32);
extern void func_01EF24D4(void *, s32);
extern char D_0019C5D8[];

/* The key or the value of pair i, from the address of the first one. */
static __inline__ char **field_of(char **first, u32 i) {
    return first + i * 2;
}

/* Writes up to 128 key=value pairs into the buffer, joined by '&'. Returns 0 when they do not fit. */
s32 func_01EF2244(Param *params, char *out, s32 size) {
    char *p;
    char **key;
    char **value;
    u32 i;

    func_0011A518(out, 0, size);
    p = out;
    i = 0;
next:
    key = field_of(&params->key, i);
    if (*key == 0) {
        goto done;
    }
    value = field_of(&params->value, i);
    i++;
    if (*value == 0) {
        goto done;
    }
    if (p != out) {
        *p++ = '&';
    }
    p += func_01F0682C(*key, p, size - (p - out));
    *p++ = '=';
    p += func_01F0682C(*value, p, size - (p - out));
    if (size < p - out) {
        func_01F0C090(D_0019C5D8, 0x4F);
        return 0;
    }
    if (i < 0x80) {
        goto next;
    }
done:
    func_01EF24D4(params, 0);
    return 1;
}
