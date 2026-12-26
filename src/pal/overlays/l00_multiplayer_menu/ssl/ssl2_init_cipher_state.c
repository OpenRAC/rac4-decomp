/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "pal/menu_buffer_handle.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad0[0x64];
    u8 *readKey;
    u8 *writeKey;
    u8 pad6C[0xA4 - 0x6C];
    s32 length;
    u8 data[1];
} KeyBlock;

typedef struct {
    u8 pad0[8];
    u8 iv[0xAC - 8];
    void *cipher;
} Session;

typedef struct {
    s32 type;
    PalMenuBufferHandle *digest;
    u8 *context;
} Direction;

typedef struct Type1 {
    u8 pad0[0x50];
    KeyBlock *block;
    u8 pad54[0x68 - 0x54];
    Direction read;
    Direction write;
    void (*release)(PalMenuBufferHandle *);
    u8 pad84[0xB0 - 0x84];
    Session *session;
} Type1;

extern s32 ssl_cipher_get_evp(void *, void **, void **);
extern void ssl2_send_error(u8 *, s32);
extern s32 ERR_put_error(s32, s32, s32, s32, s32);
extern void *evp_md_ctx_new(void);
extern s32 evp_digest_init(void *, void *);
extern s32 evp_md_get_size(void *);
extern void *evp_cipher_ctx_new(void);
extern s32 evp_cipher_ctx_reset(u8 *);
extern void evp_md_ctx_free(PalMenuBufferHandle *);
extern s32 evp_cipher_key_length(void *);
extern void ssl2_generate_key_material(Type1 *);
extern s32 evp_encrypt_init(u8 *, s32, s32, s32);
extern s32 evp_decrypt_init(u8 *, s32, s32, s32);

/* Creates the cipher and digest contexts, derives the key material and sets up the read and
   write keys for the client or server side. Returns 1, or 0 on error. */
s32 ssl2_init_cipher_state(Type1 *ssl, s32 client)
{
    void *enc;
    void *md;
    Direction *pair[2];
    s32 i;
    u8 *write;
    u8 *read;
    s32 size;

    if (!ssl_cipher_get_evp(ssl->session->cipher, &enc, &md)) {
        ssl2_send_error((u8 *)ssl, 1);
        ERR_put_error(0x14, 0x7C, 0xCE, 0, 0);
        return 0;
    }
    pair[0] = &ssl->read;
    pair[1] = &ssl->write;
    for (i = 0; i < 2; i++) {
        if (!pair[i]->digest && !(pair[i]->digest = evp_md_ctx_new())) {
            goto error;
        }
        if (!evp_digest_init(pair[i]->digest, md)) {
            goto error;
        }
        pair[i]->type = evp_md_get_size(md);
        if (!pair[i]->context && !(pair[i]->context = evp_cipher_ctx_new())) {
            goto error;
        }
        if (!evp_cipher_ctx_reset(pair[i]->context)) {
            goto error;
        }
    }

    ssl->release = evp_md_ctx_free;
    write = ssl->write.context;
    read = ssl->read.context;
    size = evp_cipher_key_length(enc);
    ssl->block->length = size * 2;
    ssl2_generate_key_material(ssl);
    if (!evp_encrypt_init(write, (s32)enc, (s32)(ssl->block->data + (client ? size : 0)), (s32)ssl->session->iv)) {
        goto error;
    }
    if (!evp_decrypt_init(read, (s32)enc, (s32)(ssl->block->data + (client ? 0 : size)), (s32)ssl->session->iv)) {
        goto error;
    }
    ssl->block->readKey = ssl->block->data + (client ? 0 : size);
    ssl->block->writeKey = ssl->block->data + (client ? size : 0);
    return 1;

error:
    ERR_put_error(0x14, 0x7C, 0x21, 0, 0);
    return 0;
}
