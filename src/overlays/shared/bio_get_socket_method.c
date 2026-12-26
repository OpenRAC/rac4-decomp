#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern u8 bio_socket_method[];

/* Returns the address of `bio_socket_method`. */
u32 bio_get_socket_method(void) {
    return (u32)bio_socket_method;
}
