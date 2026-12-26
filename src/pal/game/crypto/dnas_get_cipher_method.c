/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/game.h"

extern char D_003CBB70[];

s32 dnas_get_cipher_method(char **out)
{
    *out = D_003CBB70;
    return 0;
}
