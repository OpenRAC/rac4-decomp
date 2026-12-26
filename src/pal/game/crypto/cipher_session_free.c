/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/game.h"

typedef struct {
    char _p0[0x10];
    char cipher_slot[0x2C];
    char key_slot[0x34];
    void *block_buffer;
    s32 block_size;
} CipherSession;

extern void alg_cipher_slot_free(void *);
extern void alg_key_slot_free(void *);
extern void mem_set_checked(void *, s32, s32);
extern void lib_free(void *);

/* Releases both slots of a cipher session and wipes and frees its block buffer. */
void cipher_session_free(CipherSession *object)
{
    alg_cipher_slot_free(object->cipher_slot);
    alg_key_slot_free(object->key_slot);
    if (object->block_buffer != NULL) {
        mem_set_checked(object->block_buffer, 0, object->block_size * 2);
        lib_free(object->block_buffer);
    }
}
