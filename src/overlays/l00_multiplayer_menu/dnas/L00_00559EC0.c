/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004D10D8 (src/levels/39_multiplayer_menu/L39_004D0C78.c, GPL-3.0), the same code in both games. */
#include "common.h"

typedef struct { void *p; void *q; s32 r; } DnasInitTripleEncryptView;

extern u8 *func_L00_00559B50(u8 *mask, u8 *identifier);
extern DnasInitTripleEncryptView D_004B0BF0;
extern u8 D_004B0C00[];
extern u8 D_004B0C08[];
extern s32 D_004A8258[];
extern s32 func_L00_00532E50(void **);
extern s32 func_L00_00559B90(s32, void *, s32, s32, s32 *, void *, s32 *);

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
s32 func_L00_00559EC0(u8 *first, u8 *second, u8 *third, s32 *output) {
    DnasInitTripleEncryptView algorithm;
    u8 keys[24];
    u8 provider[8];
    u8 mode[8];
    s32 size;
    s32 provider_id;
    s32 mode_id;
    s32 ret;

    algorithm = D_004B0BF0;
    __builtin_memcpy(provider, D_004B0C00, 8);
    __builtin_memcpy(mode, D_004B0C08, 8);
    copy(keys, first, 8);
    copy(keys + 8, second, 8);
    copy(keys + 16, third, 8);
    size = 8;
    provider_id = (s32)func_L00_00559B50((u8 *)D_004A8258, provider);
    mode_id = (s32)func_L00_00559B50((u8 *)D_004A8258, mode);
    ret = func_L00_00559B90((s32)keys, &algorithm, provider_id, mode_id, &size, func_L00_00532E50, output);
    clear(keys, 24);
    return ret;
}
