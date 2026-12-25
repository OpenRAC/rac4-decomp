/* cflags: @ee29 -O2 -G0 -ffast-math -Wuninitialized */
#include "common.h"
#include "names/levels.h"
extern void ERR_put_error(int, int, int, int, int);
extern void *crypto_malloc(unsigned int);
extern int ssl2_grow_read_buffer(void *, int);
typedef struct Inner { int pad[12]; int ready; void *value; } Inner;
typedef struct Outer { char pad[80]; Inner *inner; char pad2[188]; unsigned int size; int other; } Outer;
/* Sizes the read buffer and allocates the write buffer of an SSLv2 connection. Returns 1, or 0
   with an error. */
int ssl2_setup_buffers(Outer *ssl)
{
    void *buffer;
    unsigned int size;
    if (!ssl->inner->ready && !ssl2_grow_read_buffer(ssl, ssl->other)) goto fail;
    if (ssl->inner->value) goto success;
    size = ssl->size;
    if (size - 1 > 0x8000) { ssl->size = 0x8001; size = 0x8001; }
    buffer = crypto_malloc(size);
    if (!buffer) goto fail;
    ssl->inner->value = buffer;
success:
    return 1;
fail:
    ERR_put_error(20, 219, 33, 0, 0);
    return 0;
}
