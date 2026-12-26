/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/game.h"

typedef struct {
    char _p0[0x30];
    char *buffer;
    char _p34[4];
    u32 used;
    u32 capacity;
} RsaObject;

extern void mem_copy_checked(void *, void *, u32);

/* Appends length bytes to the RSA block buffer, or returns 0x20D if they do not fit; the written
   count is always 0. */
s32 rsa_buffer_append(RsaObject *rsa, s32 arg1, s32 *written, s32 arg3, void *data, u32 length)
{
    *written = 0;
    if (rsa->used + length > rsa->capacity) {
        return 0x20D;
    }
    mem_copy_checked(rsa->buffer + rsa->used, data, length);
    rsa->used += length;
    return 0;
}
