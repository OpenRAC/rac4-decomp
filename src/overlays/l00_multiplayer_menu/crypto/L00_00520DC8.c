#include "menu_io_callbacks.h"

/* Fills a buffer with random bytes from the generator (operation 0 of its callback). */
s32 func_L00_00520DC8(void *generator, s32 out, s32 length)
{
    return menuIoDispatch(generator, 0, out, length);
}
