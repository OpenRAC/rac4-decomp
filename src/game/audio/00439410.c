#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/resident_data.h"

extern void sound_command_store_result();
extern s32 sound_driver_value_words[];
extern void snd_queue_command_4c(u32, s32, s32, s32, s32, s32, s32, void (*)(), s64);
/* Register the two adjacent entries with their shared callback. */
void func_00439410(void)
{
    snd_queue_command_4c(0xbfe87362u, 9, 0, 0, 0, 0, 0, sound_command_store_result, (s64)(s32)&sound_driver_value_words[0]);
    snd_queue_command_4c(0xbfe87362u, 9, 1, 0, 0, 0, 0, sound_command_store_result, (s64)(s32)&sound_driver_value_words[1]);
}
