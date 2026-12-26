/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* C adapted from rac3 func_L39_004C19B8 (L39); names from relocations vs retail. */
#include "common.h"
#include "names/levels.h"


extern s32 ERR_put_error(s32, s32, s32, s32, s32);

struct Ssl2Connection;



extern void ssl2_send_error(struct Ssl2Connection *, s32);

extern s32 evp_digest_init(void *, void *);

typedef struct P_004C1318 {
    u8 pad0[0x6C];
    s32 len;
    u8 data[1];
} P_004C1318;

typedef struct B_004C1318 {
    s32 pad0;
    u8 *buf;
} B_004C1318;

typedef struct Ssl2Connection {
    u8 pad0[0x30];
    s32 state;
    u8 pad34[0x3C - 0x34];
    B_004C1318 *b;
    s32 pos;
    u8 pad44[0x50 - 0x44];
    P_004C1318 *p;
} Ssl2Connection;



extern void ssl2_send_error(Ssl2Connection *, s32);

extern s32 ERR_put_error(s32, s32, s32, s32, s32);

typedef struct B_004C1478 {
    s32 pad0;
    u8 *buf;
} B_004C1478;

struct S_004C1478;

typedef void (*CB_004C1478)(struct S_004C1478 *, s32, s32);

typedef struct D_004C1478 {
    u8 pad0[0x7C];
    CB_004C1478 cb;
} D_004C1478;

typedef struct S_004C1478 {
    u8 pad0[0x30];
    s32 state;
    u8 pad34[0x3C - 0x34];
    B_004C1478 *b;
    s32 pos;
    u8 pad44[0x5C - 0x44];
    s32 x5C;
    u8 pad60[0xB0 - 0x60];
    s32 p;
    u8 padB4[0xC0 - 0xB4];
    CB_004C1478 cb;
    u8 padC4[0xDC - 0xC4];
    D_004C1478 *d;
    u8 padE0[0x100 - 0xE0];
    unsigned long flags;
} S_004C1478;

typedef struct CipherDirection { s32 digest_size; s32 digest_context; s32 cipher_context; } CipherDirection;
typedef struct Ssl2KeyState { char pad[0x64]; u8 *read_key; u8 *write_key; char pad2[0x38]; s32 key_len; u8 key[1]; } Ssl2KeyState;
typedef struct SslSession { char pad[8]; u8 master[0xA4]; s32 cipher; } SslSession;
typedef struct S_004C19B8 {
    char pad0[0x50]; u8 *s2;
    char pad1[0x14]; CipherDirection read; CipherDirection write;
    void *f80;
    char pad3[0x2C]; SslSession *session;
} S_004C19B8;
extern s32 ssl_cipher_get_evp(s32, void **, void **);
extern s32 evp_md_ctx_new(void);
extern s32 evp_md_get_size(void *p);
extern s32 evp_cipher_ctx_new(void);
extern s32 evp_cipher_ctx_reset(s32);
extern void evp_md_ctx_free(void);
extern s32 evp_cipher_key_length(void *);
extern void ssl2_generate_key_material(S_004C19B8 *);
extern s32 evp_encrypt_init(void *, void *, u8 *, u8 *);
extern s32 evp_decrypt_init(void *, void *, u8 *, u8 *);
/* Creates the cipher and digest contexts, derives the key material and sets up the read and
   write keys for the client or server side. Returns 1, or 0 on error. */
s32 ssl2_init_cipher_state(S_004C19B8 *ssl, s32 client) {
    s32 states[2];
    void *cipher;
    void *md;
    s32 i;
    s32 key_length;
    s32 read_context;
    s32 write_context;

    if (!ssl_cipher_get_evp(ssl->session->cipher, &cipher, &md)) {
        ssl2_send_error((Ssl2Connection *)ssl, 1);
        ERR_put_error(0x14, 0x7C, 0xCE, 0, 0);
        return 0;
    }
    states[0] = (s32)&ssl->read;
    states[1] = (s32)&ssl->write;
    for (i = 0; i < 2; i++) {
        if (((CipherDirection *)states[i])->digest_context == 0) {
            if ((((CipherDirection *)states[i])->digest_context = evp_md_ctx_new()) == 0) goto err;
        }
        if (!((s32 (*)(s32, void *))evp_digest_init)(((CipherDirection *)states[i])->digest_context, md)) goto err;
        ((CipherDirection *)states[i])->digest_size = evp_md_get_size(md);
        if (((CipherDirection *)states[i])->cipher_context == 0) {
            if ((((CipherDirection *)states[i])->cipher_context = evp_cipher_ctx_new()) == 0) goto err;
        }
        if (!evp_cipher_ctx_reset(((CipherDirection *)states[i])->cipher_context)) goto err;
    }
    read_context = ssl->write.cipher_context;
    write_context = ssl->read.cipher_context;
    ssl->f80 = evp_md_ctx_free;
    key_length = evp_cipher_key_length(cipher);
    ((Ssl2KeyState *)ssl->s2)->key_len = key_length * 2;
    ssl2_generate_key_material(ssl);
    {
        u8 *k = ((Ssl2KeyState *)ssl->s2)->key;
        if (!evp_encrypt_init((void *)read_context, cipher, client ? k + key_length : k, ssl->session->master)) goto err;
    }
    {
        u8 *k = ((Ssl2KeyState *)ssl->s2)->key;
        if (!evp_decrypt_init((void *)write_context, cipher, client ? k : k + key_length, ssl->session->master)) goto err;
    }
    {
        u8 *k = ((Ssl2KeyState *)ssl->s2)->key;
        ((Ssl2KeyState *)ssl->s2)->read_key = client ? k : k + key_length;
    }
    {
        u8 *k = ((Ssl2KeyState *)ssl->s2)->key;
        ((Ssl2KeyState *)ssl->s2)->write_key = client ? k + key_length : k;
    }
    return 1;
err:
    ERR_put_error(0x14, 0x7C, 0x21, 0, 0);
    return 0;
}
