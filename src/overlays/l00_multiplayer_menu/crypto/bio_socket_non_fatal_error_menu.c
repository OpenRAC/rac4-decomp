#include "common.h"
#include "names/levels.h"

/* Returns 1 for the error numbers 4, 11, 71, 119 and 120, which mean the call can be retried. */
s32 bio_socket_non_fatal_error_menu(s32 code) {
    switch (code) {
    case 4:
    case 0xB:
    case 0x47:
    case 0x77:
    case 0x78:
        return 1;
    default:
        return 0;
    }
}
