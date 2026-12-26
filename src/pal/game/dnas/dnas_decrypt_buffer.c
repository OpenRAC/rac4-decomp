/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/game.h"

typedef struct {
    char _p0[0x10];
    char iv[0x10];
} DnasCipherContext;

extern void dnas_cipher_decrypt_in_place(void *, DnasCipherContext *, void *, u32);
extern void dnas_cipher_decrypt_key16(void *, DnasCipherContext *, void *, void *, u32);

/* Decrypts length bytes from input to output with the key in context and the IV at its offset
   0x10, in place when the two buffers are the same. Returns 0. */
s32 dnas_decrypt_buffer(DnasCipherContext *context, u32 length, void *input, void *output)
{
    if (input == output) {
        dnas_cipher_decrypt_in_place(output, context, context->iv, length >> 4);
    } else {
        dnas_cipher_decrypt_key16(input, context, output, context->iv, length >> 4);
    }
    return 0;
}
