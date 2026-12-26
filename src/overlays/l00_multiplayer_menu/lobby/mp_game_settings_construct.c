#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern void mp_game_settings_reset(void *);
extern int D_00220AE0;
extern s8 mp_game_setting_overrides[];
u8 mp_game_setting_overrides_initialized = 0;

/* Points arg0 at D_00220AE0, clears `mp_game_setting_overrides`'s 20-byte entries once, then calls `mp_game_settings_reset`. */
int *mp_game_settings_construct(int *arg0) {
    s32 n;
    s8 *p;

    arg0[0x118] = (int)&D_00220AE0;
    if (mp_game_setting_overrides_initialized == 0) {
        n = 0xE;
        p = mp_game_setting_overrides;
        p += 0x15;
        do {
            *p = 0;
            n--;
            p += 0x14;
        } while (n >= 0);
        mp_game_setting_overrides_initialized = 1;
    }
    mp_game_settings_reset(arg0);
    return arg0;
}
