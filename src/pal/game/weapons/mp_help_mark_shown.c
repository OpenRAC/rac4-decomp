#include "common.h"
#include "names/pal/game.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad0[0xE0];
    u32 bits[(0x1E0 - 0xE0) / 4];
} Team_00528078;

typedef struct {
    u8 pad0[0x4C];
    s32 (*getTeam)(u8 *self);
} VTable_00528078;

extern Team_00528078 mp_profiles[];
extern s32 D_0021DAC8;

void mp_help_mark_shown(u8 *self, s32 n)
{
    if (self[0x266D]) {
        s32 word = n / 32;
        s32 bit = n - word * 32;
        s32 team = (*(VTable_00528078 **)(self + 0x14))->getTeam(self);
        mp_profiles[(&D_0021DAC8)[team]].bits[word] |= 1 << bit;
    }
}
