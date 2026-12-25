#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 text_get(s32);

typedef struct {
    u8 pad[0x14];
    s32 f14;
    u8 pad2[0x8];
} Type1;

extern Type1 notice_types[];

// Conditional lookup in array and function call
s32 func_0047CE20(u32 arg0) {
    if (arg0 < 0xD) {
        return text_get(notice_types[arg0].f14);
    }
    return 0;
}
