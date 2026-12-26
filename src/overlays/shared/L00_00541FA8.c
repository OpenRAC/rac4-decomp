#include "common.h"
#include "names/level_00.h"

extern u8 str_certs[];

/* Returns the address of `str_certs`. */
u32 func_L00_00541FA8(void) {
    return (u32)str_certs;
}
