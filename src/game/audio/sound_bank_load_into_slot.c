#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/resident_data.h"

/* Stores the result of `snd_bank_load_from_ee`() into entry index of the array at +0x90 of `sound_system_short`. */
typedef struct {
    u8 pad[0x90];
    s32 bank_handles[1];
} SoundSystem;
extern s32 snd_bank_load_from_ee();
extern SoundSystem sound_system_short[];

/* Calls the sound routine `snd_bank_load_from_ee` and stores its result in entry `index` of the result
   array. */
void sound_bank_load_into_slot(s32 bank, s32 index) {
    sound_system_short[0].bank_handles[index] = snd_bank_load_from_ee();
}
