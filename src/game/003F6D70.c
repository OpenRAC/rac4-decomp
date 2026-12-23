/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern u8 *func_003F6470(u8 *mask, u8 *identifier);
extern u8 D_003CA128[];
extern s32 func_003F6A40(s32, void *, s32, s32, s32 *, void *, s32 *);
typedef struct { void *p; void *q; s32 r; } DnasInitTripleEncryptView;
extern DnasInitTripleEncryptView D_003CF428;
extern u8 D_003CF438[];
extern u8 D_003CF440[];
extern s32 func_003FF8A0(void **);

/* Copy n bytes from the source to the destination. */
static __inline__ void copy(u8 *dst, u8 *src, s32 n) {
    s32 i;
    for (i = 0; i < n; i++) {
        dst[i] = src[i];
    }
}

/* Clear n bytes of the temporary buffer. */
static __inline__ void clear(u8 *p, s32 n) {
    u8 *q = p + n - 1;
    s32 i;

    for (i = 0; i < n; i++) {
        *q-- = 0;
    }
}

/* Assemble three key parts and initialize encryption in output. Clear
 * the temporary keys and return the setup status. */
s32 func_003F6D70(u8 *first, u8 *second, u8 *third, s32 *output) {
    DnasInitTripleEncryptView algorithm;
    u8 keys[24];
    u8 provider[8];
    u8 mode[8];
    s32 size;
    s32 provider_id;
    s32 mode_id;
    s32 ret;

    algorithm = D_003CF428;
    __builtin_memcpy(provider, D_003CF438, 8);
    __builtin_memcpy(mode, D_003CF440, 8);
    copy(keys, first, 8);
    copy(keys + 8, second, 8);
    copy(keys + 16, third, 8);
    size = 8;
    provider_id = (s32)func_003F6470((u8 *)D_003CA128, provider);
    mode_id = (s32)func_003F6470((u8 *)D_003CA128, mode);
    ret = func_003F6A40((s32)keys, &algorithm, provider_id, mode_id, &size, func_003FF8A0, output);
    clear(keys, 24);
    return ret;
}
