/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/game.h"

typedef struct {
    char _p0[0x30];
    void *buffer;
    u32 block_size;
    s32 used;
    u32 capacity;
} RsaBlockBuffer;

extern s32 alg_vt14_call_checked(RsaBlockBuffer *, u32 *);
extern void mem_set_checked(void *, s32, u32);
extern void *lib_realloc(void *, u32);

/* Resizes the block buffer to the key's modulus size; with trim the usable length is 11 bytes
   less, for padding. Returns 0, 0x217 for a key under 12 bytes or 0x206 when out of memory. */
s32 rsa_set_block_size(RsaBlockBuffer *rsa, s32 trim)
{
    u32 size;
    s32 error;
    void *buffer;

    error = alg_vt14_call_checked(rsa, &size);
    if (error != 0) {
        return error;
    }
    if (size < 0xC) {
        return 0x217;
    }
    rsa->capacity = trim ? size - 0xB : size;
    rsa->used = 0;
    mem_set_checked(rsa->buffer, 0, rsa->block_size);
    buffer = lib_realloc(rsa->buffer, size);
    rsa->buffer = buffer;
    if (buffer == NULL) {
        rsa->block_size = 0;
        return 0x206;
    }
    rsa->block_size = size;
    return 0;
}
