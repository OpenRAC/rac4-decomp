/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* C adapted from rac3 func_L39_004C19B8 (L39); names from relocations vs retail. */
#include "common.h"
#include "names/levels.h"


extern s32 ERR_put_error(s32, s32, s32, s32, s32);

struct S_004C1318;



extern void ssl2_send_error(struct S_004C1318 *, s32);

extern s32 func_L00_00519490(void *, void *);

typedef struct P_004C1318 {
    u8 pad0[0x6C];
    s32 len;
    u8 data[1];
} P_004C1318;

typedef struct B_004C1318 {
    s32 pad0;
    u8 *buf;
} B_004C1318;

typedef struct S_004C1318 {
    u8 pad0[0x30];
    s32 state;
    u8 pad34[0x3C - 0x34];
    B_004C1318 *b;
    s32 pos;
    u8 pad44[0x50 - 0x44];
    P_004C1318 *p;
} S_004C1318;



extern void ssl2_send_error(S_004C1318 *, s32);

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

typedef struct X_004C19B8 { s32 f0; s32 f4; s32 f8; } X_004C19B8;
typedef struct K_004C19B8 { char pad[0x64]; u8 *read_key; u8 *write_key; char pad2[0x38]; s32 key_len; u8 key[1]; } K_004C19B8;
typedef struct E_004C19B8 { char pad[8]; u8 master[0xA4]; s32 cipher; } E_004C19B8;
typedef struct S_004C19B8 {
    char pad0[0x50]; u8 *s2;
    char pad1[0x14]; X_004C19B8 read; X_004C19B8 write;
    void *f80;
    char pad3[0x2C]; E_004C19B8 *session;
} S_004C19B8;
extern s32 func_L00_005061D0(s32, void **, void **);
extern s32 evp_md_ctx_new(void);
extern s32 func_L00_0051A6E0(void *p);
extern s32 evp_cipher_ctx_new(void);
extern s32 func_L00_0051A258(s32);
extern void func_L00_0051A7B8(void);
extern s32 func_L00_0051A6F8(void *);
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

    if (!func_L00_005061D0(ssl->session->cipher, &cipher, &md)) {
        ssl2_send_error((S_004C1318 *)ssl, 1);
        ERR_put_error(0x14, 0x7C, 0xCE, 0, 0);
        return 0;
    }
    states[0] = (s32)&ssl->read;
    states[1] = (s32)&ssl->write;
    for (i = 0; i < 2; i++) {
        if (((X_004C19B8 *)states[i])->f4 == 0) {
            if ((((X_004C19B8 *)states[i])->f4 = evp_md_ctx_new()) == 0) goto err;
        }
        if (!((s32 (*)(s32, void *))func_L00_00519490)(((X_004C19B8 *)states[i])->f4, md)) goto err;
        ((X_004C19B8 *)states[i])->f0 = func_L00_0051A6E0(md);
        if (((X_004C19B8 *)states[i])->f8 == 0) {
            if ((((X_004C19B8 *)states[i])->f8 = evp_cipher_ctx_new()) == 0) goto err;
        }
        if (!func_L00_0051A258(((X_004C19B8 *)states[i])->f8)) goto err;
    }
    read_context = ssl->write.f8;
    write_context = ssl->read.f8;
    ssl->f80 = func_L00_0051A7B8;
    key_length = func_L00_0051A6F8(cipher);
    ((K_004C19B8 *)ssl->s2)->key_len = key_length * 2;
    ssl2_generate_key_material(ssl);
    {
        u8 *k = ((K_004C19B8 *)ssl->s2)->key;
        if (!evp_encrypt_init((void *)read_context, cipher, client ? k + key_length : k, ssl->session->master)) goto err;
    }
    {
        u8 *k = ((K_004C19B8 *)ssl->s2)->key;
        if (!evp_decrypt_init((void *)write_context, cipher, client ? k : k + key_length, ssl->session->master)) goto err;
    }
    {
        u8 *k = ((K_004C19B8 *)ssl->s2)->key;
        ((K_004C19B8 *)ssl->s2)->read_key = client ? k : k + key_length;
    }
    {
        u8 *k = ((K_004C19B8 *)ssl->s2)->key;
        ((K_004C19B8 *)ssl->s2)->write_key = client ? k + key_length : k;
    }
    return 1;
err:
    ERR_put_error(0x14, 0x7C, 0x21, 0, 0);
    return 0;
}
