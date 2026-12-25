/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

extern u8 *func_L00_0050CB68(u8 *, u8 *);
extern u8 D_0049E690[];
extern s32 dnas_init_decrypt_menu(s32, void *, s32, s32, s32 *, void *, s32 *);
typedef struct { void *p; void *q; s32 r; } DnasInitTripleEncryptView;
extern DnasInitTripleEncryptView D_004ACFC8;
extern u8 D_004ACFD8[];
extern u8 D_004ACFE0[];
extern s32 func_L00_00532E50(s32 *);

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
s32 func_L00_0050D610(u8 *first, u8 *second, u8 *third, s32 *output) {
    DnasInitTripleEncryptView algorithm;
    u8 keys[24];
    u8 provider[8];
    u8 mode[8];
    s32 size;
    s32 provider_id;
    s32 mode_id;
    s32 ret;

    algorithm = D_004ACFC8;
    __builtin_memcpy(provider, D_004ACFD8, 8);
    __builtin_memcpy(mode, D_004ACFE0, 8);
    copy(keys, first, 8);
    copy(keys + 8, second, 8);
    copy(keys + 16, third, 8);
    size = 8;
    provider_id = (s32)func_L00_0050CB68((u8 *)D_0049E690, provider);
    mode_id = (s32)func_L00_0050CB68((u8 *)D_0049E690, mode);
    ret = dnas_init_decrypt_menu((s32)keys, &algorithm, provider_id, mode_id, &size, func_L00_00532E50, output);
    clear(keys, 24);
    return ret;
}
