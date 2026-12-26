/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

typedef struct {
    char pad0[0x184];
    s32 key_block_length;
    void *key_block;
    s32 new_sym_enc;
    s32 new_hash;
} Sub54;

typedef struct {
    char pad0[0xAC];
    s32 cipher;
} SubB0;

typedef struct {
    char pad0[0x54];
    s32 s3;
    char pad58[0xB0 - 0x58];
    SubB0 *session;
} Obj;

extern void *crypto_malloc(unsigned int);
extern void ERR_put_error(int, int, int, int, int);
extern s32 ssl_cipher_get_evp(s32, s32 *, s32 *);
extern s32 evp_md_get_size(s32);
extern s32 evp_cipher_key_length(s32);
extern s32 evp_cipher_iv_length(s32);
extern void ssl3_generate_key_block(Obj *, void *, s32);
extern void ssl3_cleanup_key_block(Obj *);

/* Resolves the session cipher and allocates the key block of a connection if it has none.
   Returns 1 on success or 0 on failure. */
s32 ssl3_setup_key_block(Obj *obj) {
    s32 buf[2];
    s32 size;
    void *block;

    if (((Sub54 *)obj->s3)->key_block_length != 0) {
        return 1;
    }
    if (ssl_cipher_get_evp(obj->session->cipher, &buf[0], &buf[1]) == 0) {
        ERR_put_error(0x14, 0x9E, 0x8A, 0, 0);
        return 0;
    }
    ((Sub54 *)obj->s3)->new_sym_enc = buf[0];
    ((Sub54 *)obj->s3)->new_hash = buf[1];
    size = evp_cipher_key_length(buf[0]) + evp_md_get_size(buf[1]) + evp_cipher_iv_length(buf[0]);
    size = size * 2 + 1;
    ssl3_cleanup_key_block(obj);
    block = crypto_malloc(size);
    if (block != 0) {
        ((Sub54 *)obj->s3)->key_block_length = size;
        ((Sub54 *)obj->s3)->key_block = block;
        ssl3_generate_key_block(obj, block, size);
        return 1;
    }
    ERR_put_error(0x14, 0x9E, 0x21, 0, 0);
    return 0;
}
