/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/game.h"

// Two openers of a pair of streams: the source at +0x3C (opened one of two ways, by the mode
// at +0x68 in the second) and the destination at +0x10; both must report the same length,
// and the buffer at +0x70 is reallocated to twice that length.

typedef struct {
    char _p0[0x10];
    char cipher_slot[0x2C];
    char key_slot[0x2C];
    s32 chaining_mode;
    s32 buffered_length;
    void *block_buffer;
    s32 block_size;
} CipherSession;

extern s32 alg_key_slot_set_encrypt(void *, s32);
extern s32 alg_key_slot_set_decrypt(void *);
extern s32 alg_key_slot_get_length(void *, s32 *);
extern s32 alg_cipher_slot_set_encrypt(void *, s32, s32);
extern s32 alg_cipher_slot_set_decrypt(void *, s32, s32);
extern s32 alg_cipher_slot_get_length(void *, s32 *);
extern void mem_set_checked(void *, s32, s32);
extern void lib_free(void *);
extern void *lib_malloc(s32);

/* Sets the session key and cipher parameters for encryption, checks that both report the same
   block size (0x20C otherwise) and allocates a buffer of two blocks. Returns 0 or an error. */
s32 cipher_session_set_keys_encrypt(CipherSession *p, s32 key, s32 arg2, s32 arg3)
{
    s32 key_block_size;
    s32 cipher_block_size;
    s32 r;
    void *buf;

    r = alg_key_slot_set_encrypt(p->key_slot, key);
    if (r != 0) {
        return r;
    }
    r = alg_key_slot_get_length(p->key_slot, &key_block_size);
    if (r != 0) {
        return r;
    }
    r = alg_cipher_slot_set_encrypt(p->cipher_slot, arg2, arg3);
    if (r != 0) {
        return r;
    }
    r = alg_cipher_slot_get_length(p->cipher_slot, &cipher_block_size);
    if (r != 0) {
        return r;
    }
    if (cipher_block_size != key_block_size) {
        return 0x20C;
    }
    if (p->block_buffer != NULL) {
        mem_set_checked(p->block_buffer, 0, p->block_size * 2);
        lib_free(p->block_buffer);
    }
    p->block_size = cipher_block_size;
    buf = lib_malloc(cipher_block_size * 2);
    p->buffered_length = 0;
    p->block_buffer = buf;
    if (buf == NULL) {
        return 0x206;
    }
    return r;
}

/* Like the encryption setup, for decryption: chaining modes 4 to 7 still schedule the key for
   encryption. Checks that the block sizes match and allocates a buffer of two blocks. Returns 0
   or an error. */
s32 cipher_session_set_keys_by_mode(CipherSession *p, s32 key, s32 arg2, s32 arg3)
{
    s32 key_block_size;
    s32 cipher_block_size;
    s32 r;
    void *buf;

    if ((u32)(p->chaining_mode - 4) < 4) {
        r = alg_key_slot_set_encrypt(p->key_slot, key);
        if (r != 0) {
            return r;
        }
    } else {
        r = alg_key_slot_set_decrypt(p->key_slot);
        if (r != 0) {
            return r;
        }
    }
    r = alg_key_slot_get_length(p->key_slot, &key_block_size);
    if (r != 0) {
        return r;
    }
    r = alg_cipher_slot_set_decrypt(p->cipher_slot, arg2, arg3);
    if (r != 0) {
        return r;
    }
    r = alg_cipher_slot_get_length(p->cipher_slot, &cipher_block_size);
    if (r != 0) {
        return r;
    }
    if (cipher_block_size != key_block_size) {
        return 0x20C;
    }
    if (p->block_buffer != NULL) {
        mem_set_checked(p->block_buffer, 0, p->block_size * 2);
        lib_free(p->block_buffer);
    }
    p->block_size = cipher_block_size;
    buf = lib_malloc(cipher_block_size * 2);
    p->buffered_length = 0;
    p->block_buffer = buf;
    if (buf == NULL) {
        return 0x206;
    }
    return r;
}
