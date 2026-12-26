#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern u8 modexp_word_engine_method[];

/* Returns the address of a fixed table. */
u32 modexp_word_engine_get(void) {
    return (u32)modexp_word_engine_method;
}
