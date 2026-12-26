#include "common.h"
#include "names/pal/levels.h"

extern u8 D_L00_004AFEA0[];

/* Return the address of the shared data. */
u8 *modexp_word_engine_get(void)
{
    return D_L00_004AFEA0;
}
