#include "common.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/resident_data.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct SoundSystem {
    s32 group0_volume;
    s32 group1_volume;
    s32 group2_volume;
    s32 group3_volume;
    s32 group4_volume;
    s32 group5_volume;
    u8 pad18[0x30];
    s32 x48;
    s32 x4C;
} SoundSystem;

typedef struct GameSettings {
    u8 pad0[8];
    s32 x8;
} GameSettings;

typedef struct ReverbSettings {
    s32 x0;
    s32 x4;
    s32 x8;
    s32 xC;
    s32 x10;
} ReverbSettings;

extern u128 D_001D22D0[4];
extern SoundSystem sound_system;
extern GameSettings game_settings;

extern void snd_library_init(s32 a);
extern void snd_queue_command_0b(s32 a);
extern void snd_queue_command_64(s32 a);
extern void snd_queue_command_4e(s32 a, s32 b, s32 c);
extern void sound_update_group_volumes(void);
extern void snd_queue_command_09(s32 a, s32 b);
extern void snd_queue_command_60(s32 a, ReverbSettings *r);
extern void sound_voices_clear(void);

// Sound setup: clears four 16-byte entries at D_001D22D0, two words of
// `sound_system` and, in each of 0x34 blocks of 0x80 bytes from `sound_system`, the
// word at +0x2C0 and the byte at +0x2D0; then makes its setup calls,
// starting with `snd_library_init`(2).
void sound_system_init(void) {
    ReverbSettings r;
    s32 i;
    u8 *p;

    for (i = 0; i < 4; i++) {
        D_001D22D0[i] = 0;
    }
    sound_system.x48 = 0;
    sound_system.x4C = 0;
    p = (u8 *)&sound_system;
    for (i = 0; i < 0x34; i++) {
        *(s32 *)(p + 0x2C0) = 0;
        p[0x2D0] = 0;
        p += 0x80;
    }
    snd_library_init(2);
    snd_queue_command_0b(game_settings.x8 == 0);
    snd_queue_command_64(1);
    snd_queue_command_4e(1, 0x18, 0x2F);
    snd_queue_command_4e(2, 0x18, 0x2F);
    snd_queue_command_4e(4, 0x18, 0x2F);
    snd_queue_command_4e(5, 0x18, 0x2F);
    snd_queue_command_4e(6, 0x18, 0x2F);
    snd_queue_command_4e(7, 0x18, 0x2F);
    sound_update_group_volumes();
    snd_queue_command_09(0, sound_system.group0_volume);
    snd_queue_command_09(1, sound_system.group1_volume);
    snd_queue_command_09(2, sound_system.group2_volume);
    snd_queue_command_09(3, sound_system.group3_volume);
    snd_queue_command_09(4, sound_system.group4_volume);
    snd_queue_command_09(5, sound_system.group5_volume);
    snd_queue_command_09(6, sound_system.group2_volume);
    snd_queue_command_09(7, sound_system.group2_volume);
    r.x0 = 6;
    r.x4 = 0x3B;
    r.x8 = 0x6666;
    r.xC = 0x8000;
    r.x10 = 0x8000;
    snd_queue_command_60(0, &r);
    r.x0 = 7;
    r.x4 = 0x3B;
    r.x8 = 0x8CCC;
    r.xC = 0x8000;
    r.x10 = 0x8000;
    snd_queue_command_60(1, &r);
    sound_voices_clear();
}
