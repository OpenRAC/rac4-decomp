/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

extern const char str_p_lib_c[];
extern s32 crypto_add_lock(u8 *field, s32 increment, s32 category, const char *file, s32 line);

void evp_pkey_up_ref(u8 *object)
{
    crypto_add_lock(object + 8, 1, 0xA, str_p_lib_c, 0xAE);
}

void evp_pkey_retain_forward(u8 *object)
{
    evp_pkey_up_ref(object);
}
