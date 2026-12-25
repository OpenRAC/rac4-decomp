/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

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

extern s32 ERR_put_error(s32 lib, s32 func, s32 reason, s32 file, s32 line);
extern void *func_L00_00516F10(void);
extern s32 func_L00_005174C0(void *, s32);
extern void buf_mem_free(void *arg0);
extern s32 obj_obj2nid(void *arg0);
extern s32 obj_nid2sn(u32 index);
extern s32 func_L00_00515AA0(s8 *arg0, s32 arg1, void *arg2);
extern void crypto_free(void *memory);
extern u32 libc_strlen(const char *string);
extern void *libc_memcpy(void *dest, const void *source, u32 size);

extern char hex_digits[];
extern char D_004ACEC0[];

/* Formats a certificate name as /field=value text, escaping unprintable bytes as \x hex. Writes
   into buf up to len bytes, or into a growing buffer when buf is 0; returns 0 on allocation
   failure. */
char *X509_NAME_oneline(Name *name, char *buf, s32 buf_size)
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
        buf_size = 200;
    }

    buf_size--;
    total = 0;
    for (i = 0; i < name->entries->num; i++) {
        entry = name->entries->data[i];
        n = obj_obj2nid(entry->object);
        if (n == 0 || (key = (const char *)obj_nid2sn(n)) == NULL) {
            func_L00_00515AA0((s8 *)name_text, sizeof(name_text), entry->object);
            key = name_text;
        }
        key_len = libc_strlen(key);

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
        } else if (total > buf_size) {
            break;
        } else {
            p = &buf[start];
        }
        *p++ = '/';
        libc_memcpy(p, key, key_len);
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
                *p++ = hex_digits[(n >> 4) & 0x0f];
                *p++ = hex_digits[n & 0x0f];
            } else {
                *p++ = n;
            }
        }
        *p = '\0';
    }
    if (grown != NULL) {
        p = grown->data;
        crypto_free(grown);
    } else {
        p = buf;
    }
    return p;

err:
    ERR_put_error(11, 0xE6, 0x21, 0, 0);
    if (grown != NULL) {
        buf_mem_free(grown);
    }
    return NULL;
}
