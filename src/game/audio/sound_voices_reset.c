#include "common.h"
#include "names/game.h"
typedef unsigned int u128 __attribute__((mode(TI)));
extern void func_00159128(void);
extern s32 func_00157F98(void);
extern s32 func_00158838(void);
extern void func_004E2568(void);
extern u128 D_001D2250[];
extern u8 D_001D2200[];
/* Resets the sound voices: queues the sound commands, waits for them to finish, frees all 52
   voices and clears the related state. */
void sound_voices_reset(void)
{
    s32 i;
    u32 voice;
    func_00159128();
    func_00157F98();
    func_00158838();
    while (func_00157F98() != 0) {
    }
    for (i = 3; i >= 0; --i) {
        D_001D2250[i] = 0;
    }
    voice = (u32)D_001D2200;
    i = 51;
    *(u32 *)(voice + 0x48) = 0;
    do {
        *(u32 *)(voice + 0x2C0) = 0;
        *(u8 *)(voice + 0x2D0) = 0;
        --i;
        voice += 0x80;
    } while (i >= 0);
    func_004E2568();
}
