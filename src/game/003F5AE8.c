/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004D05D8 (src/levels/39_multiplayer_menu/L39_004CCE58.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "dnas.h"

/* the library's driver: driver(block, k1, k2, k3) (include/dnas.h) */
extern void func_00404B10(s32, s32, s32, u32);

extern void func_003F5648(u8 *nonce);
extern void func_003F7890(u8 *, s32, u8 *);
extern s32 func_003F6188(void);
extern u8 D_00355EC0[];
extern u8 D_00355ED0[];
extern u8 D_00356140[];
extern u8 D_003CA118[];
extern s32 func_003F9120(void *, s32, s32, s32, s32, void *, s32, s32, s32);
extern s32 func_003F4C68(u8 *, u8 *, u32);
extern void func_003F5738(u8 *, u8 *, u8 *);
extern void func_003F58C8(u8 *, u8 *, u32);

/* Issue command to the device driver and copy size bytes into destination
 * after validating the response. Return zero or -1. */
s32 func_003F5AE8(u8 *destination, s32 size, s32 command) {
    u8 len = size;
    u8 hash[20];
    u8 nonce[16];
    u8 digest[20];
    s32 ret;
    s32 i;
    s32 j;
    u32 k;
    u8 *q;

    DNAS_BEGIN(func_003F5AE8, 0, func_00404B10);
    func_003F5648(nonce);
    {
        u8 *b = D_00355EC0;

        for (i = 0; i < 640; i++) {
            b[i] = (u32)((f32)func_003F6188() / 2147483520.0f * 256.0f);
        }
    }
    {
        u8 *d = D_00355EC0;
        u8 *s = nonce;

        for (j = 0; j < 16; j++) {
            d[j] = s[j];
        }
    }
    {
        u8 *d = D_00355ED0;
        u8 *s = D_003CA118;

        for (k = 0; k < 8; k++) {
            d[k] = s[k];
        }
    }
    for (k = 0; k < 8; k++) {
        *(D_00355ED0 + k) ^= nonce[k];
    }
    if (func_003F9120(D_00356140, command, 0, (s32)D_00355EC0, 640, D_00355EC0, 640, 0, 0) < 0) {
        ret = -1;
    } else {
        ret = -1;
        func_003F5738(nonce, D_00355EC0, digest);
        func_003F58C8(D_00355EC0 + 16, digest, 0x270);
        func_003F7890(D_00355EC0, len + 16, hash);
        q = D_00355EC0 + 16;
        /* Publish only a reply with a matching digest. */
        if (func_003F4C68(hash, q + len, 20) == 0) {
            for (j = 0; j < len; j++) {
                destination[j] = q[j];
            }
            ret = 0;
        }
    }
    func_003F9120(D_00356140, 0x75C19, 0, (s32)D_00355EC0, 640, D_00355EC0, 640, 0, 0);
    {
        u8 *b = D_00355EC0;

        for (i = 0; i < 640; i++) {
            b[i] = (u32)((f32)func_003F6188() / 2147483520.0f * 256.0f);
        }
    }
    {
        u8 *b = hash;

        for (i = 0; i < sizeof(hash); i++) {
            b[i] = (u32)((f32)func_003F6188() / 2147483520.0f * 256.0f);
        }
    }
    {
        u8 *b = nonce;

        for (i = 0; i < sizeof(nonce); i++) {
            b[i] = (u32)((f32)func_003F6188() / 2147483520.0f * 256.0f);
        }
    }
    {
        u8 *b = digest;

        for (i = 0; i < sizeof(digest); i++) {
            b[i] = (u32)((f32)func_003F6188() / 2147483520.0f * 256.0f);
        }
    }
    DNAS_END(func_003F5AE8, 0, func_00404B10);
    return ret;
}
