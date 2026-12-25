/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/game.h"

typedef struct {
    char _p0[0x10];
    char f10[0x10];
} Context;

extern void dnas_cipher_decrypt_in_place(void *, Context *, void *, u32);
extern void dnas_cipher_decrypt_key16(void *, Context *, void *, void *, u32);

/* Decrypts length bytes from input to output with the key in context and the IV at its offset
   0x10, in place when the two buffers are the same. Returns 0. */
s32 dnas_decrypt_buffer(Context *context, u32 length, void *input, void *output)
{
    if (input == output) {
        dnas_cipher_decrypt_in_place(output, context, context->f10, length >> 4);
    } else {
        dnas_cipher_decrypt_key16(input, context, output, context->f10, length >> 4);
    }
    return 0;
}
