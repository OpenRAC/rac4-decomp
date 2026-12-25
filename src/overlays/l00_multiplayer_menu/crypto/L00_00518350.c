/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* Ported from rac3-decomp's func_L39_004DC1F0 (src/levels/39_multiplayer_menu/L39_004DB660.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "names/levels.h"

extern s32 func_L00_00520E90(void);
extern s32 crypto_attrs_set(s32, s32, s32, s32, s32, s32, s32);
extern s32 func_L00_005208E8(s32, s32, s32, s32 *, s32 **, s32);
extern s32 func_L00_0051EE50(void);
extern s32 crypto_method_init(void *, s32, s32, s32, s32);

/* Prepare the RSA public encrypt operation with params and the
 * shared random generator. Return setup status or an error for missing or unsupported key data. */
s32 func_L00_00518350(void *operation, s32 params) {
    s32 kind;
    s32 *info;
    s32 status;

    kind = 0;
    if (params == 0) {
        return 0x2721;
    }
    if (*(void **)((char *)operation + 0x1C) == 0) {
        return 0x2722;
    }
    status = crypto_attrs_set(params, 1, 2, 0, func_L00_00520E90(), 0, 0);
    if (status != 0) {
        return status;
    }
    status = func_L00_005208E8(params, 0x10, 0x1001, &kind, &info, 0);
    if (status != 0) {
        return status;
    }
    if (info == 0) {
        return 0x2718;
    }
    if (info[4] == 1) {
        return crypto_method_init(*(void **)((char *)operation + 0x1C), func_L00_0051EE50(), params, 0, 0);
    }
    return 0x271B;
}
