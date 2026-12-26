#include "menu_io_callbacks.h"
#include "names/pal/levels.h"

/* Fills a buffer with random bytes from the generator (operation 0 of its callback). */
s32 crypto_random_bytes(void *generator, s32 out, s32 length)
{
    return menuIoDispatch(generator, 0, out, length);
}
