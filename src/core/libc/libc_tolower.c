#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern u8 libc_ctype_table[];

// Returns arg0 + 0x20 when the flag byte at `libc_ctype_table`[arg0] is set, else arg0.
s32 libc_tolower(s32 arg0) {
    return !(libc_ctype_table[arg0] & 1) ? arg0 : (arg0 + 0x20);
}
