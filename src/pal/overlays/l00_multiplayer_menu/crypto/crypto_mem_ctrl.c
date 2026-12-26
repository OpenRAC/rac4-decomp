/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

extern s32 crypto_mem_check_mode;

s32 CRYPTO_mem_ctrl(s32 mode)
{
    s32 previous = crypto_mem_check_mode;

    switch (mode) {
    case 1:
        crypto_mem_check_mode |= 1;
        break;
    case 0:
        crypto_mem_check_mode &= ~1;
        break;
    case 3:
        crypto_mem_check_mode &= ~2;
        break;
    case 2:
        if (crypto_mem_check_mode & 1)
            crypto_mem_check_mode |= 2;
        break;
    case 8:
        previous = crypto_mem_check_mode;
        break;
    }
    return previous;
}
