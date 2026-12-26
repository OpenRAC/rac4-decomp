/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* C adapted from rac3 func_L39_004EAD18 (L39); names from relocations vs retail. */
#include "common.h"
#include "names/levels.h"


typedef struct {
    u8 pad0[0x44];
    u32 record_length;
    u8 pad48[4];
    u32 write_length;
    u8 pad50[0xC];
    u8 *record_data;
} Ssl2State;
typedef struct {
    u8 pad0[0x50];
    Ssl2State *s2;
    u8 pad54[0x1C];
    void *read_cipher_ctx;
    u8 pad74[8];
    void *write_cipher_ctx;
} SslConnection;
extern u32 evp_cipher_ctx_block_size(void *);
extern void func_L00_00540840(void *, u8 *, u8 *, s32);

/* Encrypts or decrypts the current record in place, using the write or read cipher and rounding
   the length up to 8 for 8-byte blocks. Does nothing without a cipher. */
void ssl2_enc(SslConnection *ssl, s32 send) {
    void *cipher_ctx;
    unsigned long length;

    if (send) {
        cipher_ctx = ssl->write_cipher_ctx;
        length = ssl->s2->write_length;
    } else {
        cipher_ctx = ssl->read_cipher_ctx;
        length = ssl->s2->record_length;
    }
    if (cipher_ctx == 0) {
        return;
    }
    if (evp_cipher_ctx_block_size(cipher_ctx) == 8) {
        length = (length + 7) / 8 * 8;
    }
    func_L00_00540840(cipher_ctx, ssl->s2->record_data, ssl->s2->record_data, length);
}
