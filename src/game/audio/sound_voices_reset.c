#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/resident_data.h"
typedef unsigned int u128 __attribute__((mode(TI)));
extern void func_00159128(void);
extern s32 snd_dispatch_callbacks(void);
extern s32 snd_queue_command_18(void);
extern void sound_voices_clear(void);
extern u128 D_001D2250[];
extern u8 sound_system[];
/* Resets the sound voices: queues the sound commands, waits for them to finish, frees all 52
   voices and clears the related state. */
void sound_voices_reset(void)
{
    s32 i;
    u32 voice;
    func_00159128();
    snd_dispatch_callbacks();
    snd_queue_command_18();
    while (snd_dispatch_callbacks() != 0) {
    }
    for (i = 3; i >= 0; --i) {
        D_001D2250[i] = 0;
    }
    voice = (u32)sound_system;
    i = 51;
    *(u32 *)(voice + 0x48) = 0;
    do {
        *(u32 *)(voice + 0x2C0) = 0;
        *(u8 *)(voice + 0x2D0) = 0;
        --i;
        voice += 0x80;
    } while (i >= 0);
    sound_voices_clear();
}
