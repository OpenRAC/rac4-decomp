/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"
/* Ported from rac3-decomp's func_L39_004C1F40 (src/levels/39_multiplayer_menu/L39_004C1F40.c, GPL-3.0), the same code in both games. */

typedef struct B_004C1F40 {
    u8 pad0[0x10];
    u32 master_key_length;
    u8 master_key[1];
} B_004C1F40;
typedef struct A_004C1F40 {
    u8 pad0[0x6C];
    u32 challenge_length;
    u8 challenge[0x90 - 0x70];
    u32 connection_id_length;
    u8 connection_id[0xA4 - 0x94];
    u32 key_material_length;
    u8 key_material[1];
} A_004C1F40;
typedef struct Type1 {
    u8 pad0[0x50];
    A_004C1F40 *a;
    u8 pad54[0xB0 - 0x54];
    B_004C1F40 *b;
} Type1;
extern void *evp_md_ctx_new(void);
extern s32 func_L00_0051B498(void);
extern void func_L00_00519490(void *, s32);
extern u32 func_L00_0051A6E8(void *);
extern void evp_digest_update(void *, void *, u32);
extern void evp_digest_final(void *, void *, void *);
extern void func_L00_0051A7B8(void *);
typedef struct L_004C1F40 {
    u8 c;
    u32 out[3];
} L_004C1F40;
/* Derives the key material by hashing the master key, a counter character, the challenge and the
   connection id until enough bytes exist. */
void ssl2_generate_key_material(Type1 *ssl) {
    L_004C1F40 counter;
    void *digest;
    u32 digest_size;
    u32 i;
    u8 *out;
    counter.c = '0';
    i = 0;
    digest = evp_md_ctx_new();
    func_L00_00519490(digest, func_L00_0051B498());
    digest_size = func_L00_0051A6E8(digest);
    out = ssl->a->key_material;
    while (i < ssl->a->key_material_length) {
        func_L00_00519490(digest, 0);
        i += digest_size;
        evp_digest_update(digest, ssl->b->master_key, ssl->b->master_key_length);
        evp_digest_update(digest, &counter.c, 1);
        counter.c++;
        evp_digest_update(digest, ssl->a->challenge, ssl->a->challenge_length);
        evp_digest_update(digest, ssl->a->connection_id, ssl->a->connection_id_length);
        evp_digest_final(digest, out, counter.out);
        out += digest_size;
    }
    func_L00_0051A7B8(digest);
}
