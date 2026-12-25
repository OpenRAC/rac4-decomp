/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

typedef struct { void *p; void *q; s32 r; } CipherMode;
typedef struct { s32 value; s32 size; } KeyInfo;
extern CipherMode D_004ACFA8;
extern u8 D_004ACFB8[];
extern u8 D_004ACFC0[];
extern u8 D_0049E690[];
extern s32 D_00532FF0();
extern u8 *func_L00_0050CB68(u8 *, u8 *);
extern s32 dnas_init_decrypt_menu(s32, void *, s32, s32, s32 *, void *, s32 *);

/* Unscramble the provider and mode names and set up triple decryption with key with an
 * 8 byte initial value in output. Return the setup status. */
s32 func_L00_0050D520(s32 key, s32 iv, s32 *output) {
    CipherMode algorithm;
    KeyInfo info;
    u8 provider[8];
    u8 mode[8];
    s32 provider_id;
    s32 mode_id;

    algorithm = D_004ACFA8;
    __builtin_memcpy(provider, D_004ACFB8, 8);
    __builtin_memcpy(mode, D_004ACFC0, 8);
    info.value = iv;
    info.size = 8;
    provider_id = (s32)func_L00_0050CB68(D_0049E690, provider);
    mode_id = (s32)func_L00_0050CB68(D_0049E690, mode);
    return dnas_init_decrypt_menu(key, &algorithm, provider_id, mode_id, (s32 *)&info, D_00532FF0, output);
}
