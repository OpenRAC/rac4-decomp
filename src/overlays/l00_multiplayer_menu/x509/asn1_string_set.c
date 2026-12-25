/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"

typedef struct {
    s32 length;
    s32 type;
    u8 *data;
    s32 fC;
    s64 flags;
} Asn1String;

void *crypto_malloc(s32);
void *func_004FAD00(void *, s32, s32);
s32 libc_strlen(u8 *);
s32 libc_memcpy(u8 *, u8 *, s32);

/* Sets a string's contents, growing its buffer and adding a terminating zero; a negative length
   means strlen of the source. Returns 1, or 0 on failure. */
s32 ASN1_STRING_set(Asn1String *string, u8 *data, s32 length) {
    s32 new_length = length;
    u8 *buffer;
    u8 *old_buffer;

    if (new_length < 0) {
        if (data == 0)
            return 0;
        new_length = libc_strlen(data);
    }
    buffer = string->data;
    if (string->length >= new_length) {
        old_buffer = buffer;
        if (buffer != 0)
            goto store;
    } else {
        old_buffer = buffer;
    }
    if (buffer == 0)
        string->data = crypto_malloc(new_length + 1);
    else
        string->data = func_004FAD00(buffer, new_length + 1, 0);
    buffer = string->data;
    if (buffer == 0) {
        string->data = old_buffer;
        return 0;
    }
store:
    string->length = new_length;
    if (data != 0) {
        libc_memcpy(buffer, data, new_length);
        string->data[new_length] = 0;
    }
    string->flags = 0;
    return 1;
}
