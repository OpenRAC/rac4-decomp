/* cflags: @ee296 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/pal/game.h"

typedef struct {
    void *f00;
    void *f04;
    void *f08;
    u32 length;
} HmacKeyBuffers;

extern void lib_free(void *buffer);
extern void mem_set_checked(void *buffer, s32 fill, u32 length);

/* Wipes and frees the three key buffers (third, first, second); a null pointer is ignored.
   Returns 0. */
s32 cbc_iv_buffers_free(HmacKeyBuffers *key_buffers)
{
    if (key_buffers == NULL) {
        return 0;
    }
    if (key_buffers->f08 != NULL) {
        mem_set_checked(key_buffers->f08, 0, key_buffers->length);
        lib_free(key_buffers->f08);
    }
    if (key_buffers->f00 != NULL) {
        mem_set_checked(key_buffers->f00, 0, key_buffers->length);
        lib_free(key_buffers->f00);
    }
    if (key_buffers->f04 != NULL) {
        mem_set_checked(key_buffers->f04, 0, key_buffers->length);
        lib_free(key_buffers->f04);
    }
    return 0;
}
