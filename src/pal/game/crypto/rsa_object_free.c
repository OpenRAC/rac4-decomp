/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/game.h"

typedef struct {
    char _p0[0x30];
    void *buffer;
    s32 block_size;
} RsaCipher;

extern void mem_set_checked(void *, s32, s32);
extern void lib_free(void *);
extern void rsa_object_release_buffer(RsaCipher *);

/* Wipes and frees the RSA block buffer, then releases the base object. */
void rsa_object_free(RsaCipher *rsa)
{
    mem_set_checked(rsa->buffer, 0, rsa->block_size);
    lib_free(rsa->buffer);
    rsa_object_release_buffer(rsa);
}
