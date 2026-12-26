/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/game.h"

/* Report that this operation is not supported. */
s32 des3_encrypt_method_reject_decrypt(void)
{
    return 9;
}
