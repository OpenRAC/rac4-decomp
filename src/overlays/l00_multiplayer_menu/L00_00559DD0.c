/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004D0FE8 (src/levels/39_multiplayer_menu/L39_004D0C78.c, GPL-3.0), the same code in both games. */
#include "common.h"

typedef struct { void *p; void *q; s32 r; } DnasInitDesCbcEncryptView;
typedef struct { s32 iv; s32 length; } DnasInitDesCbcEncryptView2;

extern u8 *func_L00_00559B50(u8 *mask, u8 *identifier);
extern DnasInitDesCbcEncryptView D_004B0BD0;
extern u8 D_004B0BE0[];
extern u8 D_004B0BE8[];
extern s32 D_004A8258[];
extern s32 func_L00_00532FF0();
extern s32 func_L00_00559B90(s32, void *, s32, s32, s32 *, void *, s32 *);

/* Initialize encryption with key and the eight-byte iv. Return the
 * status and store the context in output. */
s32 func_L00_00559DD0(s32 key, s32 iv, s32 *output) {
    DnasInitDesCbcEncryptView algorithm;
    DnasInitDesCbcEncryptView2 params;
    u8 provider[8];
    u8 mode[8];
    s32 provider_id;
    s32 mode_id;

    algorithm = D_004B0BD0;
    __builtin_memcpy(provider, D_004B0BE0, 8);
    __builtin_memcpy(mode, D_004B0BE8, 8);
    params.iv = iv;
    params.length = 8;
    provider_id = (s32)func_L00_00559B50((u8 *)D_004A8258, provider);
    mode_id = (s32)func_L00_00559B50((u8 *)D_004A8258, mode);
    return func_L00_00559B90(key, &algorithm, provider_id, mode_id, (s32 *)&params, func_L00_00532FF0, output);
}
