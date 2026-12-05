/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"

/* Adapted from OpenRAC/rac3-decomp 5ba01ef347dc45bc973e5e06170416cf52729c35,
 * src/levels/39_multiplayer_menu/Type1.c (func_L39_004E18B8). */
extern void *func_L00_00540E70(void *);
extern s32 func_L00_00541080(char *, s32, s32);
extern void *func_L00_0051B498(void);
extern u8 *func_L00_00540C08(void *);
extern s32 func_L00_00540C10(void *, void *, u8 *, u8 *, s32, s32, u8 *, u8 *);
extern s32 func_L00_0051A450(void *, void *, u8 *, u8 *);
extern void func_L00_005409A0(void *, u8 *, s32 *, u8 *, s32);
extern s32 func_L00_00540A90(void *, u8 *, s32 *);
extern void func_L00_0051A668(void *);
extern void *func_0011A518(void *, s32, s32);
extern void func_L00_004F84C8(s32, s32, s32, s32, s32);

/* OpenSSL PEM_do_header, on an EVP_CIPHER_CTX */
s32 func_L00_0051D6B8(void *ctx, u8 *data, long *plen, s32 (*callback)(char *, s32, s32)) {
    s32 i, j, o, klen;
    long len;
    u8 key[32];
    char buf[1024];

    len = *plen;
    if (func_L00_00540E70(ctx) == 0) {
        return 1;
    }
    if (callback == 0) {
        klen = func_L00_00541080(buf, 1024, 0);
    } else {
        klen = callback(buf, 1024, 0);
    }
    if (klen <= 0) {
        func_L00_004F84C8(9, 0x6A, 0x68, 0, 0);
        return 0;
    }
    if (!func_L00_00540C10(func_L00_00540E70(ctx), func_L00_0051B498(), func_L00_00540C08(ctx), (u8 *)buf,
                           klen, 1, key, 0)) {
        return 0;
    }
    j = (s32)len;
    if (!func_L00_0051A450(ctx, 0, key, 0)) {
        return 0;
    }
    func_L00_005409A0(ctx, data, &i, data, j);
    o = func_L00_00540A90(ctx, &data[i], &j);
    func_L00_0051A668(ctx);
    func_0011A518(buf, 0, sizeof(buf));
    func_0011A518(key, 0, sizeof(key));
    j += i;
    if (!o) {
        func_L00_004F84C8(9, 0x6A, 0x65, 0, 0);
        return 0;
    }
    *plen = j;
    return 1;
}
