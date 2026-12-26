/* cflags: -O2 -G8 -fopt-stack -mno-check-zero-division */
/* Ported from rac3-decomp's func_L39_004C2458 (src/levels/39_multiplayer_menu/L39_004C2458.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern u8 sslv3_client_method_table_body[];

/* Returns the default table of the script machine's instruction handlers. */
void *script_vm_default_op_table(void) {
    return sslv3_client_method_table_body;
}
