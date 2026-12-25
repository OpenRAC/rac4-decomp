#include "common.h"
#include "names/level_00.h"

extern u8 des_cbc_method[];

/* Returns the single DES CBC cipher descriptor. */
u32 func_L00_00519B68(void) {
    return (u32)des_cbc_method;
}
