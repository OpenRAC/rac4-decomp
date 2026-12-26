#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern s32 libc_memcpy(s32, char *, s32);
extern s32 local_match_rules[];
extern s32 match_rules;

// Stores the address of `local_match_rules` in `match_rules`, passes it to `libc_memcpy`, and returns 0x58.
s32 net_on_match_rules(s32 unused0, s32 unused1, s32 unused2, s32 arg3) {
    match_rules = (s32)local_match_rules;
    libc_memcpy(local_match_rules, arg3, 0x58);
    return 0x58;
}
