/* cflags: */
/* C from the PAL source src/pal/game/save/memcard_request_clear.c (same code), renamed to the US addresses retail uses. */
#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

extern s32 memcard_request_flags;

// Clear the selected mode flags.
void memcard_request_clear(s32 selector)
{
    switch (selector) {
    case 1:
        break;
    case 2:
        break;
    case 3:
        break;
    case 4:
        break;
    case 5:
        memcard_request_flags &= ~8;
        break;
    case 6:
        break;
    case 7:
        memcard_request_flags &= ~0x200;
        break;
    case 0:
        memcard_request_flags &= ~2;
        memcard_request_flags &= ~4;
        memcard_request_flags &= ~0x1000;
        memcard_request_flags &= ~8;
        memcard_request_flags &= ~0x10;
        break;
    }
}
