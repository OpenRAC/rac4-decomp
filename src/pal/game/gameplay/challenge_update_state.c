#include "common.h"
#include "names/pal/game.h"
#include "names/pal/resident_data.h"

typedef struct {
    s32 field_0;
    s32 field_4;
    u8 field_8;
} B2Entry;

extern u8 level_progress[];

s32 func_0054C070(s32 arg0, s32 arg1);
void *func_0054BF00(s32 arg0);
s32 func_0054C1C0(s32 arg0);

/* Sets bit 0 of a challenge's progress flags unless its definition's word at +0x18 is 1, and bit
   1 when func_0054C1C0 accepts the challenge. */
void challenge_update_state(s32 level, s32 index)
{
    if (*(s32 *)((u8 *)func_0054BF00(func_0054C070(level, index)) + 0x18) != 1) {
        ((B2Entry *)((level - 1) % 0x14 * 0x304 + index * 0xC + (s32)level_progress))->field_8 |= 1;
    }
    if ((u8)func_0054C1C0(func_0054C070(level, index)) != 0) {
        ((B2Entry *)((level - 1) % 0x14 * 0x304 + index * 0xC + (s32)level_progress))->field_8 |= 2;
    }
}
