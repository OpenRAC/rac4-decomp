#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern u8 bio_fd_method[];

/* Returns the address of `bio_fd_method`. */
u32 bio_get_fd_method(void) {
    return (u32)bio_fd_method;
}
