/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "pal/l00_hash_table.h"
#include "pal/menu_buffer_handle.h"
#include "names/pal/core.h"
#include "names/pal/levels.h"

extern void *libc_memset(void *, s32, u32);
extern s32 obj_name_cleanup(s32 mode);

s32 evp_md_ctx_size(PalMenuBufferHandle *handle)
{
    return handle->methods->f08;
}

s32 evp_cipher_ctx_block_size(PalMenuBufferHandle *handle)
{
    return handle->methods->f04;
}

void evp_md_ctx_free(PalMenuBufferHandle *handle)
{
    if (handle->data != NULL) {
        libc_memset(handle->data, 0, handle->length);
        crypto_free(handle->data);
    }
    crypto_free(handle);
}

void evp_cleanup(void)
{
    obj_name_cleanup(2);
    obj_name_cleanup(1);
}

void crypto_free_if_set(void *buffer)
{
    if (buffer != NULL) {
        crypto_free(buffer);
    }
}
