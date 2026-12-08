/* cflags: @ee29 -O2 -G0 */
#include "common.h"

typedef struct {
    s32 length;
    char *data;
    s32 max;
} Buffer;

typedef struct {
    s32 num;
    void **data;
} List;

typedef struct {
    s32 pad0;
    List *entries;
} Name;

typedef struct {
    s32 length;
    s32 type;
    u8 *data;
} String;

typedef struct {
    s32 pad0;
    void *object;
    String *value;
} Entry;

extern s32 func_L00_004F84C8(s32 lib, s32 func, s32 reason, s32 file, s32 line);
extern void *func_L00_00516F10(void);
extern s32 func_L00_005174C0(void *, s32);
extern void func_L00_00516F68(void *arg0);
extern s32 func_L00_0051CA88(void *arg0);
extern s32 func_L00_0051C910(u32 index);
extern s32 func_L00_00515AA0(s8 *arg0, s32 arg1, void *arg2);
extern void func_L00_004FB228(void *memory);
extern u32 func_0011AB04(const char *string);
extern void *func_0011A370(void *dest, const void *source, u32 size);

extern char D_00499E30[];
extern char D_004ACEC0[];

/* Writes the entries of a name as "/key=value" pairs into buf, or into a new buffer when buf is NULL. */
char *func_L00_00508B10(Name *name, char *buf, s32 len)
{
    Entry *entry;
    s32 i;
    s32 n, start, total, key_len, value_len, num, j, type;
    const char *key;
    char *p;
    u8 *bytes;
    Buffer *grown = NULL;
    s32 keep[4];
    char name_text[80];

    if (name == NULL) {
        return D_004ACEC0;
    }
    if (buf == NULL) {
        if ((grown = func_L00_00516F10()) == NULL) {
            goto err;
        }
        if (!func_L00_005174C0(grown, 200)) {
            goto err;
        }
        grown->data[0] = '\0';
        len = 200;
    }

    len--;
    total = 0;
    for (i = 0; i < name->entries->num; i++) {
        entry = name->entries->data[i];
        n = func_L00_0051CA88(entry->object);
        if (n == 0 || (key = (const char *)func_L00_0051C910(n)) == NULL) {
            func_L00_00515AA0((s8 *)name_text, sizeof(name_text), entry->object);
            key = name_text;
        }
        key_len = func_0011AB04(key);

        type = entry->value->type;
        num = entry->value->length;
        bytes = entry->value->data;
        /* Type 27 with a length that is a multiple of 4: keep only every fourth byte when the other three are all zero. */
        if (type == 27 && (num % 4) == 0) {
            keep[0] = keep[1] = keep[2] = keep[3] = 0;
            for (j = 0; j < num; j++) {
                if (bytes[j] != 0) {
                    keep[j & 3] = 1;
                }
            }
            if (keep[0] | keep[1] | keep[2]) {
                keep[0] = keep[1] = keep[2] = keep[3] = 1;
            } else {
                keep[0] = keep[1] = keep[2] = 0;
                keep[3] = 1;
            }
        } else {
            keep[0] = keep[1] = keep[2] = keep[3] = 1;
        }

        for (value_len = j = 0; j < num; j++) {
            if (!keep[j & 3]) {
                continue;
            }
            value_len++;
            if (bytes[j] < ' ' || bytes[j] > '~') {
                value_len += 3;
            }
        }

        start = total;
        total += 1 + key_len + 1 + value_len;
        if (grown != NULL) {
            if (!func_L00_005174C0(grown, total + 1)) {
                goto err;
            }
            p = &grown->data[start];
        } else if (total > len) {
            break;
        } else {
            p = &buf[start];
        }
        *p++ = '/';
        func_0011A370(p, key, key_len);
        p += key_len;
        *p++ = '=';

        bytes = entry->value->data;
        for (j = 0; j < num; j++) {
            if (!keep[j & 3]) {
                continue;
            }
            n = bytes[j];
            if (n < ' ' || n > '~') {
                *p++ = '\\';
                *p++ = 'x';
                *p++ = D_00499E30[(n >> 4) & 0x0f];
                *p++ = D_00499E30[n & 0x0f];
            } else {
                *p++ = n;
            }
        }
        *p = '\0';
    }
    if (grown != NULL) {
        p = grown->data;
        func_L00_004FB228(grown);
    } else {
        p = buf;
    }
    return p;

err:
    func_L00_004F84C8(11, 0xE6, 0x21, 0, 0);
    if (grown != NULL) {
        func_L00_00516F68(grown);
    }
    return NULL;
}
