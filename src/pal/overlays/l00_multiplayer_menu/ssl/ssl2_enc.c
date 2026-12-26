/* cflags: @ee29 -O2 -G0 */
#include "pal/menu_state.h"
#include "pal/menu_buffer_handle.h"
#include "names/pal/levels.h"

/* Encrypts or decrypts the current record in place, using the write or read cipher and rounding
   the length up to 8 for 8-byte blocks. Does nothing without a cipher. */
void ssl2_enc(MenuState *owner, s32 alternate)
{
    PalMenuBufferHandle *handle;
    u64 length;
    u8 *buffer;

    if (alternate) {
        handle = owner->f7C;
        length = owner->f50->f4C;
    } else {
        handle = owner->f70;
        length = owner->f50->f44;
    }
    if (handle != NULL) {
        if (evp_cipher_ctx_block_size(handle) == 8) {
            length = ((length + 7) >> 3) << 3;
        }
        buffer = owner->f50->f5C;
        func_L00_00540D40(handle, buffer, buffer, (s32)length);
    }
}
