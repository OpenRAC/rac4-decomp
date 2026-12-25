#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern s32 libc_memcpy(s32, char *, s32);
extern s32 D_002126B8[];
extern s32 match_rules;

// Stores the address of D_002126B8 in `match_rules`, passes it to `libc_memcpy`, and returns 0x58.
s32 func_00160AC0(s32 unused0, s32 unused1, s32 unused2, s32 arg3) {
    match_rules = (s32)D_002126B8;
    libc_memcpy(D_002126B8, arg3, 0x58);
    return 0x58;
}
