/* cflags: @ee296 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct {
    void *f00;
    void *f04;
    void *f08;
    u32 length;
} PalRecordBuffers;

typedef struct {
    const void *data;
    u32 length;
} PalRecordBytes;

extern void *lib_malloc(u32 length);
extern void lib_free(void *buffer);
extern void mem_copy_checked_mp_menu(void *destination, const void *source, u32 length);
extern void mem_set_checked_mp_menu(void *buffer, s32 fill, u32 length);

s32 hmac_key_buffers_init(PalRecordBuffers *buffers, s32 option, const PalRecordBytes *bytes)
{
    u32 length = bytes->length;

    buffers->length = length;
    buffers->f00 = lib_malloc(length);
    if (buffers->f00 == NULL) {
        return 0x10;
    }
    buffers->f04 = lib_malloc(length);
    if (buffers->f04 == NULL) {
        return 0x10;
    }
    buffers->f08 = lib_malloc(length);
    if (buffers->f08 == NULL) {
        return 0x10;
    }
    mem_copy_checked_mp_menu(buffers->f00, bytes->data, length);
    mem_copy_checked_mp_menu(buffers->f04, bytes->data, length);
    return 0;
}

s32 hmac_key_buffers_free(PalRecordBuffers *buffers)
{
    if (buffers == NULL) {
        return 0;
    }
    if (buffers->f08 != NULL) {
        mem_set_checked_mp_menu(buffers->f08, 0, buffers->length);
        lib_free(buffers->f08);
    }
    if (buffers->f00 != NULL) {
        mem_set_checked_mp_menu(buffers->f00, 0, buffers->length);
        lib_free(buffers->f00);
    }
    if (buffers->f04 != NULL) {
        mem_set_checked_mp_menu(buffers->f04, 0, buffers->length);
        lib_free(buffers->f04);
    }
    return 0;
}

s32 des_method_decrypt_schedule_size(u32 *size)
{
    *size = 0x80;
    return 0;
}
