/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "pal/menu_buffer_handle.h"

void func_L00_00540D40(PalMenuBufferHandle *handle, u8 *source, u8 *output, s32 length)
{
    handle->methods->process(handle, source, output, length);
}
