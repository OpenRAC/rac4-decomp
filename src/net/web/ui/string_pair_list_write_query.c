/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct {
    char *key;
    char *value;
} Param;

extern void libc_memset(void *, s32, s32);
extern s32 url_escape_string(char *, char *, s32);
extern void assert_fail(char *, s32);
extern void string_pair_list_clear(void *, s32);
extern char str_cquery_params_cpp[];

/* The key or the value of pair i, from the address of the first one. */
static __inline__ char **field_of(char **first, u32 i) {
    return first + i * 2;
}

/* Writes up to 128 key=value pairs into the buffer, joined by '&'. Returns 0 when they do not fit. */
s32 string_pair_list_write_query(Param *params, char *out, s32 size) {
    char *p;
    char **key;
    char **value;
    u32 i;

    libc_memset(out, 0, size);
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
    p += url_escape_string(*key, p, size - (p - out));
    *p++ = '=';
    p += url_escape_string(*value, p, size - (p - out));
    if (size < p - out) {
        assert_fail(str_cquery_params_cpp, 0x4F);
        return 0;
    }
    if (i < 0x80) {
        goto next;
    }
done:
    string_pair_list_clear(params, 0);
    return 1;
}
