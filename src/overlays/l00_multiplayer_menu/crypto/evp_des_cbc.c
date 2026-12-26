#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern u8 des_cbc_method[];

/* Returns the single DES CBC cipher descriptor. */
u32 evp_des_cbc(void) {
    return (u32)des_cbc_method;
}
