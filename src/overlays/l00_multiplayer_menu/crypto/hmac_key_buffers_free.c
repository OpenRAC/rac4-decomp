/* cflags: @ee296 -O2 -G0 -fno-strict-aliasing */
/* C from the PAL source L00_00531350 (same code), renamed to the US addresses retail uses. */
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
} PalRecordBytes;

extern void *lib_malloc(u32 length);
extern void lib_free(void *buffer);
extern void func_L00_00533820(void *destination, const void *source, u32 length);
extern void mem_set_checked_mp_menu(void *buffer, s32 fill, u32 length);


/* Wipes and frees the three key buffers (third, first, second); a null pointer is ignored.
   Returns 0. */
s32 hmac_key_buffers_free(HmacKeyBuffers *key_buffers)
{
    if (key_buffers == NULL) {
        return 0;
    }
    if (key_buffers->f08 != NULL) {
        mem_set_checked_mp_menu(key_buffers->f08, 0, key_buffers->length);
        lib_free(key_buffers->f08);
    }
    if (key_buffers->f00 != NULL) {
        mem_set_checked_mp_menu(key_buffers->f00, 0, key_buffers->length);
        lib_free(key_buffers->f00);
    }
    if (key_buffers->f04 != NULL) {
        mem_set_checked_mp_menu(key_buffers->f04, 0, key_buffers->length);
        lib_free(key_buffers->f04);
    }
    return 0;
}
