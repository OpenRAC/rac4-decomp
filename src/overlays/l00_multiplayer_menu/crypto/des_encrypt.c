/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
#include "names/levels.h"

/* Adapted from OpenRAC/rac3-decomp 5ba01ef347dc45bc973e5e06170416cf52729c35,
 * src/levels/39_multiplayer_menu/Type1.c (func_L39_00501B08). */
typedef struct CryptoLibState {
    u8 pad[0x240];
    u64 sp[8][64];
} CryptoLibState;

extern CryptoLibState *crypto_lib_state_get(void);

/* OpenSSL's DES_encrypt1 (DES_LONG is 64-bit here) */
void des_encrypt(u64 *block, u64 *key_schedule, s32 encrypting) {
    u64 l, r, tt, u, t;
    u64 *s;
    s32 i;

    l = block[0];
    r = block[1];
    tt = ((r >> 4) ^ l) & 0x0F0F0F0F; l ^= tt; r ^= tt << 4;
    tt = ((l >> 16) ^ r) & 0x0000FFFF; r ^= tt; l ^= tt << 16;
    tt = ((r >> 2) ^ l) & 0x33333333; l ^= tt; r ^= tt << 2;
    tt = ((l >> 8) ^ r) & 0x00FF00FF; r ^= tt; l ^= tt << 8;
    tt = ((r >> 1) ^ l) & 0x55555555; l ^= tt; r ^= tt << 1;
    l = ((l >> 29) + (l << 3)) & 0xFFFFFFFF;
    r = ((r >> 29) + (r << 3)) & 0xFFFFFFFF;
    if (encrypting) {
        s = key_schedule;
        for (i = 0; i < 32; i += 8) {
        {
        CryptoLibState *sp = crypto_lib_state_get();
        u = l ^ s[0];
        t = l ^ s[1];
        t = (t >> 4) + (t << 28);
        r ^= sp->sp[0][(s32)((u >> 2) & 0x3F)] ^ sp->sp[2][(s32)((u >> 10) & 0x3F)] ^ sp->sp[4][(s32)((u >> 18) & 0x3F)] ^ sp->sp[6][(s32)((u >> 26) & 0x3F)]
            ^ sp->sp[1][(s32)((t >> 2) & 0x3F)] ^ sp->sp[3][(s32)((t >> 10) & 0x3F)] ^ sp->sp[5][(s32)((t >> 18) & 0x3F)] ^ sp->sp[7][(s32)((t >> 26) & 0x3F)];
        }
        {
        CryptoLibState *sp = crypto_lib_state_get();
        u = r ^ s[2];
        t = r ^ s[3];
        t = (t >> 4) + (t << 28);
        l ^= sp->sp[0][(s32)((u >> 2) & 0x3F)] ^ sp->sp[2][(s32)((u >> 10) & 0x3F)] ^ sp->sp[4][(s32)((u >> 18) & 0x3F)] ^ sp->sp[6][(s32)((u >> 26) & 0x3F)]
            ^ sp->sp[1][(s32)((t >> 2) & 0x3F)] ^ sp->sp[3][(s32)((t >> 10) & 0x3F)] ^ sp->sp[5][(s32)((t >> 18) & 0x3F)] ^ sp->sp[7][(s32)((t >> 26) & 0x3F)];
        }
        {
        CryptoLibState *sp = crypto_lib_state_get();
        u = l ^ s[4];
        t = l ^ s[5];
        t = (t >> 4) + (t << 28);
        r ^= sp->sp[0][(s32)((u >> 2) & 0x3F)] ^ sp->sp[2][(s32)((u >> 10) & 0x3F)] ^ sp->sp[4][(s32)((u >> 18) & 0x3F)] ^ sp->sp[6][(s32)((u >> 26) & 0x3F)]
            ^ sp->sp[1][(s32)((t >> 2) & 0x3F)] ^ sp->sp[3][(s32)((t >> 10) & 0x3F)] ^ sp->sp[5][(s32)((t >> 18) & 0x3F)] ^ sp->sp[7][(s32)((t >> 26) & 0x3F)];
        }
        {
        CryptoLibState *sp = crypto_lib_state_get();
        u = r ^ s[6];
        t = r ^ s[7];
        t = (t >> 4) + (t << 28);
        l ^= sp->sp[0][(s32)((u >> 2) & 0x3F)] ^ sp->sp[2][(s32)((u >> 10) & 0x3F)] ^ sp->sp[4][(s32)((u >> 18) & 0x3F)] ^ sp->sp[6][(s32)((u >> 26) & 0x3F)]
            ^ sp->sp[1][(s32)((t >> 2) & 0x3F)] ^ sp->sp[3][(s32)((t >> 10) & 0x3F)] ^ sp->sp[5][(s32)((t >> 18) & 0x3F)] ^ sp->sp[7][(s32)((t >> 26) & 0x3F)];
        }
            s += 8;
        }
    } else {
        s = key_schedule + 30;
        for (i = 30; i > 0; i -= 8) {
        {
        CryptoLibState *sp = crypto_lib_state_get();
        u = l ^ s[0];
        t = l ^ s[1];
        t = (t >> 4) + (t << 28);
        r ^= sp->sp[0][(s32)((u >> 2) & 0x3F)] ^ sp->sp[2][(s32)((u >> 10) & 0x3F)] ^ sp->sp[4][(s32)((u >> 18) & 0x3F)] ^ sp->sp[6][(s32)((u >> 26) & 0x3F)]
            ^ sp->sp[1][(s32)((t >> 2) & 0x3F)] ^ sp->sp[3][(s32)((t >> 10) & 0x3F)] ^ sp->sp[5][(s32)((t >> 18) & 0x3F)] ^ sp->sp[7][(s32)((t >> 26) & 0x3F)];
        }
        {
        CryptoLibState *sp = crypto_lib_state_get();
        u = r ^ s[-2];
        t = r ^ s[-1];
        t = (t >> 4) + (t << 28);
        l ^= sp->sp[0][(s32)((u >> 2) & 0x3F)] ^ sp->sp[2][(s32)((u >> 10) & 0x3F)] ^ sp->sp[4][(s32)((u >> 18) & 0x3F)] ^ sp->sp[6][(s32)((u >> 26) & 0x3F)]
            ^ sp->sp[1][(s32)((t >> 2) & 0x3F)] ^ sp->sp[3][(s32)((t >> 10) & 0x3F)] ^ sp->sp[5][(s32)((t >> 18) & 0x3F)] ^ sp->sp[7][(s32)((t >> 26) & 0x3F)];
        }
        {
        CryptoLibState *sp = crypto_lib_state_get();
        u = l ^ s[-4];
        t = l ^ s[-3];
        t = (t >> 4) + (t << 28);
        r ^= sp->sp[0][(s32)((u >> 2) & 0x3F)] ^ sp->sp[2][(s32)((u >> 10) & 0x3F)] ^ sp->sp[4][(s32)((u >> 18) & 0x3F)] ^ sp->sp[6][(s32)((u >> 26) & 0x3F)]
            ^ sp->sp[1][(s32)((t >> 2) & 0x3F)] ^ sp->sp[3][(s32)((t >> 10) & 0x3F)] ^ sp->sp[5][(s32)((t >> 18) & 0x3F)] ^ sp->sp[7][(s32)((t >> 26) & 0x3F)];
        }
        {
        CryptoLibState *sp = crypto_lib_state_get();
        u = r ^ s[-6];
        t = r ^ s[-5];
        t = (t >> 4) + (t << 28);
        l ^= sp->sp[0][(s32)((u >> 2) & 0x3F)] ^ sp->sp[2][(s32)((u >> 10) & 0x3F)] ^ sp->sp[4][(s32)((u >> 18) & 0x3F)] ^ sp->sp[6][(s32)((u >> 26) & 0x3F)]
            ^ sp->sp[1][(s32)((t >> 2) & 0x3F)] ^ sp->sp[3][(s32)((t >> 10) & 0x3F)] ^ sp->sp[5][(s32)((t >> 18) & 0x3F)] ^ sp->sp[7][(s32)((t >> 26) & 0x3F)];
        }
            s -= 8;
        }
    }
    r = ((r >> 3) + (r << 29)) & 0xFFFFFFFF;
    l = ((l >> 3) + (l << 29)) & 0xFFFFFFFF;
    tt = ((l >> 1) ^ r) & 0x55555555; r ^= tt; l ^= tt << 1;
    tt = ((r >> 8) ^ l) & 0x00FF00FF; l ^= tt; r ^= tt << 8;
    tt = ((l >> 2) ^ r) & 0x33333333; r ^= tt; l ^= tt << 2;
    tt = ((r >> 16) ^ l) & 0x0000FFFF; l ^= tt; r ^= tt << 16;
    tt = ((l >> 4) ^ r) & 0x0F0F0F0F; r ^= tt; l ^= tt << 4;
    block[0] = r;
    block[1] = l;
}
