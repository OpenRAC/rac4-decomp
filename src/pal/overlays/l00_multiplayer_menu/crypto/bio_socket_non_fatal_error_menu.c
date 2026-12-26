#include "common.h"
#include "names/pal/levels.h"

/* Returns 1 for the error numbers 4, 11, 71, 119 and 120, which mean the call can be retried. */
s32 bio_socket_non_fatal_error_menu(s32 value) {
    switch (value) {
        case 4:
        case 11:
        case 71:
        case 119:
        case 120:
            return 1;
        default:
            return 0;
    }
}
