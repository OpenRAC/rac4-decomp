#include "menu_io_callbacks.h"
#include "names/levels.h"

/* Feeds length bytes into the generator (operation 1 of its callback). */
s32 crypto_random_mix(void *generator, s32 data, s32 length)
{
    return menuIoDispatch(generator, 1, data, length);
}
