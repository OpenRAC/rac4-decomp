/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "pal/l00_hash_table.h"
#include "pal/menu_buffer_handle.h"
#include "names/pal/core.h"
#include "names/pal/levels.h"

extern void *libc_memset(void *, s32, u32);
extern s32 func_L00_0051C998(s32 mode);

s32 func_L00_0051ABE8(PalMenuBufferHandle *handle)
{
    return handle->methods->f08;
}

s32 func_L00_0051AC08(PalMenuBufferHandle *handle)
{
    return handle->methods->f04;
}

void func_L00_0051ACB8(PalMenuBufferHandle *handle)
{
    if (handle->data != NULL) {
        libc_memset(handle->data, 0, handle->length);
        crypto_free(handle->data);
    }
    crypto_free(handle);
}

void func_L00_0051AE90(void)
{
    func_L00_0051C998(2);
    func_L00_0051C998(1);
}

void func_L00_0051AEF0(void *buffer)
{
    if (buffer != NULL) {
        crypto_free(buffer);
    }
}
