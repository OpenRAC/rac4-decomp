/* cflags: @ee296 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    void *f00;
    void *f04;
    void *f08;
    u32 length;
} HmacKeyBuffers;

typedef struct {
    const void *data;
    u32 length;
} HmacKeySource;

extern void *lib_malloc(u32 length);
extern void mem_copy_checked_mp_menu(void *destination, const void *source, u32 length);

/* Allocates three buffers of the key's length and copies the key into the first two. Returns 0,
   or 0x10 when out of memory. */
s32 hmac_key_buffers_init(HmacKeyBuffers *key_buffers, s32 unused, const HmacKeySource *key)
{
    u32 length = key->length;

    key_buffers->length = length;
    key_buffers->f00 = lib_malloc(length);
    if (key_buffers->f00 == NULL) {
        return 0x10;
    }
    key_buffers->f04 = lib_malloc(length);
    if (key_buffers->f04 == NULL) {
        return 0x10;
    }
    key_buffers->f08 = lib_malloc(length);
    if (key_buffers->f08 == NULL) {
        return 0x10;
    }
    mem_copy_checked_mp_menu(key_buffers->f00, key->data, length);
    mem_copy_checked_mp_menu(key_buffers->f04, key->data, length);
    return 0;
}
