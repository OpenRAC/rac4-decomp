#include "common.h"
#include "names/level_00.h"

extern u8 modexp_word_engine_method[];

/* Returns the address of a fixed table. */
u32 func_L00_0053B1C0(void) {
    return (u32)modexp_word_engine_method;
}
