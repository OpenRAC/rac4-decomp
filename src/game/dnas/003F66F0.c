/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct { void *p; void *q; s32 r; } CipherMode;
typedef struct { s32 value; s32 size; } KeyInfo;
extern CipherMode D_003CF380;
extern u8 D_003CF390[];
extern u8 D_003CF398[];
extern u8 D_003CA128[];
extern s32 D_003FFA40();
extern u8 *func_003F6470(u8 *, u8 *);
extern s32 func_003F64B0(s32, void *, s32, s32, s32 *, void *, s32 *);

/* Unscramble the provider and mode names and set up triple encryption with key with an
 * 8 byte initial value in output. Return the setup status. */
s32 func_003F66F0(s32 key, s32 iv, s32 *output) {
    CipherMode algorithm;
    KeyInfo info;
    u8 provider[8];
    u8 mode[8];
    s32 provider_id;
    s32 mode_id;

    algorithm = D_003CF380;
    __builtin_memcpy(provider, D_003CF390, 8);
    __builtin_memcpy(mode, D_003CF398, 8);
    info.value = iv;
    info.size = 8;
    provider_id = (s32)func_003F6470(D_003CA128, provider);
    mode_id = (s32)func_003F6470(D_003CA128, mode);
    return func_003F64B0(key, &algorithm, provider_id, mode_id, (s32 *)&info, D_003FFA40, output);
}
