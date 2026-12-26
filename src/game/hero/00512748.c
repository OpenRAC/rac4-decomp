#include "common.h"
#include "names/game_data.h"
#include "names/resident_data.h"

extern s32 match_rules;
extern s32 is_online_game;

// Returns a 4-bit field of the object at 0x2EF0 when the global state is 1 and a flag is set; otherwise calls the function at 0x24 of the object at 0x14.
s32 func_00512748(u8 *arg0) {
    s32 (*fn)(u8 *);

    if (is_online_game != 1 || ((u8 *)match_rules)[0x32] == 0) {
        fn = *(s32 (**)(u8 *))(*(u8 **)(arg0 + 0x14) + 0x24);
        return fn(arg0);
    }
    return (*(u16 *)(*(u8 **)(arg0 + 0x2EF0) + 0x36) >> 11) & 0xF;
}
