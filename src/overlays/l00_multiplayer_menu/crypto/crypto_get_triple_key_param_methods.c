#include "common.h"
#include "names/levels.h"

extern char D_004A2FB0[];
/* Stores the address of a constant table in the argument and returns 1. */
s32 crypto_get_triple_key_param_methods(s32 *table_out)
{ *table_out=(s32)D_004A2FB0; return 1; }
