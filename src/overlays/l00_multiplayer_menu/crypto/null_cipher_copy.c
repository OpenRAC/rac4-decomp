/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* Ported by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched) from rac3-decomp's func_L39_004DDF00 (src/levels/39_multiplayer_menu/L39_004DD858.c at fbb91ce4), with this game's names and offsets. */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"

 
typedef struct {
    u64 ks[0x180 / 8];
} DesKeySchedule;

typedef struct {
    DesKeySchedule ks1;
    DesKeySchedule ks2;
    DesKeySchedule ks3;
} TripleDesKeys;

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
    TripleDesKeys *cipher_data;
} CipherContext;

extern void *libc_memcpy(void *, const void *, unsigned int);

/* Copies inl bytes from in to out unless they are the same buffer. */
void null_cipher_copy(CipherContext *ctx, u8 *out, u8 *in, u32 inl) {
    if (in != out) {
        libc_memcpy(out, in, inl);
    }
}
