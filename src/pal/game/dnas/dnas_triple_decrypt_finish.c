/* cflags: @ee296 -O2 -G0 */
#include "pal/menu_transfer.h"
#include "names/pal/game.h"


s32 dnas_triple_decrypt_finish(Request *request)
{
    return dnas_finish_decrypt(request);
}
