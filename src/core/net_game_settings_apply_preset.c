/* cflags: -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern void net_settings_restore(void);
extern u8 net_game_settings[];

/* Resets `net_game_settings` to defaults and applies a preset byte configuration by mode. */
void net_game_settings_apply_preset(s32 arg0) {
    net_settings_restore();
    switch (arg0) {
        case 0:
            net_game_settings[0xB] = 0;
            net_game_settings[0x9] = 1;
            net_game_settings[0xF] = 1;
            net_game_settings[0x10] = 1;
            net_game_settings[0x8] = 0;
            net_game_settings[0x19] = 0;
            net_game_settings[0x1A] = 0;
            net_game_settings[0x1D] = 0;
            net_game_settings[0x2F] = 1;
            net_game_settings[0x25] = 0;
            break;
        case 1:
            net_game_settings[0xB] = 1;
            net_game_settings[0x9] = 0;
            net_game_settings[0xF] = 0;
            net_game_settings[0x10] = 0;
            net_game_settings[0x8] = 0;
            net_game_settings[0x19] = 0;
            net_game_settings[0x1B] = 0;
            net_game_settings[0x1D] = 0;
            net_game_settings[0x12] = 1;
            net_game_settings[0x25] = 2;
            break;
        case 2:
            net_game_settings[0x9] = 0;
            net_game_settings[0xF] = 0;
            net_game_settings[0x10] = 0;
            net_game_settings[0x8] = 0;
            net_game_settings[0xC] = 1;
            net_game_settings[0x6] = 0;
            net_game_settings[0x7] = 0;
            net_game_settings[0x1A] = 0;
            net_game_settings[0x1B] = 0;
            net_game_settings[0x1D] = 0;
            net_game_settings[0x25] = 3;
            net_game_settings[0xD] = 1;
            net_game_settings[0xB] = 0;
            break;
        case 3:
            net_game_settings[0x9] = 0;
            net_game_settings[0xF] = 0;
            net_game_settings[0x10] = 0;
            net_game_settings[0x8] = 0;
            net_game_settings[0xC] = 0;
            net_game_settings[0xD] = 1;
            net_game_settings[0x19] = 0;
            net_game_settings[0x1A] = 0;
            net_game_settings[0x1B] = 0;
            net_game_settings[0x25] = 3;
            net_game_settings[0x13] = 1;
            net_game_settings[0xB] = 0;
            break;
        case 4:
            net_game_settings[0xB] = 0;
            net_game_settings[0x9] = 0;
            net_game_settings[0xF] = 0;
            net_game_settings[0x10] = 0;
            net_game_settings[0x8] = 0;
            net_game_settings[0x19] = 0xA;
            net_game_settings[0xC] = 1;
            net_game_settings[0xD] = 1;
            net_game_settings[0x6] = 0;
            net_game_settings[0x7] = 0;
            net_game_settings[0x1A] = 0;
            net_game_settings[0x1B] = 0;
            net_game_settings[0x1D] = 0;
            net_game_settings[0x22] = 0;
            net_game_settings[0x18] = 0xA;
            net_game_settings[0x25] = 3;
            net_game_settings[0x32] = 1;
            net_game_settings[0x34] = 0;
            break;
    }
}
