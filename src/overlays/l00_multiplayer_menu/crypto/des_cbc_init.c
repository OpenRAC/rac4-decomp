/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* Ported by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched) from rac3-decomp's func_L39_004DDD78 (src/levels/39_multiplayer_menu/L39_004DD858.c at fbb91ce4), with this game's names and offsets. */
#include "common.h"
#include "names/levels.h"

 
typedef struct {
    u64 ks[0x180 / 8];
} DesKeySchedule;

typedef struct {
    DesKeySchedule ks1;
    DesKeySchedule ks2;
    DesKeySchedule ks3;
} DesEdeKeys;

typedef struct {
    void *cipher;
    s32 encrypt;
    s32 buf_len;
    u8 oiv[32];
    u8 iv[32];
    u8 buf[32];
    s32 num;
    void *app_data;
    s32 key_len;
    DesEdeKeys *cipher_data;
} CipherContext;

extern void des_set_key(void *, void *);

/* Saves the IV in the cipher context and, given a key, builds its DES key schedule. */
void des_cbc_init(CipherContext *ctx, u8 *key, u8 *iv) {
    DesEdeKeys *schedules = ctx->cipher_data;
    if (iv != 0) {
        __builtin_memcpy(&ctx->oiv[0], iv, 8);
    }
    __builtin_memcpy(&ctx->iv[0], &ctx->oiv[0], 8);
    if (key != 0) {
        des_set_key(key, schedules);
    }
}
