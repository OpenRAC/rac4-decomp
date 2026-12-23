/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004D0EF8 (src/levels/39_multiplayer_menu/L39_004D0C78.c, GPL-3.0), the same code in both games. */
#include "common.h"

typedef struct { void *p; void *q; s32 r; } DnasInitDesEncryptView;

extern u8 *func_L00_00559B50(u8 *mask, u8 *identifier);
extern DnasInitDesEncryptView D_004B0BB0;
extern u8 D_004B0BC0[];
extern u8 D_004B0BC8[];
extern s32 D_004A8258[];
extern s32 func_L00_00532FF0();
extern s32 func_L00_00559B90(s32, void *, s32, s32, s32 *, void *, s32 *);

/* Open a single-key encryption context for key in output. Return the
 * setup status. */
s32 func_L00_00559CE0(s32 key, s32 *output) {
    DnasInitDesEncryptView algorithm;
    u8 provider[8];
    u8 mode[8];
    s32 size;
    s32 provider_id;
    s32 mode_id;

    algorithm = D_004B0BB0;
    __builtin_memcpy(provider, D_004B0BC0, 8);
    __builtin_memcpy(mode, D_004B0BC8, 8);
    size = 8;
    provider_id = (s32)func_L00_00559B50((u8 *)D_004A8258, provider);
    mode_id = (s32)func_L00_00559B50((u8 *)D_004A8258, mode);
    return func_L00_00559B90(key, &algorithm, provider_id, mode_id, &size, func_L00_00532FF0, output);
}
