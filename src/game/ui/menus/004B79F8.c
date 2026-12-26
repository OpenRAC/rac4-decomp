#include "common.h"
#include "names/resident_data.h"

typedef union Setting {
    struct {
        u8 pad[4];
        u8 value, mirror;
    } bytes;
    struct {
        u8 pad[4];
        u16 value;
    } half;
} Setting;
extern Setting game_settings[];
extern s32 *hero_count_ptr;
extern s32 func_004B5D68(s32 player);
/* Flips the on/off setting at +4 of `game_settings`, keeps its mirror byte equal and calls
   func_004B5D68 for every player. */
void func_004B79F8(void)
{
    s32 i;
    game_settings[0].bytes.mirror = game_settings[0].half.value == 0;
    game_settings[0].bytes.value = game_settings[0].bytes.mirror;
    for (i = 0; i < *hero_count_ptr; i++)
        func_004B5D68(i);
}
