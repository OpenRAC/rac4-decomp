/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"

/* Adapted from OpenRAC/rac3-decomp 5ba01ef347dc45bc973e5e06170416cf52729c35,
 * src/levels/39_multiplayer_menu/Type1.c (func_L39_004FA5B0). */
typedef struct { s32 len; void *data; } BufMem;
typedef struct { s32 pad0; s32 pad4; s32 modified; BufMem *bytes; } X509Name;
s32 i2d_X509_NAME_entries(X509Name *);
extern void *libc_memcpy(void *, const void *, unsigned int);
/* Encodes a distinguished name from its cached DER bytes, rebuilding them first when the name
   was modified. Returns the length or a negative error. */
s32 i2d_X509_NAME(X509Name *name, u8 **out) {
    s32 length;
    BufMem *bytes;
    if (name == 0) {
        return 0;
    }
    if (name->modified != 0) {
        length = i2d_X509_NAME_entries(name);
        if (length < 0) {
            return length;
        }
    }
    bytes = name->bytes;
    length = bytes->len;
    if (out != 0) {
        libc_memcpy(*out, bytes->data, length);
        *out += length;
    }
    return length;
}
