/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* C adapted from rac3 func_L39_004EAD18 (L39); names from relocations vs retail. */
#include "common.h"


typedef struct {
    u8 pad0[0x44];
    u32 f44;
    u8 pad48[4];
    u32 f4C;
    u8 pad50[0xC];
    u8 *f5C;
} S2_004EAD18;
typedef struct {
    u8 pad0[0x50];
    S2_004EAD18 *f50;
    u8 pad54[0x1C];
    void *f70;
    u8 pad74[8];
    void *f7C;
} S_004EAD18;
extern u32 func_L00_0051A708(void *);
extern void func_L00_00540840(void *, u8 *, u8 *, s32);

/* Encrypts or decrypts the current record in place, using the write or read cipher and rounding
   the length up to 8 for 8-byte blocks. Does nothing without a cipher. */
void func_L00_00526B18(S_004EAD18 *ssl, s32 send) {
    void *cipher_ctx;
    unsigned long length;

    if (send) {
        cipher_ctx = ssl->f7C;
        length = ssl->f50->f4C;
    } else {
        cipher_ctx = ssl->f70;
        length = ssl->f50->f44;
    }
    if (cipher_ctx == 0) {
        return;
    }
    if (func_L00_0051A708(cipher_ctx) == 8) {
        length = (length + 7) / 8 * 8;
    }
    func_L00_00540840(cipher_ctx, ssl->f50->f5C, ssl->f50->f5C, length);
}
