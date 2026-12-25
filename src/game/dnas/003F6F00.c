/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern u8 *func_003F6470(u8 *mask, u8 *identifier);
extern s32 D_003CA128[];
extern s32 func_003F6A40(s32 key_data, void *algorithm, s32 provider, s32 mode, s32 *params, void *key_type, s32 *output);
extern s32 func_003F6A40(s32, void *, s32, s32, s32 *, void *, s32 *);
extern s32 D_003FF8A0(void **);
typedef struct { void *p; void *q; s32 r; } DnasInitTripleCbcEncryptView_003F6F00;
typedef struct { s32 iv; s32 length; } DnasInitTripleCbcEncryptView2_003F6F00;
extern DnasInitTripleCbcEncryptView_003F6F00 D_003CF448;
extern u8 D_003CF458[];
extern u8 D_003CF460[];
/* Copy n bytes from the source to the destination. */
static __inline__ void copy_003F6F00(u8 *dst, u8 *src, s32 n) {
    s32 i;
    for (i = 0; i < n; i++) {
        dst[i] = src[i];
    }
}
/* Clear n bytes of the temporary buffer. */
static __inline__ void clear_003F6F00(u8 *p, s32 n) {
    u8 *q = p + n - 1;
    s32 i;

    for (i = 0; i < n; i++) {
        *q-- = 0;
    }
}

/* Set up the three-key encryption context with iv in output. Clear
 * the temporary keys and return the status. */
s32 func_003F6F00(u8 *first, u8 *second, u8 *third, s32 iv, s32 *output) {
    DnasInitTripleCbcEncryptView_003F6F00 algorithm;
    u8 keys[24];
    DnasInitTripleCbcEncryptView2_003F6F00 params;
    u8 provider[8];
    u8 mode[8];
    s32 provider_id;
    s32 mode_id;
    s32 ret;

    algorithm = D_003CF448;
    __builtin_memcpy(provider, D_003CF458, 8);
    __builtin_memcpy(mode, D_003CF460, 8);
    copy_003F6F00(keys, first, 8);
    copy_003F6F00(keys + 8, second, 8);
    copy_003F6F00(keys + 16, third, 8);
    params.iv = iv;
    params.length = 8;
    provider_id = (s32)func_003F6470((u8 *)D_003CA128, provider);
    mode_id = (s32)func_003F6470((u8 *)D_003CA128, mode);
    ret = func_003F6A40((s32)keys, &algorithm, provider_id, mode_id, (s32 *)&params, D_003FF8A0, output);
    clear_003F6F00(keys, 24);
    return ret;
}
