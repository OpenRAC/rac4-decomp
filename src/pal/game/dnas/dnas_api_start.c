/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/game.h"

extern s32 dnas_service_start(void);

s32 dnas_api_start(void)
{
    return dnas_service_start();
}
