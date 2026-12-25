/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* C adapted from rac3 func_L39_004CC810 (L39); names from relocations vs retail. */
#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"


typedef struct S_004CC728 S_004CC728;

typedef struct { u8 pad[8]; void (*fn)(S_004CC728 *); } V_004CC728;

struct S_004CC728 { u8 pad[8]; V_004CC728 *vt; };

typedef struct { s32 num; void **data; } STACK_004CC810;
typedef struct { s32 length; s32 type; u8 *data; } ASN1_STRING_004CC810;
typedef struct { s32 pad0; void *object; ASN1_STRING_004CC810 *value; } NE_004CC810;
typedef struct { s32 pad0; STACK_004CC810 *entries; } NAME_004CC810;
typedef struct { s32 length; char *data; s32 max; } BUF_004CC810;

extern char D_004ACEC0[];
extern char hex_digits[];
extern void *func_L00_00516F10(void);
extern s32 func_L00_00516FC0(void *, s32);
extern void buf_mem_free(void *);
extern s32 obj_obj2nid(void *);
extern char *obj_nid2sn(s32);
extern s32 asn1_object_to_text(char *, s32, void *);
extern s32 libc_strlen(const char *);
extern void *libc_memcpy(void *, const void *, unsigned int);
extern void ERR_put_error(s32, s32, s32, s32, s32);
extern void crypto_free(void *);

/* Formats a certificate name as /field=value text, escaping unprintable bytes as \x hex. Writes
   into buf up to len bytes, or into a growing buffer when buf is 0; returns 0 on allocation
   failure. */
char *X509_NAME_oneline(NAME_004CC810 *name, char *buf, s32 buf_size) {
    NE_004CC810 *entry;
    s32 i;
    s32 n, prior_length, total_length, name_length, value_length, num, j, type;
    char *field_name;
    char *p;
    u8 *value_bytes;
    BUF_004CC810 *mem_buffer = 0;
    s32 keep_byte[4];
    char object_text[80];

    if (name == 0) {
        return D_004ACEC0;
    }
    if (buf == 0) {
        if ((mem_buffer = func_L00_00516F10()) == 0) goto err;
        if (!func_L00_00516FC0(mem_buffer, 200)) goto err;
        mem_buffer->data[0] = '\0';
        buf_size = 200;
    }

    buf_size--;
    total_length = 0;
    for (i = 0; i < name->entries->num; i++) {
        entry = name->entries->data[i];
        n = obj_obj2nid(entry->object);
        if ((n == 0) || ((field_name = obj_nid2sn(n)) == 0)) {
            asn1_object_to_text(object_text, sizeof(object_text), entry->object);
            field_name = object_text;
        }
        name_length = libc_strlen(field_name);

        type = entry->value->type;
        num = entry->value->length;
        value_bytes = entry->value->data;

        if ((type == 27) && ((num % 4) == 0)) {
            keep_byte[0] = keep_byte[1] = keep_byte[2] = keep_byte[3] = 0;
            for (j = 0; j < num; j++)
                if (value_bytes[j] != 0) keep_byte[j & 3] = 1;

            if (keep_byte[0] | keep_byte[1] | keep_byte[2])
                keep_byte[0] = keep_byte[1] = keep_byte[2] = keep_byte[3] = 1;
            else {
                keep_byte[0] = keep_byte[1] = keep_byte[2] = 0;
                keep_byte[3] = 1;
            }
        } else
            keep_byte[0] = keep_byte[1] = keep_byte[2] = keep_byte[3] = 1;

        for (value_length = j = 0; j < num; j++) {
            if (!keep_byte[j & 3]) continue;
            value_length++;
            if ((value_bytes[j] < ' ') || (value_bytes[j] > '~')) value_length += 3;
        }

        prior_length = total_length;
        total_length += 1 + name_length + 1 + value_length;
        if (mem_buffer != 0) {
            if (!func_L00_00516FC0(mem_buffer, total_length + 1)) goto err;
            p = &(mem_buffer->data[prior_length]);
        } else if (total_length > buf_size) {
            break;
        } else
            p = &(buf[prior_length]);
        *(p++) = '/';
        libc_memcpy(p, field_name, (unsigned int)name_length);
        p += name_length;
        *(p++) = '=';

        value_bytes = entry->value->data;

        for (j = 0; j < num; j++) {
            if (!keep_byte[j & 3]) continue;
            n = value_bytes[j];
            if ((n < ' ') || (n > '~')) {
                *(p++) = '\\';
                *(p++) = 'x';
                *(p++) = hex_digits[(n >> 4) & 0x0f];
                *(p++) = hex_digits[n & 0x0f];
            } else
                *(p++) = n;
        }
        *p = '\0';
    }
    if (mem_buffer != 0) {
        p = mem_buffer->data;
        crypto_free(mem_buffer);
    } else
        p = buf;
    return p;
err:
    ERR_put_error(11, 0xE6, 0x21, 0, 0);
    if (mem_buffer != 0) buf_mem_free(mem_buffer);
    return 0;
}
