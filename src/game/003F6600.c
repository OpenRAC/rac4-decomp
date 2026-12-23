/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct { void *p; void *q; s32 r; } CipherMode;
extern CipherMode D_003CF360;
extern u8 D_003CF370[];
extern u8 D_003CF378[];
extern u8 D_003CA128[];
extern s32 D_003FFA40();
extern u8 *func_003F6470(u8 *, u8 *);
extern s32 func_003F64B0(s32, void *, s32, s32, s32 *, void *, s32 *);

/* Unscramble the provider and mode names and set up encryption with the 8 byte key in
 * output. Return the setup status. */
s32 func_003F6600(s32 key, s32 *output) {
    CipherMode algorithm;
    u8 provider[8];
    u8 mode[8];
    s32 size;
    s32 provider_id;
    s32 mode_id;

    algorithm = D_003CF360;
    __builtin_memcpy(provider, D_003CF370, 8);
    __builtin_memcpy(mode, D_003CF378, 8);
    size = 8;
    provider_id = (s32)func_003F6470(D_003CA128, provider);
    mode_id = (s32)func_003F6470(D_003CA128, mode);
    return func_003F64B0(key, &algorithm, provider_id, mode_id, &size, D_003FFA40, output);
}
